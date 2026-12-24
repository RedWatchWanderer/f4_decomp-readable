// Functions of shared/audio/BGSMusicUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <stdlib.h>
#include <math.h>
#include <new>

// @f4 0x140832510
namespace ns_BGSMusicUtil_QualifyTracks {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x140832510 (parameter type)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(data) + index) T(item);
        }
    }
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 0x140832510 (parameter type)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin() const
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return first;
    }
    T* end() const
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return last;
    }
};

// A music track.  src: PC_PDB_2019 BSIMusicTrack
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual bool Unknown38();

    int32_t eTrackStatus;
};

namespace BGSMusicUtil {
    bool QualifyTracks(const BSTArray<BSIMusicTrack*>& arSourceTracksA, BSScrapArray<uint32_t>& arQualifiedIndexesA, bool abExcludeIndex, uint32_t auiExcludedIndex);
}

// src: PC_PDB_2019 0x140832510
bool BGSMusicUtil::QualifyTracks(const BSTArray<BSIMusicTrack*>& arSourceTracksA, BSScrapArray<uint32_t>& arQualifiedIndexesA, bool abExcludeIndex, uint32_t auiExcludedIndex)
{
    uint32_t uiIndex = 0;
    bool bResult = false;
    for (BSIMusicTrack* pTrack : arSourceTracksA) {
        if ((!abExcludeIndex || uiIndex != auiExcludedIndex) && pTrack->Unknown38()) {
            arQualifiedIndexesA.Add(uiIndex);
            bResult = true;
        }
        ++uiIndex;
    }
    return bResult;
}
}   // namespace ns_BGSMusicUtil_QualifyTracks
