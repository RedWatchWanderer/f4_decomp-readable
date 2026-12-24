// Functions of bnet/MediaImage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <new>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <string>
#include <algorithm>
#include <wchar.h>
#include <stdio.h>
#include <assert.h>
#include <ctype.h>
#include <windows.h>
#include <intrin.h>
#include <utility>

// @f4 0x14259bbf0
namespace ns_bnet_MediaImage_FindFile {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* apBlock);   // the library's deallocator
extern void* (*bnet_impl_Memory_s_allocator)(size_t auiSize);   // the library's allocator

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(bnet_impl_Memory_s_allocator(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { bnet_impl_detail_ToValue_ctor_helper(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl
}  // namespace bnet

// One 0x178-byte entry, ordered by its key.
struct Entry {
    unsigned char acData[0x160];
    int iKey;                       // 0x160
    unsigned char acRest[0x14];
};

// A FixedVector of entries: the heap vector, the count and the entries in place.
struct EntryVector {
    Entry* begin() { return !kHeap.empty() ? &*kHeap.begin() : acStatic; }
    Entry* end() { return !kHeap.empty() ? &*kHeap.begin() + uiCount : acStatic + uiCount; }
    Entry& operator[](unsigned __int64 auiIndex) { return !kHeap.empty() ? kHeap[auiIndex] : acStatic[auiIndex]; }
    unsigned __int64 size() const { return uiCount; }

    std::vector<Entry, bnet::_impl::StdAllocator<Entry> > kHeap;
    unsigned __int64 uiCount;
    Entry acStatic[1];
};

// The owner of the entry list.
struct EntryOwner {
    Entry* bnet_MediaImage_FindFile(int aiKey, int aiMode);

    unsigned char acHeader[0x68];
    EntryVector kEntries;   // 0x68
};

// src: reasoned name 0x14259bbf0: finds the entry for a key: mode 1 the first at or after it (else the last one),
// otherwise the last at or before it, and mode 0 only an exact match.
Entry* EntryOwner::bnet_MediaImage_FindFile(int aiKey, int aiMode) {
    Entry* pFound = 0;
    if (aiMode == 1) {
        for (Entry* pEntry = kEntries.begin(), *pEnd = kEntries.end(); pEntry != pEnd; ++pEntry) {
            pFound = pEntry;
            if (pEntry->iKey >= aiKey)
                break;
        }
    } else {
        for (unsigned __int64 i = kEntries.size(); i != 0;) {
            --i;
            Entry& kEntry = kEntries[i];
            if (kEntry.iKey <= aiKey) {
                pFound = &kEntry;
                break;
            }
        }
        if (aiMode == 0 && pFound && pFound->iKey != aiKey)
            pFound = 0;
    }
    return pFound;
}
}   // namespace ns_bnet_MediaImage_FindFile
