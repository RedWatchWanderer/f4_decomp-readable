#pragma once
#include "f4_common.h"

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
#if defined(BSTARRAYMEMBERS_SPECIAL_MEMBERS)
    // the original's copy constructor; opt-in, because with it an iterator is passed by its address
    BSTArrayIterator(const BSTArrayIterator& arOther) : item(arOther.item) {}
#endif
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};
