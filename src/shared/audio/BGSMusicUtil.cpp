// Functions of shared/audio/BGSMusicUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "shared/BSIMusicTrack.h"
#include "types/ScrapHeap.h"

// @f4 0x140832600
namespace ns_BGSMusicUtil_PickRandomTrack {

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                   unsigned int count, unsigned int itemSize);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned int capacity)
    {
        BSTArrayBase_ctor(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        BSTArrayBase_InitialReserve(this, allocator, capacity, sizeof(T));
    }

    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

namespace BSRandom {
unsigned int UnsignedInt(unsigned int range);
}

namespace BGSMusicUtil {
bool QualifyTracks(const BSTArray<BSIMusicTrack*>& tracks, BSScrapArray<unsigned int>& qualifiedTracks,
                   bool excludeTrack, unsigned int excludedIndex);

// src: PC_PDB_2019 0x140832600
bool PickRandomTrack(unsigned int& selectedIndex, const BSTArray<BSIMusicTrack*>& tracks,
                     bool excludeTrack, unsigned int excludedIndex)
{
    const unsigned int capacity = tracks.size;
    bool found = false;
    BSScrapArray<unsigned int> qualifiedTracks(capacity);
    if (QualifyTracks(tracks, qualifiedTracks, excludeTrack, excludedIndex)) {
        selectedIndex = qualifiedTracks[BSRandom::UnsignedInt(qualifiedTracks.size)];
        found = true;
    }
    return found;
}
}
}   // namespace ns_BGSMusicUtil_PickRandomTrack
