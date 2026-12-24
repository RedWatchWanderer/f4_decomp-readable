// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpNarrowPhaseTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x1418fc820
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hkArray_setSize_hknpNarrowPhaseTask {
// hkArray_setSize_hknpNarrowPhaseTask: 209 bytes.
// Real name (PC_PDB_2019): hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::setSize
// Declaration: void hkArray<hknpNarrowPhaseTask::ThreadOutput,hkContainerHeapAllocator>::setSize(int size)
// Decorated: ?setSize@?$hkArray@UThreadOutput@hknpNarrowPhaseTask@@UhkContainerHeapAllocator@@@@QEAAXH@Z
// Original source file: Havok/Physics/Physics/Dynamics/Simulation/Multithreaded/hknpNarrowPhaseTask.cpp
// Tag it: // src: PC_PDB_2019 0x1418fc820   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x1418fc820` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


#define HK_FORCE_INLINE __forceinline

class hkMemoryAllocator;

// src: Havok (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

    template <class T>
    static void construct(T* t, int numElements)
    {
        for (int i = 0; i < numElements; ++i)
        {
            ::new (static_cast<void*>(t + i)) T();
        }
    }

    template <class T>
    static void destruct(T* t, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: PC_PDB_2019 (hknpNarrowPhaseTask)
class hknpNarrowPhaseTask
{
public:
    struct ThreadOutput
    {
        ThreadOutput();
        ~ThreadOutput();

        char m_data[0x710];
    };
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0c
};

// src: PC_PDB_2019 0x1418fc820
template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size);
};

template <class T, class Allocator>
void hkArray<T, Allocator>::setSize(int size)
{
    int cap = this->getCapacity();
    if (cap < size)
    {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(Allocator().get(), this, newCap, sizeof(T));
    }
    hkArrayUtil::destruct<T>(this->m_data + size, this->m_size - size);
    hkArrayUtil::construct<T>(this->m_data + this->m_size, size - this->m_size);
    this->m_size = size;
}

template void hkArray<hknpNarrowPhaseTask::ThreadOutput, hkContainerHeapAllocator>::setSize(int);
}   // namespace ns_hkArray_setSize_hknpNarrowPhaseTask
#pragma pop_macro("HK_FORCE_INLINE")
