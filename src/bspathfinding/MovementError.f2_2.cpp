// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x14256a860
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementErrorTracker_AddFrame {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// Layout from PC_PDB_2019 (52 bytes).
struct MovementErrorFrame {
    NiPoint3 predictedLocation;
    NiPoint3 actualLocation;
    NiPoint3 predictedDisplacement;
    NiPoint3 actualDisplacement;
    float frameDelta;
};

class MovementErrorTracker {
public:
    void AddFrame(NiPoint3 const& arPredictedLocation, NiPoint3 const& arActualLocation, float afFrameDelta);

    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;
    float fTimeWindow;
    float fTotalTime;
    float fTotalError;
    float fTotalErrorXY;
    float fTotalPredictedDisplacement;
    float fTotalActualDisplacement;
    unsigned short ErrorBufferSize;
    unsigned short ErrorFrameCurrentIndex;
    bool Buffering;

private:
    void AddNewFrameInternal(MovementErrorFrame& arFrame);  // 0x14256acb0
};

// src: PC_PDB_2019 0x14256a860
void MovementErrorTracker::AddFrame(NiPoint3 const& arPredictedLocation, NiPoint3 const& arActualLocation, float afFrameDelta)
{
    const MovementErrorFrame* frames = static_cast<const MovementErrorFrame*>(Frames.data);
    // Q14: The previous sample in the frame buffer is separate from the running totals.
    const NiPoint3* __restrict lastPos = &frames[ErrorFrameCurrentIndex].actualLocation;
    MovementErrorFrame newFrame = {
        arPredictedLocation,
        arActualLocation,
        arPredictedLocation - *lastPos,
        arActualLocation - *lastPos,
        afFrameDelta
    };

    fTotalTime += newFrame.frameDelta;
    fTotalError += (newFrame.predictedLocation - newFrame.actualLocation).Length();
    fTotalErrorXY += (newFrame.predictedLocation - newFrame.actualLocation).XYLength();
    // Q14: Sum the squared components in Y, X, Z order for MSVC 2012.
    fTotalPredictedDisplacement += sqrtf(
        newFrame.predictedDisplacement.y * newFrame.predictedDisplacement.y +
        newFrame.predictedDisplacement.x * newFrame.predictedDisplacement.x +
        newFrame.predictedDisplacement.z * newFrame.predictedDisplacement.z);
    fTotalActualDisplacement += sqrtf(
        newFrame.actualDisplacement.y * newFrame.actualDisplacement.y +
        newFrame.actualDisplacement.x * newFrame.actualDisplacement.x +
        newFrame.actualDisplacement.z * newFrame.actualDisplacement.z);

    AddNewFrameInternal(newFrame);
}
}   // namespace ns_MovementErrorTracker_AddFrame
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
