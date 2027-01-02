// hkArray.h: Havok's array, hkArrayBase<T> and hkArray<T, Allocator> (members and bases as in the original type records; size 0x10).
// Only the small accessors have bodies. The other methods are declared: a function that needs one of their inline bodies keeps
// its own declaration. The destructor and what it calls (clear, _clearAndDeallocate, clearAndDeallocate) have bodies too when
// HKARRAY_SPECIAL_MEMBERS is defined before the first #include; they need the complete element type.
#pragma once
#include "f4_common.h"
#ifndef HK_MASKTOCMP_F   // hkPlanarPrelude.h already provides the class

class hkMemoryAllocator;
class hkResult;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;
struct hkContainerDebugAllocator;

template<class T> class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    void _setSize(hkMemoryAllocator& alloc, int n);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;              // 0x0
    int m_size;             // 0x8
    int m_capacityAndFlags; // 0xc
};

template<class T, class Allocator = hkContainerHeapAllocator> class hkArray : public hkArrayBase<T>
{
public:
#if defined(HKARRAY_SPECIAL_MEMBERS)
    ~hkArray();
#endif
    void clearAndDeallocate();
    void pushBack(const T& t);
    void setSize(int n);
    hkResult reserve(int n);
    T* expandBy(int n);
};

#if defined(HKARRAY_SPECIAL_MEMBERS)
#include "types/hkContainerHeapAllocator.h"
#include "types/hkContainerTempAllocator.h"

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*) { return s_alloc; }
inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*) { return s_alloc; }

// Destroys the elements from the last to the first; the memory stays.
template<class T> void hkArrayBase<T>::clear()
{
    T* elements = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        elements[i].~T();
    m_size = 0;
}

// Destroys the elements and gives the memory back, unless it belongs to someone else (DONT_DEALLOCATE_FLAG).
template<class T> void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, getCapacity() * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template<class T, class Allocator> void hkArray<T, Allocator>::clearAndDeallocate()
{
    hkArrayBase<T>::_clearAndDeallocate(Allocator().get(this));
}

template<class T, class Allocator> hkArray<T, Allocator>::~hkArray()
{
    clearAndDeallocate();
}
#endif

#endif   // HK_MASKTOCMP_F
