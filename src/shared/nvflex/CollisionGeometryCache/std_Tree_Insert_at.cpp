#include <map>
#include "MemoryManager.h"
#include "NewOverloads.h"

template <class T> class ProfileAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef ProfileAllocator<U> other; };
    ProfileAllocator() {}
    template <class U> ProfileAllocator(const ProfileAllocator<U> &) {}

    T *allocate(size_t count) {
        T *block = (MemoryManager::Instance().Allocate(count * sizeof(T), 0, false));
        if (!block)
            std::_Xbad_alloc();
        return block;
    }
    void deallocate(T *block, size_t) {
        operator delete(block);
    }
};

// src: profiling scope names map to accumulated double-precision times.
typedef const char *ProfileName;
typedef std::pair<const ProfileName, double> ProfileTime;
typedef std::map<ProfileName, double, std::less<ProfileName>, ProfileAllocator<ProfileTime> >::_Mybase ProfileTree;
template ProfileTree::iterator ProfileTree::_Insert_at<ProfileTime &, ProfileTree::_Nodeptr>(
    bool, ProfileTree::_Nodeptr, ProfileTime &, ProfileTree::_Nodeptr);
