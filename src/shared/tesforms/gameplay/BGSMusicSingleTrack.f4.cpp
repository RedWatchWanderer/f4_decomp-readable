// Functions of shared/tesforms/gameplay/BGSMusicSingleTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/TESCondition.h"

// @f4 0x1404b8e30
namespace ns_BGSMusicSingleTrack_ctor {
// Constructor of a music track that plays a single sound, with its list of cue points.

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayBase_InitialReserve(BSTArrayBase& base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t count, uint32_t itemSize);

struct TrackIndex {
    uint32_t index;
    uint16_t flags;
};

struct CueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Pair {
    void* a;
    void* b;
    Pair() : a(0), b(0) {}
};

class BGSMusicTrack {
public:
    BGSMusicTrack();
    virtual ~BGSMusicTrack();
    void* unk08;
    TESCondition* pConditions;
};

class BGSMusicSingleTrack : public BGSMusicTrack {
public:
    BGSMusicSingleTrack();
    virtual ~BGSMusicSingleTrack();

    Pair unk18;
    void* unk28;
    CueArray cues;
    void* unk48;
    uint32_t uiLastKnownPlaybackPosition;
    void* pLoopData;
    TrackIndex first;
    TrackIndex second;
};

static inline void Reset(TrackIndex* t)
{
    t->flags = 0;
    t->index = 0xffffffff;
}

// src: RTTI (class name and vtable)
BGSMusicSingleTrack::BGSMusicSingleTrack()
{
    unk28 = 0;
    CueArray* c = &cues;
    BSTArrayHeapAllocator_ctor(c->allocator);
    BSTArrayBase_ctor(c->base);
    c->base.size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&c->allocator);
    BSTArrayBase_InitialReserve(c->base, &functor, 0, 4);
    unk48 = 0;
    uiLastKnownPlaybackPosition = 0;
    pLoopData = 0;
    Reset(&first);
    Reset(&second);
}
}   // namespace ns_BGSMusicSingleTrack_ctor
