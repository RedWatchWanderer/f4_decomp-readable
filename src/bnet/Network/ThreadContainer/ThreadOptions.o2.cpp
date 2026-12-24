// Functions of bnet/Network/ThreadContainer/ThreadOptions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <atomic>
#include <vector>
#include <intrin.h>

// @f4 0x1425f1a20
namespace ns_bnet_Network_ThreadContainer_ThreadOptions_ctor_bnet_Network_ThreadContainer_ThreadOptions {
namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    void construct(pointer p, const T& v) { ::new ((void*)p) T(v); }
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U> bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U> bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}
}

// bnet::_impl::FixedVector<T, 4, 1, StdAllocator<T> > with 8-byte elements (layout from the PDB of other
// FixedVector instantiations: std::vector base, m_size at 0x18, inline m_buffer at 0x20); operator= is
// named by address.
class FixedVector8 : public std::vector<unsigned __int64, bnet::_impl::StdAllocator<unsigned __int64> >
{
public:
    FixedVector8(const FixedVector8& that) : m_size(0) { bnet_impl_FixedVector_operator_assign_3(that); }
    FixedVector8& bnet_impl_FixedVector_operator_assign_3(const FixedVector8& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 8];          // 0x20
};

// the same with 4-byte elements
class FixedVector4 : public std::vector<unsigned int, bnet::_impl::StdAllocator<unsigned int> >
{
public:
    FixedVector4(const FixedVector4& that) : m_size(0) { bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(that); }
    FixedVector4& bnet_impl_FixedVector_int_4_1_bnet_impl_StdAllocator_int_operator_assign(const FixedVector4& that);   // operator=

    unsigned __int64 m_size;                // 0x18
    unsigned char m_buffer[4 * 4];          // 0x20
};

struct Pair
{
    Pair(const Pair& src);

    FixedVector8 first;           // 0x00
    FixedVector4 second;          // 0x40
};

Pair::Pair(const Pair& src)
    : first(src.first), second(src.second)
{
}
}   // namespace ns_bnet_Network_ThreadContainer_ThreadOptions_ctor_bnet_Network_ThreadContainer_ThreadOptions
