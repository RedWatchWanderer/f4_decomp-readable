// Functions of bnet/OneToManyObservable in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <vector>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include <stdexcept>

// @f4 0x1425f5aa0
namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver {
struct PointerListLock;

// PointerList and PointerListLock are reasoned names: a pointer array that keeps
// ten entries inline and moves to a heap vector when it grows past them.
struct PointerList
{
    uint64_t uiUnknown00; // meaning unknown
    std::vector<void*> overflow;
    size_t count;
    void* inlineEntries[10];
    PointerListLock* lock;

    void** begin()
    {
        if (!overflow.empty())
            return overflow.data();
        return inlineEntries;
    }

    void** end()
    {
        if (!overflow.empty())
            return overflow.data() + count;
        return inlineEntries + count;
    }

    void*& back()
    {
        if (!overflow.empty())
            return overflow.data()[count - 1];
        return inlineEntries[count - 1];
    }

    void pop_back()
    {
        const size_t oldCount = count;
        if (oldCount) {
            if (!overflow.empty())
                overflow.pop_back();
            count = oldCount - 1;
        }
    }
};

struct PointerListLock
{
    uint64_t uiUnknown00; // meaning unknown
    uint64_t uiUnknown08; // meaning unknown
    CRITICAL_SECTION section;
};

void bnet_impl_Mutex_lock(CRITICAL_SECTION* section);
void bnet_impl_Mutex_unlock(CRITICAL_SECTION* section);

struct ScopedLock
{
    PointerListLock* lock;

    explicit ScopedLock(PointerListLock* value) : lock(value)
    {
        if (lock)
            bnet_impl_Mutex_lock(&lock->section);
    }

    ~ScopedLock()
    {
        if (lock)
            bnet_impl_Mutex_unlock(&lock->section);
    }
};

// src: reasoned name (remove a pointer by replacing it with the last entry)
void RemovePointerUnordered(PointerList* list, void* value)
{
    ScopedLock guard(list->lock);
    void** it = list->begin();
    void** stop = list->end();
    for (; it != stop; ++it) {
        if (*it == value) {
            *it = list->back();
            list->pop_back();
            return;
        }
    }
}
}   // namespace ns_bnet_impl_OneToManyObservable_bnet_ConfigurationEntry_RemoveObserver
