// hkArray.h: Havok's array, hkArrayBase<T> and hkArray<T, Allocator> (members and bases as in the original type records; size 0x10).
// Only the small accessors have bodies. The other methods are declared: a function that needs one of their inline bodies keeps
// its own declaration. The destructor is opt-in (write #define HKARRAY_SPECIAL_MEMBERS before the first #include).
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
#endif
