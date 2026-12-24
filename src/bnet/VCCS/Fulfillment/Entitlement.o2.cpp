// Functions of bnet/VCCS/Fulfillment/Entitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include <utility>
#include <memory>
#include <vector>

// @f4 0x142611de0
namespace ns_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement {
void bnet_impl_detail_FixedString_Append_29(void*, const char*, size_t);
void bnet_impl_detail_FixedString_Append_3(void*, const char*, size_t);
namespace bnet { namespace _impl {
template<class C> class StdAllocator;
namespace _detail {
template<class C, int N, int Grow, int Terminate, class Alloc> class FixedString {
    std::vector<C> storage;
    size_t length;
    C local[N];
    void Append(const C*, size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        storage.clear();
        const C* data = other.storage.capacity() ? other.storage.data() : other.local;
        if (N == 80) bnet_impl_detail_FixedString_Append_29(this,data,other.length);
        else if (N == 40) bnet_impl_detail_FixedString_Append_3(this,data,other.length);
        else Append(data,other.length);
    }
};
template<class C,int N,int Terminate,class Alloc> class FixedString<C,N,0,Terminate,Alloc> {
    Alloc* allocator;
    size_t length;
    C local[N];
    void Append(const C*,size_t);
public:
    FixedString(const FixedString& other) : length(0) {
        local[0] = 0;
        Append(other.local,other.length);
    }
};
}}}
using bnet::_impl::_detail::FixedString;
typedef bnet::_impl::StdAllocator<char> CharAllocator;
struct BnetStringRecord {
    uint64_t id;
    FixedString<char,50,1,1,CharAllocator> name;
    unsigned type;
    FixedString<char,80,1,1,CharAllocator> label;
    FixedString<char,256,0,1,CharAllocator> description;
    FixedString<char,40,1,1,CharAllocator> tag;
    bool enabled, active;
    BnetStringRecord(const BnetStringRecord& other);
};
// src: reasoned from memberwise copy construction of four fixed strings
BnetStringRecord::BnetStringRecord(const BnetStringRecord& other) : id(other.id), name(other.name), type(other.type), label(other.label), description(other.description), tag(other.tag), enabled(other.enabled), active(other.active) {}
}   // namespace ns_bnet_VCCS_Fulfillment_Entitlement_ctor_bnet_VCCS_Fulfillment_Entitlement
