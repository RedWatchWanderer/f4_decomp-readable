#include "BSTArray.h"

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};

template <class T, class Allocator>
void ArrayReverse(BSTArray<T, Allocator>& array, unsigned first, unsigned last);

// src: PC_PDB_2019 0x1407862f0
template <>
void ArrayReverse(BSTArray<void*, BSTArrayHeapAllocator>& arArray, unsigned auiStart, unsigned auiEnd)
{
    for (unsigned i = auiStart, j = auiEnd; i < j; ++i, --j) {
        void*& left = arArray[i];
        void*& right = arArray[j];
        void* value = left;
        left = right;
        right = value;
    }
}
