#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>

class ScrapHeap;

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t alignment) throw();

namespace BSScript { class Variable; }

template <class T>
class BSScrapArray;

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef size_t size_type;

    template <class U>
    struct rebind
    {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };

    BSTThreadScrapSTLAllocator() throw() {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    pointer allocate(size_type count)
    {
        return (pointer)ScrapHeap_Allocate(MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(T), __alignof(T));
    }
    void deallocate(pointer p, size_type count);
    void destroy(pointer p) { p->~T(); }
    ~BSTThreadScrapSTLAllocator() throw() {}
};

namespace GameScript
{
    class SingleObjectRefrHandleArgument
    {
    public:
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other);
        bool operator()(BSScrapArray<BSScript::Variable>& args);

        void* pArg;
        void* rVM;
    };
}

// src: PC_PDB_2019 0x14130dc40
template void std::_Func_class<bool, BSScrapArray<BSScript::Variable>&, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>::_Do_alloc<
    std::_Func_impl<std::_Callable_obj<GameScript::SingleObjectRefrHandleArgument, 0>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>,
    GameScript::SingleObjectRefrHandleArgument&, BSTThreadScrapSTLAllocator<void> >(GameScript::SingleObjectRefrHandleArgument&, BSTThreadScrapSTLAllocator<void>);
