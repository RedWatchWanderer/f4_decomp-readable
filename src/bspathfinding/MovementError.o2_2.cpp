// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x14256a760
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementErrorTracker_Reset {
#define NIPOINT3_SPECIAL_MEMBERS

struct MovementErrorFrame {
    // Q14: Construct both positions from their components rather than copying the point.
    explicit MovementErrorFrame(const NiPoint3& location)
        : PredictedLocation(location.x, location.y, location.z),
          ActualLocation(location.x, location.y, location.z),
          PredictedDisplacement(0.0f, 0.0f, 0.0f),
          ActualDisplacement(0.0f, 0.0f, 0.0f), fFrameDelta(0.0f) {}

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void Reserve(uint32_t count) {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }
};

class MovementErrorTracker {
public:
    void Reset(const NiPoint3& arCurrentLocation, float afTimeWindow);

    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;
    float fTimeWindow, fTotalTime, fTotalError, fTotalErrorXY;
    float fTotalPredictedDisplacement, fTotalActualDisplacement;
    uint16_t ErrorBufferSize, ErrorFrameCurrentIndex;
    bool Buffering;
};

// src: PC_PDB_2019 0x14256a760
void MovementErrorTracker::Reset(const NiPoint3& arCurrentLocation, float afTimeWindow)
{
    if (Frames.data)
        Frames.size = 0;
    fTimeWindow = afTimeWindow > 2.0f ? afTimeWindow : 2.0f;
    const uint16_t frameCount = static_cast<uint16_t>(fTimeWindow * 30.0f);
    Frames.Reserve(frameCount);
    ErrorBufferSize = frameCount;
    Buffering = false;
    ErrorFrameCurrentIndex = 0;

    Frames.Add(MovementErrorFrame(arCurrentLocation));
    fTotalTime = 0.0f;
    fTotalError = 0.0f;
    fTotalErrorXY = 0.0f;
    fTotalPredictedDisplacement = 0.0f;
    fTotalActualDisplacement = 0.0f;
}
}   // namespace ns_MovementErrorTracker_Reset
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
