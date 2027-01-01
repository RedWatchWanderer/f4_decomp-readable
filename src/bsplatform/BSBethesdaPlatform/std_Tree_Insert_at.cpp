#include <map>
#include "MemoryManager.h"

template <class T> class RequestAllocator : public std::allocator<T> {
public:
    template <class U> struct rebind { typedef RequestAllocator<U> other; };
    RequestAllocator() {}
    template <class U> RequestAllocator(const RequestAllocator<U> &) {}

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

// src: the platform request registry inserts a request ID and a polymorphic request object.
namespace BSPlatform { class BSAsyncRequestBase; }
typedef unsigned __int64 RequestID;
typedef BSPlatform::BSAsyncRequestBase *Request;
typedef std::pair<const RequestID, Request> RequestEntry;
typedef std::map<RequestID, Request, std::less<RequestID>, RequestAllocator<RequestEntry> >::_Mybase RequestTree;
template RequestTree::iterator RequestTree::_Insert_at<RequestEntry &, RequestTree::_Nodeptr>(
    bool, RequestTree::_Nodeptr, RequestEntry &, RequestTree::_Nodeptr);
