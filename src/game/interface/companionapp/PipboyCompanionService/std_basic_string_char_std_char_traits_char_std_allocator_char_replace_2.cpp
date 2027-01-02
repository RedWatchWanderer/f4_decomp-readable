#include <string>
#include "MemoryManager.h"

template <class T> class EngineAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef EngineAllocator<U> other; };
    EngineAllocator() {}
    template <class U> EngineAllocator(const EngineAllocator<U> &) {}

    T *allocate(size_t count) {
        T *block = (MemoryManager::Instance().Allocate(count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        MemoryManager::Instance().Deallocate(block, false);
    }
};


// src: REASONED from the short-string storage and the engine heap used for growth.
typedef std::basic_string<char, std::char_traits<char>, EngineAllocator<char> > EngineString;
void std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(EngineString *, size_t, size_t);

namespace std {
template <> inline void EngineString::_Copy(size_t capacity, size_t oldLength) {
    std_basic_string_char_std_char_traits_char_std_allocator_char_Copy(this, capacity, oldLength);
}
}

template EngineString &EngineString::replace(size_t, size_t, const EngineString &, size_t, size_t);
