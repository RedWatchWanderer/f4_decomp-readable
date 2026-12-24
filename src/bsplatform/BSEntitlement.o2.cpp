// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <vector>
#include <xutility>
#include <cstdint>
#include <stdexcept>
#include <new>
#include <string.h>
#include <memory>
#include <utility>

// @f4 0x142666aa0
namespace ns_std_vector_Tidy_16 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apMemory);
void std_vector_Destroy_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(void* apThis, void* apFirst, void* apLast);

void std_vector_Tidy_16(void** apThis)
{
	if (apThis[0])
	{
		std_vector_Destroy_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(apThis, apThis[0], apThis[1]);
		bnet_impl_detail_ToValue_ctor_helper(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace ns_std_vector_Tidy_16

// @f4 0x142666b10
namespace ns_std_vector_Xlen_13 {
// std_vector_Xlen_13: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_13()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_13

// @f4 0x142666d00
namespace ns_std_vector_clear_10 {
extern "C" {
    void std_vector_Destroy_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void std_vector_clear_10(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;

    std_vector_Destroy_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(self, arg_rdx, arg_r8);

    self->unk_field_0 = self->unk_field_0;

    self->unk_field_1 = self->unk_field_0;
}
}   // namespace ns_std_vector_clear_10

// @f4 0x142666e70
namespace ns_std_vector_erase_8 {
struct _Elem_1426667f0 {
    uint8_t dummy;
};

struct EmptyTag {};

void DestroyRange(void* self, _Elem_1426667f0* first, _Elem_1426667f0* last);
_Elem_1426667f0* std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(_Elem_1426667f0* first, _Elem_1426667f0* last, _Elem_1426667f0* dest, EmptyTag tag);

struct VecIter {
    _Elem_1426667f0* ptr;
    VecIter(_Elem_1426667f0* p) : ptr(p) {}
};

struct Vec {
    _Elem_1426667f0* first;
    _Elem_1426667f0* last;

    VecIter erase(VecIter f, VecIter l);
};

// src: unknown
VecIter Vec::erase(VecIter f, VecIter l) {
    if (f.ptr == first && l.ptr == last) {
        DestroyRange(this, first, last);
        last = first;
    } else if (f.ptr != l.ptr) {
        EmptyTag tag;
        _Elem_1426667f0* newLast = std_Move_bnet_ExternalIdAccountInfo_bnet_ExternalIdAccountInfo(l.ptr, last, f.ptr, tag);
        DestroyRange(this, newLast, last);
        last = newLast;
    }
    return f;
}
}   // namespace ns_std_vector_erase_8

// @f4 0x142667000
namespace ns_std_vector_push_back_bnet_ExternalIdAccountInfo {
// src: PDB 1.10.155

struct Item;
void bnet_ExternalIdAccountInfo_ctor(Item* dst, const Item* src);

struct Item {
    uint8_t unk00[0xa8];
    Item(const Item& o) { bnet_ExternalIdAccountInfo_ctor(this, &o); }
};

struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item* _Ptr, const Item& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item(_Val);
    }
    void push_back(const Item& _Val);
};

void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::push_back(const Item& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_ExternalIdAccountInfo

// @f4 0x142667140
namespace ns_std_vector_reserve_27 {
extern "C" void std_vector_Reallocate_15(void* a_array, unsigned long long a_capacity);

// A reserve helper for an array of 168-byte records kept in three pointers: the
// first record, the end of the used range, and the end of the allocation.
struct RecordArray
{
	unsigned char* m_first;
	unsigned char* m_last;
	unsigned char* m_end;

	void std_vector_reserve_17(unsigned long long a_capacity);
};

// Ensure room for a_capacity records; the caller builds the new storage.
void RecordArray::std_vector_reserve_17(unsigned long long a_capacity)
{
	unsigned long long used = (m_end - m_first) / 168;
	if (used >= a_capacity)
		return;
	if (a_capacity > 0x186186186186186ULL)
		std::_Xlength_error("vector<T> too long");
	std_vector_Reallocate_15(this, a_capacity);
}
}   // namespace ns_std_vector_reserve_27

// @f4 0x1426673e0
namespace ns_std_vector_resize_5 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountAlloc;

void std_Uninit_def_fill_n_11(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al, bnet::ExternalIdAccountInfo* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al)
{
    std_Uninit_def_fill_n_11(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct AccountVector : AccountVec
{
    iterator std_vector_erase_8(const_iterator first, const_iterator last);
    void std_vector_Reserve_16(size_t count);
    void std_vector_Tidy_16();
    void std_vector_resize_5(size_t _Newsize);
};

void AccountVector::std_vector_resize_5(size_t _Newsize)
{
    if (_Newsize < size())
        std_vector_erase_8(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        std_vector_Reserve_16(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            std_vector_Tidy_16();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace ns_std_vector_resize_5

// @f4 0x142667500
namespace ns_std_vector_size {
// A 168-byte element.
struct Element168 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
};

// std_vector_size: std::vector::size for 168-byte elements.  src: reasoned name (placeholder kept)
size_t std_vector_size(const std::vector<Element168>* items)
{
    return items->size();
}
}   // namespace ns_std_vector_size

// @f4 0x142670020
namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform

// @f4 0x142670060
namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *std_Copy_impl_bnet_Platform_bnet_Platform(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace ns_std_Copy_impl_bnet_Platform_bnet_Platform

// @f4 0x1426700a0
namespace ns_std_Destroy_range_20 {
typedef uint8_t SlotStorage518[0x518];
extern void bnet_Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_20

// @f4 0x1426700e0
namespace ns_std_Destroy_range_21 {
typedef uint8_t SlotStorage518[0x518];
extern void bnet_Entitlements_Item_dtor(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            bnet_Entitlements_Item_dtor(begin);
        }
    }
}
}   // namespace ns_std_Destroy_range_21

// @f4 0x142670140
namespace ns_std_Alloc_construct_Fn_11 {
// The element type; its constructor from another element is bnet_Entitlements_Item_ctor_bnet_Entitlements_Item.
struct Element;

Element* bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(Element* a_this, Element& a_source);

struct Element
{
    void* m_unk00;

    Element(Element&& a_source) { bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void std_Alloc_construct_Fn_11(std::_Wrap_int, ElementAllocator&, Element* a_where, Element&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element(std::forward<Element>(a_value));
}
}   // namespace ns_std_Alloc_construct_Fn_11

// @f4 0x142670180
namespace ns_std_vector_Umove_13 {
struct Tag
{
};
void std_Uninit_move_18(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void std_vector_Umove_11(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	std_Uninit_move_18(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace ns_std_vector_Umove_13

// @f4 0x1426701c0
namespace ns_std_Uninit_move_22 {
// src: PDB 1.10.155

struct Elem {
    uint8_t unk00[0x518];
    __forceinline Elem(Elem& o);
    ~Elem();
};
void bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(Elem* dst, Elem* src);
inline Elem::Elem(Elem& o) { bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_bnet_Entitlements_Item_dtor(Elem* element);

struct Alloc {
    void destroy(Elem* p) { if (p) DestroyElement_bnet_Entitlements_Item_dtor(p); }
};

Elem* UninitMove(Elem* _First, Elem* _Last, Elem* _Dest, Alloc& _Al) {
    Elem* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace ns_std_Uninit_move_22

// @f4 0x142670220
namespace ns_std_Uninitialized_move_19 {
// std_Uninitialized_move_13: passes its four arguments on to std_Uninit_move_18 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag {
};

void std_Uninit_move_18(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag a_tag);

void std_Uninitialized_move_13(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag tag;
    std_Uninit_move_18(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace ns_std_Uninitialized_move_19

// @f4 0x142670260
namespace ns_std_Wrap_alloc_construct_bnet_Entitlements_Item_bnet_Entitlements_Item {
// src: placeholder name std_Wrap_alloc_construct_bnet_Entitlements_Item_bnet_Entitlements_Item (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(this, &other); }
};

void std_Wrap_alloc_construct_bnet_Entitlements_Item_bnet_Entitlements_Item(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace ns_std_Wrap_alloc_construct_bnet_Entitlements_Item_bnet_Entitlements_Item

// @f4 0x142670290
namespace ns_std_allocator_traits_construct_11 {
// src: PC_PDB_2019 0x142670290 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(this, &other); }
};

void std_allocator_traits_construct_11(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace ns_std_allocator_traits_construct_11

// @f4 0x142670e40
namespace ns_std_vector_dtor_16 {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void*);

struct Elem {
    uint64_t raw[0x518 / 8];
};

struct Vec {
    Elem* first;
    Elem* last;
    Elem* end;

    void std_vector_dtor_16();
};

void bnet_Entitlements_Item_dtor(Elem* p);

// src: reasoned name (destroy and free element range)
void Vec::std_vector_dtor_16() {
    Elem* p = first;
    if (p) {
        for (Elem* q = last; p != q; ++p) {
            if (p) {
                bnet_Entitlements_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_dtor_16

// @f4 0x142671180
namespace ns_std_vector_operator_assign_2 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}
}

extern void* (*bnet_impl_Memory_s_allocator)(unsigned long long a_size);
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* a_ptr);

namespace bnet
{
enum Platform
{
    PlatformNone = 0
};
}

template <>
inline void bnet::_impl::StdAllocator<bnet::Platform>::deallocate(bnet::Platform* ptr, size_t)
{
    bnet_impl_detail_ToValue_ctor_helper(ptr);
}

typedef std::vector<bnet::Platform, bnet::_impl::StdAllocator<bnet::Platform> > PlatformVec;

bnet::Platform* std_Copy_impl_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform(bnet::Platform* first, bnet::Platform* last, bnet::Platform* dest);

struct PlatformVectorAssign : PlatformVec
{
    bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(size_t count);
    void std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
    PlatformVectorAssign& std_vector_operator_assign_2(const PlatformVectorAssign& _Right);
};

// src: reasoned (std::vector<bnet::Platform, StdAllocator>::operator= with _Tidy std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy on unwind)
PlatformVectorAssign& PlatformVectorAssign::std_vector_operator_assign_2(const PlatformVectorAssign& _Right)
{
    if (this != &_Right)
    {
        if (_Right.empty())
        {
            clear();
        }
        else if (_Right.size() <= size())
        {
            std::_Copy_impl(_Right._Myfirst, _Right._Mylast, this->_Myfirst, std::_Ptr_cat(_Right._Myfirst, this->_Myfirst));
            this->_Mylast = this->_Myfirst + _Right.size();
        }
        else if (_Right.size() <= capacity())
        {
            bnet::Platform* _Ptr = _Right._Myfirst + size();
            std_Copy_impl_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform_bnet_Platform(_Right._Myfirst, _Ptr, this->_Myfirst);
            _Alty _Alval(this->_Getal());
            this->_Mylast = std::_Uninit_copy(_Ptr, _Right._Mylast, this->_Mylast, _Alval, std::_Nonscalar_ptr_iterator_tag());
        }
        else
        {
            if (this->_Myfirst != 0)
            {
                _Alty _Alval(this->_Getal());
                _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
            }
            if (std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(_Right.size()))
            {
                _Alty _Alval(this->_Getal());
                try
                {
                    this->_Mylast = std::_Uninit_copy(_Right._Myfirst, _Right._Mylast, this->_Myfirst, _Alval, std::_Nonscalar_ptr_iterator_tag());
                }
                catch (...)
                {
                    std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Tidy();
                    throw;
                }
            }
        }
    }
    return *this;
}
}   // namespace ns_std_vector_operator_assign_2

// @f4 0x142671ec0
namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy {
// A vector of 32-bit values whose storage comes from an allocation hook held in a global function pointer.
typedef void* (*AllocateHook)(unsigned long long a_size);
extern AllocateHook bnet_impl_Memory_s_allocator;

struct DwordVector
{
	unsigned int* m_first;
	unsigned int* m_last;
	unsigned int* m_end;

	bool std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(unsigned long long a_capacity);
};

// Buys fresh storage for a_capacity values (the vector starts empty); false when the capacity is zero.
bool DwordVector::std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy(unsigned long long a_capacity)
{
	m_first = 0;
	m_last = 0;
	m_end = 0;
	if (a_capacity == 0)
		return false;
	if (a_capacity > 0x3fffffffffffffffULL)
		std::_Xlength_error("vector<T> too long");
	m_first = static_cast<unsigned int*>(bnet_impl_Memory_s_allocator(a_capacity * sizeof(unsigned int)));
	m_last = m_first;
	m_end = m_first + a_capacity;
	return true;
}
}   // namespace ns_std_vector_bnet_Platform_bnet_impl_StdAllocator_bnet_Platform_Buy

// @f4 0x142671f40
namespace ns_std_vector_Destroy_bnet_Entitlements_Item_bnet_Entitlements_Item {
void bnet_Entitlements_Item_dtor(void* element);

// Destroys each element in the half-open range.  src: reasoned name
void destroy_entries(void* owner, unsigned char* first, unsigned char* last) {
    for (unsigned char* it = first; it != last; it += 0x518) {
        if (it != nullptr) {
            bnet_Entitlements_Item_dtor(it);
        }
    }
}
}   // namespace ns_std_vector_Destroy_bnet_Entitlements_Item_bnet_Entitlements_Item

// @f4 0x142671f90
namespace ns_std_vector_Grow_to_12 {
size_t std_vector_Grow_to_12(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1304);
    const size_t maxSize = 0x3241f693a1c451ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace ns_std_vector_Grow_to_12

// @f4 0x142671ff0
namespace ns_std_vector_Inside_bnet_Entitlements_Item {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool std_vector_Inside_bnet_Entitlements_Item(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace ns_std_vector_Inside_bnet_Entitlements_Item

// @f4 0x142672010
namespace ns_std_vector_Orphan_range_bnet_Entitlements_Item_bnet_Entitlements_Item {
// Does nothing (an empty override or callback).
void std_vector_Orphan_range_bnet_Entitlements_Item_bnet_Entitlements_Item()
{
}
}   // namespace ns_std_vector_Orphan_range_bnet_Entitlements_Item_bnet_Entitlements_Item

// @f4 0x142672020
namespace ns_std_vector_Reallocate_16 {
extern void* (*bnet_impl_Memory_s_allocator)(size_t);
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);


struct Elem_1426701c0 {
    unsigned long long storage[163];
    void bnet_Entitlements_Item_dtor();
    ~Elem_1426701c0() { bnet_Entitlements_Item_dtor(); }
};
typedef Elem_1426701c0 Element;
static_assert(sizeof(Element) == 0x518, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* std_Uninit_move_18(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return std_Uninit_move_18(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142672020 {
    Element* first;
    Element* last;
    Element* limit;
    void std_vector_Reallocate_16(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142672020::std_vector_Reallocate_16(size_t count) {
    Element* replacement = static_cast<Element*>(bnet_impl_Memory_s_allocator(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        bnet_impl_detail_ToValue_ctor_helper_address(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        bnet_impl_detail_ToValue_ctor_helper_address(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace ns_std_vector_Reallocate_16

// @f4 0x142672110
namespace ns_std_vector_Reserve_28 {
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    // bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>: 1304 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1304];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t std_vector_Grow_to_12(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void std_vector_Reallocate_16(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        std_vector_Reallocate_16(std_vector_Grow_to_12(size() + count));
    }
}
}   // namespace ns_std_vector_Reserve_28

// @f4 0x1426721b0
namespace ns_std_vector_Tidy_17 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem_1426721b0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_1426721b0 {
    Elem_1426721b0* first;
    Elem_1426721b0* last;
    Elem_1426721b0* end;

    void std_vector_Tidy_17();
};

void bnet_Entitlements_Item_dtor(Elem_1426721b0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426721b0::std_vector_Tidy_17() {
    Elem_1426721b0* p = first;
    if (p) {
        for (Elem_1426721b0* q = last; p != q; ++p) {
            if (p) {
                bnet_Entitlements_Item_dtor(p);
            }
        }
        bnet_impl_detail_ToValue_ctor_helper_address(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace ns_std_vector_Tidy_17

// @f4 0x142672250
namespace ns_std_vector_Xlen_14 {
// std_vector_Xlen_14: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void std_vector_Xlen_14()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace ns_std_vector_Xlen_14

// @f4 0x142672420
namespace ns_std_vector_push_back_bnet_Entitlements_Item {
// src: PDB 1.10.155

struct Item_142672420;
void bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(Item_142672420* dst, const Item_142672420* src);

struct Item_142672420 {
    uint8_t unk00[0x518];
    Item_142672420(const Item_142672420& o) { bnet_Entitlements_Item_ctor_bnet_Entitlements_Item(this, &o); }
};

struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    Item_142672420* _Myfirst;
    Item_142672420* _Mylast;
    Item_142672420* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142672420* _Ptr, const Item_142672420& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142672420(_Val);
    }
    void push_back(const Item_142672420& _Val);
};

void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::push_back(const Item_142672420& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142672420& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace ns_std_vector_push_back_bnet_Entitlements_Item

// @f4 0x142b437a0
namespace ns_init_std_Error_objects_int_System_object_19 {
void atexit_std_Error_objects_int_System_object_20();
int atexit_atonexit(void (*cleanup)());

int init_std_Error_objects_int_System_object_2()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_20);
}
}   // namespace ns_init_std_Error_objects_int_System_object_19

// @f4 0x142b437b0
namespace ns_init_std_num_put_id_38 {
extern void* std_num_put_id;

void init_std_num_put_id_38()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_38

// @f4 0x142b437c0
namespace ns_init_std_num_put_id_39 {
struct Manager;

extern Manager* std_num_put_id_2;

// Static initializer: the global instance pointer starts out empty.
void init_std_num_put_id_39()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_39

// @f4 0x142b437d0
namespace ns_init_std_Error_objects_int_Generic_object_17 {
void atexit_std_Error_objects_int_Generic_object_17();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_17);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_17

// @f4 0x142b437e0
namespace ns_init_std_Error_objects_int_Iostream_object_17 {
void atexit_std_Error_objects_int_Iostream_object_17();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_17);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_17

// @f4 0x142b437f0
namespace ns_init_std_Error_objects_int_System_object_20 {
void atexit_std_Error_objects_int_System_object_21();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_21);
}
}   // namespace ns_init_std_Error_objects_int_System_object_20

// @f4 0x142b43800
namespace ns_init_std_num_put_id_40 {
extern void* std_num_put_id;

void init_std_num_put_id_40()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_40

// @f4 0x142b43810
namespace ns_init_std_num_put_id_41 {
extern void* std_num_put_id_2;

void init_std_num_put_id_41()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_41

// @f4 0x142b43820
namespace ns_init_std_Error_objects_int_Generic_object_18 {
void atexit_std_Error_objects_int_Generic_object_18();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_18);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_18

// @f4 0x142b43830
namespace ns_init_std_Error_objects_int_Iostream_object_18 {
void atexit_std_Error_objects_int_Iostream_object_18();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_18);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_18

// @f4 0x142b43840
namespace ns_init_std_Error_objects_int_System_object_21 {
void atexit_std_Error_objects_int_System_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_22);
}
}   // namespace ns_init_std_Error_objects_int_System_object_21

// @f4 0x142b43850
namespace ns_init_std_num_put_id_42 {
extern void* std_num_put_id;

void init_std_num_put_id_42()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_42

// @f4 0x142b43860
namespace ns_init_std_num_put_id_43 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_43()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_43

// @f4 0x142b43870
namespace ns_init_std_Error_objects_int_Generic_object_19 {
void atexit_std_Error_objects_int_Generic_object_19();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_19);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_19

// @f4 0x142b43880
namespace ns_init_std_Error_objects_int_Iostream_object_19 {
void atexit_std_Error_objects_int_Iostream_object_19();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_19);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_19

// @f4 0x142b43890
namespace ns_init_std_Error_objects_int_System_object_22 {
void atexit_std_Error_objects_int_System_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_23);
}
}   // namespace ns_init_std_Error_objects_int_System_object_22

// @f4 0x142b438a0
namespace ns_init_std_num_put_id_44 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_44()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_44

// @f4 0x142b438b0
namespace ns_init_std_num_put_id_45 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_45()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_45

// @f4 0x142b438c0
namespace ns_init_std_Error_objects_int_Generic_object_20 {
void atexit_std_Error_objects_int_Generic_object_20();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_20);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_20

// @f4 0x142b438d0
namespace ns_init_std_Error_objects_int_Iostream_object_20 {
void atexit_std_Error_objects_int_Iostream_object_20();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_20);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_20

// @f4 0x142b438e0
namespace ns_init_std_Error_objects_int_System_object_23 {
void atexit_std_Error_objects_int_System_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_24);
}
}   // namespace ns_init_std_Error_objects_int_System_object_23

// @f4 0x142b438f0
namespace ns_init_std_num_put_id_46 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_46()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_46

// @f4 0x142b43900
namespace ns_init_std_num_put_id_47 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_47()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_47

// @f4 0x142b43910
namespace ns_init_std_Error_objects_int_Generic_object_21 {
void atexit_std_Error_objects_int_Generic_object_21();
int atexit_atonexit(void (*cleanup)());

int init_std_Error_objects_int_Generic_object_3()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_21);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_21

// @f4 0x142b43920
namespace ns_init_std_Error_objects_int_Iostream_object_21 {
void atexit_std_Error_objects_int_Iostream_object_21();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_21);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_21

// @f4 0x142b43930
namespace ns_init_std_Error_objects_int_System_object_24 {
void atexit_std_Error_objects_int_System_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_25);
}
}   // namespace ns_init_std_Error_objects_int_System_object_24

// @f4 0x142b43940
namespace ns_init_std_num_put_id_48 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_48()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_48

// @f4 0x142b43950
namespace ns_init_std_num_put_id_49 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_49()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_49

// @f4 0x142b43960
namespace ns_init_std_Error_objects_int_Generic_object_22 {
void atexit_std_Error_objects_int_Generic_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_22);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_22

// @f4 0x142b43970
namespace ns_init_std_Error_objects_int_Iostream_object_22 {
void atexit_std_Error_objects_int_Iostream_object_22();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_22);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_22

// @f4 0x142b43980
namespace ns_init_std_Error_objects_int_System_object_25 {
void atexit_std_Error_objects_int_System_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_26);
}
}   // namespace ns_init_std_Error_objects_int_System_object_25

// @f4 0x142b43990
namespace ns_init_std_num_put_id_50 {
struct RuntimeObject;
extern RuntimeObject* std_num_put_id;

void init_std_num_put_id_50() {
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_50

// @f4 0x142b439a0
namespace ns_init_std_num_put_id_51 {
extern void* std_num_put_id_2;

// Static initialiser: starts the pointer out null.
void init_std_num_put_id_51()
{
    std_num_put_id_2 = NULL;
}
}   // namespace ns_init_std_num_put_id_51

// @f4 0x142b439b0
namespace ns_init_DEG_10_BSEntitlement {
extern float       DEG_1_BSEntitlement;
extern const float real_41200000;
extern float       DEG_10_BSEntitlement;

// Static initialiser: a value scaled by a constant factor.
void init_DEG_10_BSEntitlement()
{
    DEG_10_BSEntitlement = real_41200000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_10_BSEntitlement

// @f4 0x142b439d0
namespace ns_init_DEG_120_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42f00000;
extern float DEG_120_BSEntitlement;

void init_DEG_120_BSEntitlement()
{
	DEG_120_BSEntitlement = real_42f00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_120_BSEntitlement

// @f4 0x142b439f0
namespace ns_init_DEG_135_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43070000;
extern float DEG_135_BSEntitlement;

void init_DEG_135_BSEntitlement()
{
	DEG_135_BSEntitlement = real_43070000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_135_BSEntitlement

// @f4 0x142b43a10
namespace ns_init_DEG_150_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43160000;
extern float DEG_150_BSEntitlement;

void init_DEG_150_BSEntitlement()
{
	DEG_150_BSEntitlement = real_43160000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_150_BSEntitlement

// @f4 0x142b43a30
namespace ns_init_DEG_15_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_41700000;
extern float DEG_15_BSEntitlement;

void init_DEG_15_BSEntitlement()
{
	DEG_15_BSEntitlement = real_41700000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_15_BSEntitlement

// @f4 0x142b43a50
namespace ns_init_DEG_180_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43340000;
extern float DEG_180_BSEntitlement;

void init_DEG_180_BSEntitlement()
{
	DEG_180_BSEntitlement = real_43340000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_180_BSEntitlement

// @f4 0x142b43a70
namespace ns_init_DEG_1_BSEntitlement {
extern float DEG_TO_RAD_BSEntitlement;
extern float DEG_1_BSEntitlement;

void init_DEG_1_BSEntitlement()
{
    DEG_1_BSEntitlement = DEG_TO_RAD_BSEntitlement;
}
}   // namespace ns_init_DEG_1_BSEntitlement

// @f4 0x142b43a90
namespace ns_init_DEG_270_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43870000;
extern float DEG_270_BSEntitlement;

void init_DEG_270_BSEntitlement()
{
	DEG_270_BSEntitlement = real_43870000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_270_BSEntitlement

// @f4 0x142b43ab0
namespace ns_init_DEG_30_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_41f00000;
extern float DEG_30_BSEntitlement;

void init_DEG_30_BSEntitlement()
{
	DEG_30_BSEntitlement = real_41f00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_30_BSEntitlement

// @f4 0x142b43ad0
namespace ns_init_DEG_360_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_43b40000;
extern float DEG_360_BSEntitlement;

void init_DEG_360_BSEntitlement()
{
	DEG_360_BSEntitlement = real_43b40000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_360_BSEntitlement

// @f4 0x142b43af0
namespace ns_init_DEG_45_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42340000;
extern float DEG_45_BSEntitlement;

void init_DEG_45_BSEntitlement()
{
	DEG_45_BSEntitlement = real_42340000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_45_BSEntitlement

// @f4 0x142b43b10
namespace ns_init_DEG_5_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_40a00000;
extern float DEG_5_BSEntitlement;

void init_DEG_5_BSEntitlement()
{
	DEG_5_BSEntitlement = real_40a00000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_5_BSEntitlement

// @f4 0x142b43b30
namespace ns_init_DEG_60_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42700000;
extern float DEG_60_BSEntitlement;

void init_DEG_60_BSEntitlement()
{
	DEG_60_BSEntitlement = real_42700000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_60_BSEntitlement

// @f4 0x142b43b50
namespace ns_init_DEG_75_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42960000;
extern float DEG_75_BSEntitlement;

void init_DEG_75_BSEntitlement()
{
	DEG_75_BSEntitlement = real_42960000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_75_BSEntitlement

// @f4 0x142b43b70
namespace ns_init_DEG_90_BSEntitlement {
extern float DEG_1_BSEntitlement;
extern float real_42b40000;
extern float DEG_90_BSEntitlement;

void init_DEG_90_BSEntitlement()
{
	DEG_90_BSEntitlement = real_42b40000 * DEG_1_BSEntitlement;
}
}   // namespace ns_init_DEG_90_BSEntitlement

// @f4 0x142b43b90
namespace ns_init_DEG_90_7 {
void atexit_DEG_90_9();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_DEG_90_9);
}
}   // namespace ns_init_DEG_90_7

// @f4 0x142b43ba0
namespace ns_init_DEG_90_8 {
void atexit_DEG_90_10();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_DEG_90_10);
}
}   // namespace ns_init_DEG_90_8

// @f4 0x142b43bb0
namespace ns_init_std_Error_objects_int_System_object_26 {
void atexit_std_Error_objects_int_System_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_27);
}
}   // namespace ns_init_std_Error_objects_int_System_object_26

// @f4 0x142b43bc0
namespace ns_init_std_num_put_id_52 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_52()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_52

// @f4 0x142b43bd0
namespace ns_init_std_num_put_id_53 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_53()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_53

// @f4 0x142b43be0
namespace ns_init_std_Error_objects_int_Generic_object_23 {
void atexit_std_Error_objects_int_Generic_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_23);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_23

// @f4 0x142b43bf0
namespace ns_init_std_Error_objects_int_Iostream_object_23 {
void atexit_std_Error_objects_int_Iostream_object_23();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_23);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_23

// @f4 0x142b43c00
namespace ns_init_std_Error_objects_int_System_object_27 {
void atexit_std_Error_objects_int_System_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_28);
}
}   // namespace ns_init_std_Error_objects_int_System_object_27

// @f4 0x142b43c10
namespace ns_init_std_num_put_id_54 {
extern void* std_num_put_id;

// Clears a global pointer.
void init_std_num_put_id_54()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_54

// @f4 0x142b43c20
namespace ns_init_std_num_put_id_55 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_55()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_55

// @f4 0x142b43c30
namespace ns_init_std_Error_objects_int_Generic_object_24 {
void atexit_std_Error_objects_int_Generic_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_24);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_24

// @f4 0x142b43c40
namespace ns_init_std_Error_objects_int_Iostream_object_24 {
void atexit_std_Error_objects_int_Iostream_object_24();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_24);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_24

// @f4 0x142b43c50
namespace ns_init_std_Error_objects_int_System_object_28 {
void atexit_std_Error_objects_int_System_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_29);
}
}   // namespace ns_init_std_Error_objects_int_System_object_28

// @f4 0x142b43c60
namespace ns_init_std_num_put_id_56 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_56()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_56

// @f4 0x142b43c70
namespace ns_init_std_num_put_id_57 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_57()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_57

// @f4 0x142b43c80
namespace ns_init_std_Error_objects_int_Generic_object_25 {
void atexit_std_Error_objects_int_Generic_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_25);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_25

// @f4 0x142b43c90
namespace ns_init_std_Error_objects_int_Iostream_object_25 {
void atexit_std_Error_objects_int_Iostream_object_25();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_25);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_25

// @f4 0x142b43ca0
namespace ns_init_std_Error_objects_int_System_object_29 {
void atexit_std_Error_objects_int_System_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_30);
}
}   // namespace ns_init_std_Error_objects_int_System_object_29

// @f4 0x142b43cb0
namespace ns_init_std_num_put_id_58 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_58()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_58

// @f4 0x142b43cc0
namespace ns_init_std_num_put_id_59 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_59()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_59

// @f4 0x142b43cd0
namespace ns_init_std_Error_objects_int_Generic_object_26 {
void atexit_std_Error_objects_int_Generic_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_26);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_26

// @f4 0x142b43ce0
namespace ns_init_std_Error_objects_int_Iostream_object_26 {
void atexit_std_Error_objects_int_Iostream_object_26();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_26);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_26

// @f4 0x142b43cf0
namespace ns_init_std_Error_objects_int_System_object_30 {
void atexit_std_Error_objects_int_System_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_31);
}
}   // namespace ns_init_std_Error_objects_int_System_object_30

// @f4 0x142b43d00
namespace ns_init_std_num_put_id_60 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_60()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_60

// @f4 0x142b43d10
namespace ns_init_std_num_put_id_61 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_61()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_61

// @f4 0x142b43d20
namespace ns_init_std_Error_objects_int_Generic_object_27 {
void atexit_std_Error_objects_int_Generic_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_27);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_27

// @f4 0x142b43d30
namespace ns_init_std_Error_objects_int_Iostream_object_27 {
void atexit_std_Error_objects_int_Iostream_object_27();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_27);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_27

// @f4 0x142b43d40
namespace ns_init_std_Error_objects_int_System_object_31 {
void atexit_std_Error_objects_int_System_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_32);
}
}   // namespace ns_init_std_Error_objects_int_System_object_31

// @f4 0x142b43d50
namespace ns_init_std_num_put_id_62 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_62()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_62

// @f4 0x142b43d60
namespace ns_init_std_num_put_id_63 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_63()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_63

// @f4 0x142b43d70
namespace ns_init_std_Error_objects_int_Generic_object_28 {
void atexit_std_Error_objects_int_Generic_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_28);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_28

// @f4 0x142b43d80
namespace ns_init_std_Error_objects_int_Iostream_object_28 {
void atexit_std_Error_objects_int_Iostream_object_28();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_28);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_28

// @f4 0x142b43d90
namespace ns_init_std_Error_objects_int_System_object_32 {
void atexit_std_Error_objects_int_System_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_33);
}
}   // namespace ns_init_std_Error_objects_int_System_object_32

// @f4 0x142b43da0
namespace ns_init_std_num_put_id_64 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_64()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_64

// @f4 0x142b43db0
namespace ns_init_std_num_put_id_65 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_65()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_65

// @f4 0x142b43dc0
namespace ns_init_std_Error_objects_int_Generic_object_29 {
void atexit_std_Error_objects_int_Generic_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_29);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_29

// @f4 0x142b43dd0
namespace ns_init_std_Error_objects_int_Iostream_object_29 {
void atexit_std_Error_objects_int_Iostream_object_29();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_29);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_29

// @f4 0x142b43de0
namespace ns_init_std_Error_objects_int_System_object_33 {
void atexit_std_Error_objects_int_System_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_34);
}
}   // namespace ns_init_std_Error_objects_int_System_object_33

// @f4 0x142b43df0
namespace ns_init_std_num_put_id_66 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_66()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_66

// @f4 0x142b43e00
namespace ns_init_std_num_put_id_67 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_67() { std_num_put_id_2 = 0; }
}   // namespace ns_init_std_num_put_id_67

// @f4 0x142b43e10
namespace ns_init_std_Error_objects_int_Generic_object_30 {
void atexit_std_Error_objects_int_Generic_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_30);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_30

// @f4 0x142b43e20
namespace ns_init_std_Error_objects_int_Iostream_object_30 {
void atexit_std_Error_objects_int_Iostream_object_30();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_30);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_30

// @f4 0x142b43e30
namespace ns_init_std_Error_objects_int_System_object_34 {
void atexit_std_Error_objects_int_System_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_35);
}
}   // namespace ns_init_std_Error_objects_int_System_object_34

// @f4 0x142b43e40
namespace ns_init_std_num_put_id_68 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_68()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_68

// @f4 0x142b43e50
namespace ns_init_std_num_put_id_69 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_69()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_69

// @f4 0x142b43e60
namespace ns_init_std_Error_objects_int_Generic_object_31 {
void atexit_std_Error_objects_int_Generic_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_31);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_31

// @f4 0x142b43e70
namespace ns_init_std_Error_objects_int_Iostream_object_31 {
void atexit_std_Error_objects_int_Iostream_object_31();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_31);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_31

// @f4 0x142b43e80
namespace ns_init_std_Error_objects_int_System_object_35 {
void atexit_std_Error_objects_int_System_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_36);
}
}   // namespace ns_init_std_Error_objects_int_System_object_35

// @f4 0x142b43e90
namespace ns_init_std_num_put_id_70 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_70()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_70

// @f4 0x142b43ea0
namespace ns_init_std_num_put_id_71 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_71()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_71

// @f4 0x142b43eb0
namespace ns_init_std_Error_objects_int_Generic_object_32 {
void atexit_std_Error_objects_int_Generic_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_32);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_32

// @f4 0x142b43ec0
namespace ns_init_std_Error_objects_int_Iostream_object_32 {
void atexit_std_Error_objects_int_Iostream_object_32();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_32);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_32

// @f4 0x142b43ed0
namespace ns_init_std_Error_objects_int_System_object_36 {
void atexit_std_Error_objects_int_System_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_37);
}
}   // namespace ns_init_std_Error_objects_int_System_object_36

// @f4 0x142b43ee0
namespace ns_init_std_num_put_id_72 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_72()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_72

// @f4 0x142b43ef0
namespace ns_init_std_num_put_id_73 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_73()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_73

// @f4 0x142b43f00
namespace ns_init_std_Error_objects_int_Generic_object_33 {
void atexit_std_Error_objects_int_Generic_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_33);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_33

// @f4 0x142b43f10
namespace ns_init_std_Error_objects_int_Iostream_object_33 {
void atexit_std_Error_objects_int_Iostream_object_33();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_33);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_33

// @f4 0x142b43f20
namespace ns_init_std_Error_objects_int_System_object_37 {
void atexit_std_Error_objects_int_System_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_38);
}
}   // namespace ns_init_std_Error_objects_int_System_object_37

// @f4 0x142b43f30
namespace ns_init_std_num_put_id_74 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_74()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_74

// @f4 0x142b43f40
namespace ns_init_std_num_put_id_75 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_75()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_75

// @f4 0x142b43f50
namespace ns_init_std_Error_objects_int_Generic_object_34 {
void atexit_std_Error_objects_int_Generic_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_34);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_34

// @f4 0x142b43f60
namespace ns_init_std_Error_objects_int_Iostream_object_34 {
void atexit_std_Error_objects_int_Iostream_object_34();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_34);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_34

// @f4 0x142b43f70
namespace ns_init_std_Error_objects_int_System_object_38 {
void atexit_std_Error_objects_int_System_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_39);
}
}   // namespace ns_init_std_Error_objects_int_System_object_38

// @f4 0x142b43f80
namespace ns_init_std_num_put_id_76 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_76()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_76

// @f4 0x142b43f90
namespace ns_init_std_num_put_id_77 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_77()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_77

// @f4 0x142b43fa0
namespace ns_init_std_Error_objects_int_Generic_object_35 {
void atexit_std_Error_objects_int_Generic_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_35);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_35

// @f4 0x142b43fb0
namespace ns_init_std_Error_objects_int_Iostream_object_35 {
void atexit_std_Error_objects_int_Iostream_object_35();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_35);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_35

// @f4 0x142b43fc0
namespace ns_init_std_Error_objects_int_System_object_39 {
void atexit_std_Error_objects_int_System_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_40);
}
}   // namespace ns_init_std_Error_objects_int_System_object_39

// @f4 0x142b43fd0
namespace ns_init_std_num_put_id_78 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_78()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_78

// @f4 0x142b43fe0
namespace ns_init_std_num_put_id_79 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_79()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_79

// @f4 0x142b43ff0
namespace ns_init_std_Error_objects_int_Generic_object_36 {
void atexit_std_Error_objects_int_Generic_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_36);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_36

// @f4 0x142b44000
namespace ns_init_std_Error_objects_int_Iostream_object_36 {
void atexit_std_Error_objects_int_Iostream_object_36();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_36);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_36

// @f4 0x142b44010
namespace ns_init_std_Error_objects_int_System_object_40 {
void atexit_std_Error_objects_int_System_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_41);
}
}   // namespace ns_init_std_Error_objects_int_System_object_40

// @f4 0x142b44020
namespace ns_init_std_num_put_id_80 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_80()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_80

// @f4 0x142b44030
namespace ns_init_std_num_put_id_81 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_81()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_81

// @f4 0x142b44040
namespace ns_init_std_Error_objects_int_Generic_object_37 {
void atexit_std_Error_objects_int_Generic_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_37);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_37

// @f4 0x142b44050
namespace ns_init_std_Error_objects_int_Iostream_object_37 {
void atexit_std_Error_objects_int_Iostream_object_37();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_37);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_37

// @f4 0x142b44060
namespace ns_init_std_Error_objects_int_System_object_41 {
void atexit_std_Error_objects_int_System_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_42);
}
}   // namespace ns_init_std_Error_objects_int_System_object_41

// @f4 0x142b44070
namespace ns_init_std_num_put_id_82 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_82()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_82

// @f4 0x142b44080
namespace ns_init_std_num_put_id_83 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_83()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_83

// @f4 0x142b44090
namespace ns_init_std_Error_objects_int_Generic_object_38 {
void atexit_std_Error_objects_int_Generic_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_38);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_38

// @f4 0x142b440a0
namespace ns_init_std_Error_objects_int_Iostream_object_38 {
void atexit_std_Error_objects_int_Iostream_object_38();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_38);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_38

// @f4 0x142b440b0
namespace ns_init_std_Error_objects_int_System_object_42 {
void atexit_std_Error_objects_int_System_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_43);
}
}   // namespace ns_init_std_Error_objects_int_System_object_42

// @f4 0x142b440c0
namespace ns_init_std_num_put_id_84 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_84()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_84

// @f4 0x142b440d0
namespace ns_init_std_num_put_id_85 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_85()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_85

// @f4 0x142b440e0
namespace ns_init_std_Error_objects_int_Generic_object_39 {
void atexit_std_Error_objects_int_Generic_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_39);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_39

// @f4 0x142b440f0
namespace ns_init_std_Error_objects_int_Iostream_object_39 {
void atexit_std_Error_objects_int_Iostream_object_39();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_39);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_39

// @f4 0x142b44100
namespace ns_init_std_Error_objects_int_System_object_43 {
void atexit_std_Error_objects_int_System_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_44);
}
}   // namespace ns_init_std_Error_objects_int_System_object_43

// @f4 0x142b44110
namespace ns_init_std_num_put_id_86 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_86()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_86

// @f4 0x142b44120
namespace ns_init_std_num_put_id_87 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_87()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_87

// @f4 0x142b44130
namespace ns_init_std_Error_objects_int_Generic_object_40 {
void atexit_std_Error_objects_int_Generic_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_40);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_40

// @f4 0x142b44140
namespace ns_init_std_Error_objects_int_Iostream_object_40 {
void atexit_std_Error_objects_int_Iostream_object_40();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_40);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_40

// @f4 0x142b44150
namespace ns_init_std_Error_objects_int_System_object_44 {
void atexit_std_Error_objects_int_System_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_45);
}
}   // namespace ns_init_std_Error_objects_int_System_object_44

// @f4 0x142b44160
namespace ns_init_std_num_put_id_88 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_88()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_88

// @f4 0x142b44170
namespace ns_init_std_num_put_id_89 {
extern void* std_num_put_id_2;

void init_std_num_put_id_89()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_89

// @f4 0x142b44180
namespace ns_init_std_Error_objects_int_Generic_object_41 {
void atexit_std_Error_objects_int_Generic_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_41);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_41

// @f4 0x142b44190
namespace ns_init_std_Error_objects_int_Iostream_object_41 {
void atexit_std_Error_objects_int_Iostream_object_41();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_41);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_41

// @f4 0x142b441a0
namespace ns_init_std_Error_objects_int_System_object_45 {
void atexit_std_Error_objects_int_System_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_46);
}
}   // namespace ns_init_std_Error_objects_int_System_object_45

// @f4 0x142b441b0
namespace ns_init_std_num_put_id_90 {
extern void* std_num_put_id;

void init_std_num_put_id_90()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_90

// @f4 0x142b441c0
namespace ns_init_std_num_put_id_91 {
extern void* std_num_put_id_2;

void init_std_num_put_id_91()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_91

// @f4 0x142b441d0
namespace ns_init_std_Error_objects_int_Generic_object_42 {
void atexit_std_Error_objects_int_Generic_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_42);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_42

// @f4 0x142b441e0
namespace ns_init_std_Error_objects_int_Iostream_object_42 {
void atexit_std_Error_objects_int_Iostream_object_42();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_42);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_42

// @f4 0x142b441f0
namespace ns_init_std_Error_objects_int_System_object_46 {
void atexit_std_Error_objects_int_System_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_47);
}
}   // namespace ns_init_std_Error_objects_int_System_object_46

// @f4 0x142b44200
namespace ns_init_std_num_put_id_92 {
extern void* std_num_put_id;

void init_std_num_put_id_92()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_92

// @f4 0x142b44210
namespace ns_init_std_num_put_id_93 {
extern void* std_num_put_id_2;

void init_std_num_put_id_93()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_93

// @f4 0x142b44220
namespace ns_init_std_Error_objects_int_Generic_object_43 {
void atexit_std_Error_objects_int_Generic_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_43);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_43

// @f4 0x142b44230
namespace ns_init_std_Error_objects_int_Iostream_object_43 {
void atexit_std_Error_objects_int_Iostream_object_43();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_43);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_43

// @f4 0x142b44240
namespace ns_init_std_Error_objects_int_System_object_47 {
void atexit_std_Error_objects_int_System_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_48);
}
}   // namespace ns_init_std_Error_objects_int_System_object_47

// @f4 0x142b44250
namespace ns_init_std_num_put_id_94 {
extern void* std_num_put_id;

void init_std_num_put_id_94()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_94

// @f4 0x142b44260
namespace ns_init_std_num_put_id_95 {
extern void* std_num_put_id_2;

void init_std_num_put_id_95()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_95

// @f4 0x142b44270
namespace ns_init_std_Error_objects_int_Generic_object_44 {
void atexit_std_Error_objects_int_Generic_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_44);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_44

// @f4 0x142b44280
namespace ns_init_std_Error_objects_int_Iostream_object_44 {
void atexit_std_Error_objects_int_Iostream_object_44();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_44);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_44

// @f4 0x142b44290
namespace ns_init_std_Error_objects_int_System_object_48 {
void atexit_std_Error_objects_int_System_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_49);
}
}   // namespace ns_init_std_Error_objects_int_System_object_48

// @f4 0x142b442a0
namespace ns_init_std_num_put_id_96 {
extern void* std_num_put_id;

void init_std_num_put_id_96()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_96

// @f4 0x142b442b0
namespace ns_init_std_num_put_id_97 {
extern void* std_num_put_id_2;

void init_std_num_put_id_97()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_97

// @f4 0x142b442c0
namespace ns_init_std_Error_objects_int_Generic_object_45 {
void atexit_std_Error_objects_int_Generic_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_45);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_45

// @f4 0x142b442d0
namespace ns_init_std_Error_objects_int_Iostream_object_45 {
void atexit_std_Error_objects_int_Iostream_object_45();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_45);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_45

// @f4 0x142b442e0
namespace ns_init_std_Error_objects_int_System_object_49 {
void atexit_std_Error_objects_int_System_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_50);
}
}   // namespace ns_init_std_Error_objects_int_System_object_49

// @f4 0x142b442f0
namespace ns_init_std_num_put_id_98 {
extern void* std_num_put_id;

void init_std_num_put_id_98()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_98

// @f4 0x142b44300
namespace ns_init_std_num_put_id_99 {
extern void* std_num_put_id_2;

void init_std_num_put_id_99()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_99

// @f4 0x142b44310
namespace ns_init_std_Error_objects_int_Generic_object_46 {
void atexit_std_Error_objects_int_Generic_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_46);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_46

// @f4 0x142b44320
namespace ns_init_std_Error_objects_int_Iostream_object_46 {
void atexit_std_Error_objects_int_Iostream_object_46();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_46);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_46

// @f4 0x142b44330
namespace ns_init_std_Error_objects_int_System_object_50 {
void atexit_std_Error_objects_int_System_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_51);
}
}   // namespace ns_init_std_Error_objects_int_System_object_50

// @f4 0x142b44340
namespace ns_init_std_num_put_id_100 {
extern void* std_num_put_id;

void init_std_num_put_id_100()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_100

// @f4 0x142b44350
namespace ns_init_std_num_put_id_101 {
extern void* std_num_put_id_2;

void init_std_num_put_id_101()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_101

// @f4 0x142b44360
namespace ns_init_std_Error_objects_int_Generic_object_47 {
void atexit_std_Error_objects_int_Generic_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_47);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_47

// @f4 0x142b44370
namespace ns_init_std_Error_objects_int_Iostream_object_47 {
void atexit_std_Error_objects_int_Iostream_object_47();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_47);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_47

// @f4 0x142b44380
namespace ns_init_std_Error_objects_int_System_object_51 {
void atexit_std_Error_objects_int_System_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_52);
}
}   // namespace ns_init_std_Error_objects_int_System_object_51

// @f4 0x142b44390
namespace ns_init_std_num_put_id_102 {
extern void* std_num_put_id;

void init_std_num_put_id_102()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_102

// @f4 0x142b443a0
namespace ns_init_std_num_put_id_103 {
extern void* std_num_put_id_2;

void init_std_num_put_id_103()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_103

// @f4 0x142b443b0
namespace ns_init_std_Error_objects_int_Generic_object_48 {
void atexit_std_Error_objects_int_Generic_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_48);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_48

// @f4 0x142b443c0
namespace ns_init_std_Error_objects_int_Iostream_object_48 {
void atexit_std_Error_objects_int_Iostream_object_48();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_48);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_48

// @f4 0x142b443d0
namespace ns_init_std_Error_objects_int_System_object_52 {
void atexit_std_Error_objects_int_System_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_53);
}
}   // namespace ns_init_std_Error_objects_int_System_object_52

// @f4 0x142b443e0
namespace ns_init_std_num_put_id_104 {
extern void* std_num_put_id;

void init_std_num_put_id_104()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_104

// @f4 0x142b443f0
namespace ns_init_std_num_put_id_105 {
extern void* std_num_put_id_2;

void init_std_num_put_id_105()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_105

// @f4 0x142b44400
namespace ns_init_std_Error_objects_int_Generic_object_49 {
void atexit_std_Error_objects_int_Generic_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_49);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_49

// @f4 0x142b44410
namespace ns_init_std_Error_objects_int_Iostream_object_49 {
void atexit_std_Error_objects_int_Iostream_object_49();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_49);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_49

// @f4 0x142b44420
namespace ns_init_std_Error_objects_int_System_object_53 {
void atexit_std_Error_objects_int_System_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_54);
}
}   // namespace ns_init_std_Error_objects_int_System_object_53

// @f4 0x142b44430
namespace ns_init_std_num_put_id_106 {
extern void* std_num_put_id;

void init_std_num_put_id_106()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_106

// @f4 0x142b44440
namespace ns_init_std_num_put_id_107 {
extern void* std_num_put_id_2;

void init_std_num_put_id_107()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_107

// @f4 0x142b44450
namespace ns_init_std_Error_objects_int_Generic_object_50 {
void atexit_std_Error_objects_int_Generic_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_50);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_50

// @f4 0x142b44460
namespace ns_init_std_Error_objects_int_Iostream_object_50 {
void atexit_std_Error_objects_int_Iostream_object_50();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_50);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_50

// @f4 0x142b44470
namespace ns_init_std_Error_objects_int_System_object_54 {
void atexit_std_Error_objects_int_System_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_55);
}
}   // namespace ns_init_std_Error_objects_int_System_object_54

// @f4 0x142b44480
namespace ns_init_std_num_put_id_108 {
extern void* std_num_put_id;

void init_std_num_put_id_108()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_108

// @f4 0x142b44490
namespace ns_init_std_num_put_id_109 {
extern void* std_num_put_id_2;

void init_std_num_put_id_109()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_109

// @f4 0x142b444a0
namespace ns_init_std_Error_objects_int_Generic_object_51 {
void atexit_std_Error_objects_int_Generic_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_51);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_51

// @f4 0x142b444b0
namespace ns_init_std_Error_objects_int_Iostream_object_51 {
void atexit_std_Error_objects_int_Iostream_object_51();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_51);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_51

// @f4 0x142b444c0
namespace ns_init_std_Error_objects_int_System_object_55 {
void atexit_std_Error_objects_int_System_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_56);
}
}   // namespace ns_init_std_Error_objects_int_System_object_55

// @f4 0x142b444d0
namespace ns_init_std_num_put_id_110 {
extern void* std_num_put_id;

void init_std_num_put_id_110()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_110

// @f4 0x142b444e0
namespace ns_init_std_num_put_id_111 {
extern void* std_num_put_id_2;

void init_std_num_put_id_111()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_111

// @f4 0x142b444f0
namespace ns_init_std_Error_objects_int_Generic_object_52 {
void atexit_std_Error_objects_int_Generic_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_52);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_52

// @f4 0x142b44500
namespace ns_init_std_Error_objects_int_Iostream_object_52 {
void atexit_std_Error_objects_int_Iostream_object_52();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_52);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_52

// @f4 0x142b44510
namespace ns_init_std_Error_objects_int_System_object_56 {
void atexit_std_Error_objects_int_System_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_57);
}
}   // namespace ns_init_std_Error_objects_int_System_object_56

// @f4 0x142b44520
namespace ns_init_std_num_put_id_112 {
extern void* std_num_put_id;

void init_std_num_put_id_112()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_112

// @f4 0x142b44530
namespace ns_init_std_num_put_id_113 {
extern void* std_num_put_id_2;

void init_std_num_put_id_113()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_113

// @f4 0x142b44540
namespace ns_init_std_Error_objects_int_Generic_object_53 {
void atexit_std_Error_objects_int_Generic_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_53);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_53

// @f4 0x142b44550
namespace ns_init_std_Error_objects_int_Iostream_object_53 {
void atexit_std_Error_objects_int_Iostream_object_53();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_53);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_53

// @f4 0x142b44560
namespace ns_init_std_Error_objects_int_System_object_57 {
void atexit_std_Error_objects_int_System_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_58);
}
}   // namespace ns_init_std_Error_objects_int_System_object_57

// @f4 0x142b44570
namespace ns_init_std_num_put_id_114 {
extern void* std_num_put_id;

void init_std_num_put_id_114()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_114

// @f4 0x142b44580
namespace ns_init_std_num_put_id_115 {
extern void* std_num_put_id_2;

void init_std_num_put_id_115()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_115

// @f4 0x142b44590
namespace ns_init_std_Error_objects_int_Generic_object_54 {
void atexit_std_Error_objects_int_Generic_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_54);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_54

// @f4 0x142b445a0
namespace ns_init_std_Error_objects_int_Iostream_object_54 {
void atexit_std_Error_objects_int_Iostream_object_54();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_54);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_54

// @f4 0x142b445b0
namespace ns_init_std_Error_objects_int_System_object_58 {
void atexit_std_Error_objects_int_System_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_59);
}
}   // namespace ns_init_std_Error_objects_int_System_object_58

// @f4 0x142b445c0
namespace ns_init_std_num_put_id_116 {
extern void* std_num_put_id;

void init_std_num_put_id_116()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_116

// @f4 0x142b445d0
namespace ns_init_std_num_put_id_117 {
extern void* std_num_put_id_2;

void init_std_num_put_id_117()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_117

// @f4 0x142b445e0
namespace ns_init_std_Error_objects_int_Generic_object_55 {
void atexit_std_Error_objects_int_Generic_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_55);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_55

// @f4 0x142b445f0
namespace ns_init_std_Error_objects_int_Iostream_object_55 {
void atexit_std_Error_objects_int_Iostream_object_55();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_55);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_55

// @f4 0x142b44600
namespace ns_init_std_Error_objects_int_System_object_59 {
void atexit_std_Error_objects_int_System_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_60);
}
}   // namespace ns_init_std_Error_objects_int_System_object_59

// @f4 0x142b44610
namespace ns_init_std_num_put_id_118 {
extern void* std_num_put_id;

void init_std_num_put_id_118()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_118

// @f4 0x142b44620
namespace ns_init_std_num_put_id_119 {
extern void* std_num_put_id_2;

void init_std_num_put_id_119()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_119

// @f4 0x142b44630
namespace ns_init_std_Error_objects_int_Generic_object_56 {
void atexit_std_Error_objects_int_Generic_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_56);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_56

// @f4 0x142b44640
namespace ns_init_std_Error_objects_int_Iostream_object_56 {
void atexit_std_Error_objects_int_Iostream_object_56();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_56);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_56

// @f4 0x142b44650
namespace ns_init_std_Error_objects_int_System_object_60 {
void atexit_std_Error_objects_int_System_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_61);
}
}   // namespace ns_init_std_Error_objects_int_System_object_60

// @f4 0x142b44660
namespace ns_init_std_num_put_id_120 {
extern void* std_num_put_id;

void init_std_num_put_id_120()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_120

// @f4 0x142b44670
namespace ns_init_std_num_put_id_121 {
extern void* std_num_put_id_2;

void init_std_num_put_id_121()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_121

// @f4 0x142b44680
namespace ns_init_std_Error_objects_int_Generic_object_57 {
void atexit_std_Error_objects_int_Generic_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_57);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_57

// @f4 0x142b44690
namespace ns_init_std_Error_objects_int_Iostream_object_57 {
void atexit_std_Error_objects_int_Iostream_object_57();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_57);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_57

// @f4 0x142b446a0
namespace ns_init_std_Error_objects_int_System_object_61 {
void atexit_std_Error_objects_int_System_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_62);
}
}   // namespace ns_init_std_Error_objects_int_System_object_61

// @f4 0x142b446b0
namespace ns_init_std_num_put_id_122 {
extern void* std_num_put_id;

void init_std_num_put_id_122()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_122

// @f4 0x142b446c0
namespace ns_init_std_num_put_id_123 {
extern void* std_num_put_id_2;

void init_std_num_put_id_123()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_123

// @f4 0x142b446d0
namespace ns_init_std_Error_objects_int_Generic_object_58 {
void atexit_std_Error_objects_int_Generic_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_58);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_58

// @f4 0x142b446e0
namespace ns_init_std_Error_objects_int_Iostream_object_58 {
void atexit_std_Error_objects_int_Iostream_object_58();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_58);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_58

// @f4 0x142b446f0
namespace ns_init_std_Error_objects_int_System_object_62 {
void atexit_std_Error_objects_int_System_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_63);
}
}   // namespace ns_init_std_Error_objects_int_System_object_62

// @f4 0x142b44700
namespace ns_init_std_num_put_id_124 {
extern void* std_num_put_id;

void init_std_num_put_id_124()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_124

// @f4 0x142b44710
namespace ns_init_std_num_put_id_125 {
extern void* std_num_put_id_2;

void init_std_num_put_id_125()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_125

// @f4 0x142b44720
namespace ns_init_std_Error_objects_int_Generic_object_59 {
void atexit_std_Error_objects_int_Generic_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_59);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_59

// @f4 0x142b44730
namespace ns_init_std_Error_objects_int_Iostream_object_59 {
void atexit_std_Error_objects_int_Iostream_object_59();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_59);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_59

// @f4 0x142b44740
namespace ns_init_std_Error_objects_int_System_object_63 {
void atexit_std_Error_objects_int_System_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_64);
}
}   // namespace ns_init_std_Error_objects_int_System_object_63

// @f4 0x142b44750
namespace ns_init_std_num_put_id_126 {
extern void* std_num_put_id;

void init_std_num_put_id_126()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_126

// @f4 0x142b44760
namespace ns_init_std_num_put_id_127 {
extern void* std_num_put_id_2;

void init_std_num_put_id_127()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_127

// @f4 0x142b44770
namespace ns_init_std_Error_objects_int_Generic_object_60 {
void atexit_std_Error_objects_int_Generic_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_60);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_60

// @f4 0x142b44780
namespace ns_init_std_Error_objects_int_Iostream_object_60 {
void atexit_std_Error_objects_int_Iostream_object_60();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_60);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_60

// @f4 0x142b44790
namespace ns_init_std_Error_objects_int_System_object_64 {
void atexit_std_Error_objects_int_System_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_65);
}
}   // namespace ns_init_std_Error_objects_int_System_object_64

// @f4 0x142b447a0
namespace ns_init_std_num_put_id_128 {
extern void* std_num_put_id;

void init_std_num_put_id_128()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_128

// @f4 0x142b447b0
namespace ns_init_std_num_put_id_129 {
extern void* std_num_put_id_2;

void init_std_num_put_id_129()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_129

// @f4 0x142b447c0
namespace ns_init_std_Error_objects_int_Generic_object_61 {
void atexit_std_Error_objects_int_Generic_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_61);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_61

// @f4 0x142b447d0
namespace ns_init_std_Error_objects_int_Iostream_object_61 {
void atexit_std_Error_objects_int_Iostream_object_61();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_61);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_61

// @f4 0x142b447e0
namespace ns_init_std_Error_objects_int_System_object_65 {
void atexit_std_Error_objects_int_System_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_66);
}
}   // namespace ns_init_std_Error_objects_int_System_object_65

// @f4 0x142b447f0
namespace ns_init_std_num_put_id_130 {
extern void* std_num_put_id;

void init_std_num_put_id_130()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_130

// @f4 0x142b44800
namespace ns_init_std_num_put_id_131 {
extern void* std_num_put_id_2;

void init_std_num_put_id_131()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_131

// @f4 0x142b44810
namespace ns_init_std_Error_objects_int_Generic_object_62 {
void atexit_std_Error_objects_int_Generic_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_62);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_62

// @f4 0x142b44820
namespace ns_init_std_Error_objects_int_Iostream_object_62 {
void atexit_std_Error_objects_int_Iostream_object_62();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_62);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_62

// @f4 0x142b44830
namespace ns_init_std_Error_objects_int_System_object_66 {
void atexit_std_Error_objects_int_System_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_67);
}
}   // namespace ns_init_std_Error_objects_int_System_object_66

// @f4 0x142b44840
namespace ns_init_std_num_put_id_132 {
extern void* std_num_put_id;

void init_std_num_put_id_132()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_132

// @f4 0x142b44850
namespace ns_init_std_num_put_id_133 {
extern void* std_num_put_id_2;

void init_std_num_put_id_133()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_133

// @f4 0x142b44860
namespace ns_init_std_Error_objects_int_Generic_object_63 {
void atexit_std_Error_objects_int_Generic_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_63);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_63

// @f4 0x142b44870
namespace ns_init_std_Error_objects_int_Iostream_object_63 {
void atexit_std_Error_objects_int_Iostream_object_63();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_63);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_63

// @f4 0x142b44880
namespace ns_init_std_Error_objects_int_System_object_67 {
void atexit_std_Error_objects_int_System_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_68);
}
}   // namespace ns_init_std_Error_objects_int_System_object_67

// @f4 0x142b44890
namespace ns_init_std_num_put_id_134 {
extern void* std_num_put_id;

void init_std_num_put_id_134()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_134

// @f4 0x142b448a0
namespace ns_init_std_num_put_id_135 {
extern void* std_num_put_id_2;

void init_std_num_put_id_135()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_135

// @f4 0x142b448b0
namespace ns_init_std_Error_objects_int_Generic_object_64 {
void atexit_std_Error_objects_int_Generic_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_64);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_64

// @f4 0x142b448c0
namespace ns_init_std_Error_objects_int_Iostream_object_64 {
void atexit_std_Error_objects_int_Iostream_object_64();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_64);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_64

// @f4 0x142b448d0
namespace ns_init_std_Error_objects_int_System_object_68 {
void atexit_std_Error_objects_int_System_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_69);
}
}   // namespace ns_init_std_Error_objects_int_System_object_68

// @f4 0x142b448e0
namespace ns_init_std_num_put_id_136 {
extern void* std_num_put_id;

void init_std_num_put_id_136()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_136

// @f4 0x142b448f0
namespace ns_init_std_num_put_id_137 {
extern void* std_num_put_id_2;

void init_std_num_put_id_137()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_137

// @f4 0x142b44900
namespace ns_init_std_Error_objects_int_Generic_object_65 {
void atexit_std_Error_objects_int_Generic_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_65);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_65

// @f4 0x142b44910
namespace ns_init_std_Error_objects_int_Iostream_object_65 {
void atexit_std_Error_objects_int_Iostream_object_65();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_65);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_65

// @f4 0x142b44920
namespace ns_init_std_Error_objects_int_System_object_69 {
void atexit_std_Error_objects_int_System_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_70);
}
}   // namespace ns_init_std_Error_objects_int_System_object_69

// @f4 0x142b44930
namespace ns_init_std_num_put_id_138 {
extern void* std_num_put_id;

void init_std_num_put_id_138()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_138

// @f4 0x142b44940
namespace ns_init_std_num_put_id_139 {
extern void* std_num_put_id_2;

void init_std_num_put_id_139()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_139

// @f4 0x142b44950
namespace ns_init_std_Error_objects_int_Generic_object_66 {
void atexit_std_Error_objects_int_Generic_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_66);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_66

// @f4 0x142b44960
namespace ns_init_std_Error_objects_int_Iostream_object_66 {
void atexit_std_Error_objects_int_Iostream_object_66();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_66);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_66

// @f4 0x142b44970
namespace ns_init_std_Error_objects_int_System_object_70 {
void atexit_std_Error_objects_int_System_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_71);
}
}   // namespace ns_init_std_Error_objects_int_System_object_70

// @f4 0x142b44980
namespace ns_init_std_num_put_id_140 {
extern void* std_num_put_id;

void init_std_num_put_id_140()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_140

// @f4 0x142b44990
namespace ns_init_std_num_put_id_141 {
extern void* std_num_put_id_2;

void init_std_num_put_id_141()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_141

// @f4 0x142b449a0
namespace ns_init_std_Error_objects_int_Generic_object_67 {
void atexit_std_Error_objects_int_Generic_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_67);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_67

// @f4 0x142b449b0
namespace ns_init_std_Error_objects_int_Iostream_object_67 {
void atexit_std_Error_objects_int_Iostream_object_67();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_67);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_67

// @f4 0x142b449c0
namespace ns_init_std_Error_objects_int_System_object_71 {
void atexit_std_Error_objects_int_System_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_72);
}
}   // namespace ns_init_std_Error_objects_int_System_object_71

// @f4 0x142b449d0
namespace ns_init_std_num_put_id_142 {
extern void* std_num_put_id;

void init_std_num_put_id_142()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_142

// @f4 0x142b449e0
namespace ns_init_std_num_put_id_143 {
extern void* std_num_put_id_2;

void init_std_num_put_id_143()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_143

// @f4 0x142b449f0
namespace ns_init_std_Error_objects_int_Generic_object_68 {
void atexit_std_Error_objects_int_Generic_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_68);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_68

// @f4 0x142b44a00
namespace ns_init_std_Error_objects_int_Iostream_object_68 {
void atexit_std_Error_objects_int_Iostream_object_68();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_68);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_68

// @f4 0x142b44a10
namespace ns_init_std_Error_objects_int_System_object_72 {
void atexit_std_Error_objects_int_System_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_73);
}
}   // namespace ns_init_std_Error_objects_int_System_object_72

// @f4 0x142b44a20
namespace ns_init_std_num_put_id_144 {
extern void* std_num_put_id;

void init_std_num_put_id_144()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_144

// @f4 0x142b44a30
namespace ns_init_std_num_put_id_145 {
extern void* std_num_put_id_2;

void init_std_num_put_id_145()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_145

// @f4 0x142b44a40
namespace ns_init_std_Error_objects_int_Generic_object_69 {
void atexit_std_Error_objects_int_Generic_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_69);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_69

// @f4 0x142b44a50
namespace ns_init_std_Error_objects_int_Iostream_object_69 {
void atexit_std_Error_objects_int_Iostream_object_69();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_69);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_69

// @f4 0x142b44a60
namespace ns_init_std_Error_objects_int_System_object_73 {
void atexit_std_Error_objects_int_System_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_74);
}
}   // namespace ns_init_std_Error_objects_int_System_object_73

// @f4 0x142b44a70
namespace ns_init_std_num_put_id_146 {
extern void* std_num_put_id;

void init_std_num_put_id_146()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_146

// @f4 0x142b44a80
namespace ns_init_std_num_put_id_147 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_147()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_147

// @f4 0x142b44a90
namespace ns_init_std_Error_objects_int_Generic_object_70 {
void atexit_std_Error_objects_int_Generic_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_70);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_70

// @f4 0x142b44aa0
namespace ns_init_std_Error_objects_int_Iostream_object_70 {
void atexit_std_Error_objects_int_Iostream_object_70();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_70);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_70

// @f4 0x142b44ab0
namespace ns_init_std_Error_objects_int_System_object_74 {
void atexit_std_Error_objects_int_System_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_75);
}
}   // namespace ns_init_std_Error_objects_int_System_object_74

// @f4 0x142b44ac0
namespace ns_init_std_num_put_id_148 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_148()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_148

// @f4 0x142b44ad0
namespace ns_init_std_num_put_id_149 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_149()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_149

// @f4 0x142b44ae0
namespace ns_init_std_Error_objects_int_Generic_object_71 {
void atexit_std_Error_objects_int_Generic_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_71);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_71

// @f4 0x142b44af0
namespace ns_init_std_Error_objects_int_Iostream_object_71 {
void atexit_std_Error_objects_int_Iostream_object_71();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_71);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_71

// @f4 0x142b44b00
namespace ns_init_std_Error_objects_int_System_object_75 {
void atexit_std_Error_objects_int_System_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_76);
}
}   // namespace ns_init_std_Error_objects_int_System_object_75

// @f4 0x142b44b10
namespace ns_init_std_num_put_id_150 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_150()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_150

// @f4 0x142b44b20
namespace ns_init_std_num_put_id_151 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_151()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_151

// @f4 0x142b44b30
namespace ns_init_std_Error_objects_int_Generic_object_72 {
void atexit_std_Error_objects_int_Generic_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_72);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_72

// @f4 0x142b44b40
namespace ns_init_std_Error_objects_int_Iostream_object_72 {
void atexit_std_Error_objects_int_Iostream_object_72();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_72);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_72

// @f4 0x142b44b50
namespace ns_init_std_Error_objects_int_System_object_76 {
void atexit_std_Error_objects_int_System_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_77);
}
}   // namespace ns_init_std_Error_objects_int_System_object_76

// @f4 0x142b44b60
namespace ns_init_std_num_put_id_152 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_152()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_152

// @f4 0x142b44b70
namespace ns_init_std_num_put_id_153 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_153()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_153

// @f4 0x142b44b80
namespace ns_init_std_Error_objects_int_Generic_object_73 {
void atexit_std_Error_objects_int_Generic_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_73);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_73

// @f4 0x142b44b90
namespace ns_init_std_Error_objects_int_Iostream_object_73 {
void atexit_std_Error_objects_int_Iostream_object_73();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_73);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_73

// @f4 0x142b44ba0
namespace ns_init_std_Error_objects_int_System_object_77 {
void atexit_std_Error_objects_int_System_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_78);
}
}   // namespace ns_init_std_Error_objects_int_System_object_77

// @f4 0x142b44bb0
namespace ns_init_std_Error_objects_int_Generic_object_74 {
void atexit_std_Error_objects_int_Generic_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_74);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_74

// @f4 0x142b44bc0
namespace ns_init_std_Error_objects_int_Iostream_object_74 {
void atexit_std_Error_objects_int_Iostream_object_74();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_74);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_74

// @f4 0x142b44bd0
namespace ns_init_std_Error_objects_int_System_object_78 {
void atexit_std_Error_objects_int_System_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_79);
}
}   // namespace ns_init_std_Error_objects_int_System_object_78

// @f4 0x142b44be0
namespace ns_init_std_num_put_id_154 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_154()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_154

// @f4 0x142b44bf0
namespace ns_init_std_num_put_id_155 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_155()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_155

// @f4 0x142b44c00
namespace ns_init_std_Error_objects_int_Generic_object_75 {
void atexit_std_Error_objects_int_Generic_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_75);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_75

// @f4 0x142b44c10
namespace ns_init_std_Error_objects_int_Iostream_object_75 {
void atexit_std_Error_objects_int_Iostream_object_75();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_75);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_75

// @f4 0x142b44c20
namespace ns_init_std_Error_objects_int_System_object_79 {
void atexit_std_Error_objects_int_System_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_80);
}
}   // namespace ns_init_std_Error_objects_int_System_object_79

// @f4 0x142b44c30
namespace ns_init_std_num_put_id_156 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_156()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_156

// @f4 0x142b44c40
namespace ns_init_std_num_put_id_157 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_157()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_157

// @f4 0x142b44c50
namespace ns_init_std_Error_objects_int_Generic_object_76 {
void atexit_std_Error_objects_int_Generic_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_76);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_76

// @f4 0x142b44c60
namespace ns_init_std_Error_objects_int_Iostream_object_76 {
void atexit_std_Error_objects_int_Iostream_object_76();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_76);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_76

// @f4 0x142b44c70
namespace ns_init_std_Error_objects_int_System_object_80 {
void atexit_std_Error_objects_int_System_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_81);
}
}   // namespace ns_init_std_Error_objects_int_System_object_80

// @f4 0x142b44c80
namespace ns_init_std_num_put_id_158 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_158()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_158

// @f4 0x142b44c90
namespace ns_init_std_num_put_id_159 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_159()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_159

// @f4 0x142b44ca0
namespace ns_init_std_Error_objects_int_Generic_object_77 {
void atexit_std_Error_objects_int_Generic_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_77);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_77

// @f4 0x142b44cb0
namespace ns_init_std_Error_objects_int_Iostream_object_77 {
void atexit_std_Error_objects_int_Iostream_object_77();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_77);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_77

// @f4 0x142b44cc0
namespace ns_init_std_Error_objects_int_System_object_81 {
void atexit_std_Error_objects_int_System_object_82();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_82);
}
}   // namespace ns_init_std_Error_objects_int_System_object_81

// @f4 0x142b44cd0
namespace ns_init_std_num_put_id_160 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_160()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_160

// @f4 0x142b44ce0
namespace ns_init_std_num_put_id_161 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_161()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_161

// @f4 0x142b44cf0
namespace ns_init_std_Error_objects_int_Generic_object_78 {
void atexit_std_Error_objects_int_Generic_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_78);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_78

// @f4 0x142b44d00
namespace ns_init_std_Error_objects_int_Iostream_object_78 {
void atexit_std_Error_objects_int_Iostream_object_78();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_78);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_78

// @f4 0x142b44d10
namespace ns_init_std_Error_objects_int_System_object_82 {
void atexit_std_Error_objects_int_System_object_83();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_83);
}
}   // namespace ns_init_std_Error_objects_int_System_object_82

// @f4 0x142b44d20
namespace ns_init_std_num_put_id_162 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_162()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_162

// @f4 0x142b44d30
namespace ns_init_std_num_put_id_163 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_163()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_163

// @f4 0x142b44d40
namespace ns_init_std_Error_objects_int_Generic_object_79 {
void atexit_std_Error_objects_int_Generic_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_79);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_79

// @f4 0x142b44d50
namespace ns_init_std_Error_objects_int_Iostream_object_79 {
void atexit_std_Error_objects_int_Iostream_object_79();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_79);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_79

// @f4 0x142b44d60
namespace ns_init_std_Error_objects_int_System_object_83 {
void atexit_std_Error_objects_int_System_object_84();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_84);
}
}   // namespace ns_init_std_Error_objects_int_System_object_83

// @f4 0x142b44d70
namespace ns_init_std_num_put_id_164 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_164()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_164

// @f4 0x142b44d80
namespace ns_init_std_num_put_id_165 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_165()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_165

// @f4 0x142b44d90
namespace ns_init_std_Error_objects_int_Generic_object_80 {
void atexit_std_Error_objects_int_Generic_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_80);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_80

// @f4 0x142b44da0
namespace ns_init_std_Error_objects_int_Iostream_object_80 {
void atexit_std_Error_objects_int_Iostream_object_80();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_80);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_80

// @f4 0x142b44db0
namespace ns_init_std_Error_objects_int_System_object_84 {
void atexit_std_Error_objects_int_System_object_85();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_85);
}
}   // namespace ns_init_std_Error_objects_int_System_object_84

// @f4 0x142b44dc0
namespace ns_init_std_num_put_id_166 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_166()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_166

// @f4 0x142b44dd0
namespace ns_init_std_num_put_id_167 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_167() { std_num_put_id_2 = 0; }
}   // namespace ns_init_std_num_put_id_167

// @f4 0x142b44de0
namespace ns_init_std_Error_objects_int_Generic_object_81 {
void atexit_std_Error_objects_int_Generic_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_81);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_81

// @f4 0x142b44df0
namespace ns_init_std_Error_objects_int_Iostream_object_81 {
void atexit_std_Error_objects_int_Iostream_object_81();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_81);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_81

// @f4 0x142b44e00
namespace ns_init_std_Error_objects_int_System_object_85 {
void atexit_std_Error_objects_int_System_object_86();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_86);
}
}   // namespace ns_init_std_Error_objects_int_System_object_85

// @f4 0x142b44e10
namespace ns_init_std_num_put_id_168 {
extern uint64_t std_num_put_id;

void init_std_num_put_id_168()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_168

// @f4 0x142b44e20
namespace ns_init_std_num_put_id_169 {
extern uint64_t std_num_put_id_2;

void init_std_num_put_id_169()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_169

// @f4 0x142b44e30
namespace ns_init_std_Error_objects_int_Generic_object_82 {
void atexit_std_Error_objects_int_Generic_object_82();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_82);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_82

// @f4 0x142b44e40
namespace ns_init_std_Error_objects_int_Iostream_object_82 {
void atexit_std_Error_objects_int_Iostream_object_82();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_82);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_82

// @f4 0x142b44e50
namespace ns_init_std_Error_objects_int_System_object_86 {
void atexit_std_Error_objects_int_System_object_87();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_87);
}
}   // namespace ns_init_std_Error_objects_int_System_object_86

// @f4 0x142b44e60
namespace ns_init_std_num_put_id_170 {

extern uint64_t std_num_put_id;

void init_std_num_put_id_170()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_170

// @f4 0x142b44e70
namespace ns_init_std_num_put_id_171 {

extern uint64_t std_num_put_id_2;

void init_std_num_put_id_171()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_171

// @f4 0x142b44e80
namespace ns_init_std_Error_objects_int_Generic_object_83 {
void atexit_std_Error_objects_int_Generic_object_83();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_83);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_83

// @f4 0x142b44e90
namespace ns_init_std_Error_objects_int_Iostream_object_83 {
void atexit_std_Error_objects_int_Iostream_object_83();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_83);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_83

// @f4 0x142b44ea0
namespace ns_init_std_Error_objects_int_System_object_87 {
void atexit_std_Error_objects_int_System_object_88();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_88);
}
}   // namespace ns_init_std_Error_objects_int_System_object_87

// @f4 0x142b44eb0
namespace ns_init_std_num_put_id_172 {

extern uint64_t std_num_put_id;

void init_std_num_put_id_172()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_172

// @f4 0x142b44ec0
namespace ns_init_std_num_put_id_173 {

extern uint64_t std_num_put_id_2;

void init_std_num_put_id_173()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_173

// @f4 0x142b44ed0
namespace ns_init_std_Error_objects_int_Generic_object_84 {
void atexit_std_Error_objects_int_Generic_object_84();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_84);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_84

// @f4 0x142b44ee0
namespace ns_init_std_Error_objects_int_Iostream_object_84 {
void atexit_std_Error_objects_int_Iostream_object_84();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_84);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_84

// @f4 0x142b44ef0
namespace ns_init_std_Error_objects_int_System_object_88 {
void atexit_std_Error_objects_int_System_object_89();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_89);
}
}   // namespace ns_init_std_Error_objects_int_System_object_88

// @f4 0x142b44f00
namespace ns_init_std_num_put_id_174 {

extern uint64_t std_num_put_id;

void init_std_num_put_id_174()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_174

// @f4 0x142b44f10
namespace ns_init_std_num_put_id_175 {

extern uint64_t std_num_put_id_2;

void init_std_num_put_id_175()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_175

// @f4 0x142b44f20
namespace ns_init_std_Error_objects_int_Generic_object_85 {
void atexit_std_Error_objects_int_Generic_object_85();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_85);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_85

// @f4 0x142b44f30
namespace ns_init_std_Error_objects_int_Iostream_object_85 {
void atexit_std_Error_objects_int_Iostream_object_85();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_85);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_85

// @f4 0x142b44f40
namespace ns_init_std_Error_objects_int_System_object_89 {
void atexit_std_Error_objects_int_System_object_90();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_90);
}
}   // namespace ns_init_std_Error_objects_int_System_object_89

// @f4 0x142b44f50
namespace ns_init_std_num_put_id_176 {

extern uint64_t std_num_put_id;

void init_std_num_put_id_176()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_176

// @f4 0x142b44f60
namespace ns_init_std_num_put_id_177 {

extern uint64_t std_num_put_id_2;

void init_std_num_put_id_177()
{
    std_num_put_id_2 = 0;
}
}   // namespace ns_init_std_num_put_id_177

// @f4 0x142b44f70
namespace ns_init_std_Error_objects_int_Generic_object_86 {
void atexit_std_Error_objects_int_Generic_object_86();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_86);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_86

// @f4 0x142b44f80
namespace ns_init_std_Error_objects_int_Iostream_object_86 {
void atexit_std_Error_objects_int_Iostream_object_86();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_86);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_86

// @f4 0x142b44f90
namespace ns_init_std_Error_objects_int_System_object_90 {
void atexit_std_Error_objects_int_System_object_91();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_91);
}
}   // namespace ns_init_std_Error_objects_int_System_object_90

// @f4 0x142b44fa0
namespace ns_init_std_num_put_id_178 {
extern void* std_num_put_id;

void init_std_num_put_id_178()
{
    std_num_put_id = 0;
}
}   // namespace ns_init_std_num_put_id_178
