// Functions of bspathfinding/IPathFollowerState in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "fields/BSPathingSolution.h"

// @f4 0x142567960  bspathfinding/IPathFollowerState.cpp:105

struct PathFollowerStateUpdateData
{
    char pad0[0x28];
    char* spPath; // +0x28
    char pad30[0x18];
    float fCurrentParameter; // +0x48
};

float BSPathingSolution_ComputeDistanceBetweenParameters(void* path, float start, float end);

// Measures the path (+0x28) from the position at +0x48 to `end` (BSPathingSolution_ComputeDistanceBetweenParameters); the marker real_7f7fffff means its
// last point. Returns 0 when the position is already past the end.
float IPathFollowerStateUtils_GetDistanceToParameter(char* arDataC, float afNextNodeParameter)
{
    PathFollowerStateUpdateData* pPathFollowerStateUpdateData = reinterpret_cast<PathFollowerStateUpdateData*>(arDataC);
    char* path = pPathFollowerStateUpdateData->spPath;
    if (afNextNodeParameter == FLT_MAX) {
        afNextNodeParameter = static_cast<float>(reinterpret_cast<fields::BSPathingSolution*>(path)->CurrentPathingNodes_iSize - 1);
    }
    float start = pPathFollowerStateUpdateData->fCurrentParameter;
    if (start < afNextNodeParameter) {
        return BSPathingSolution_ComputeDistanceBetweenParameters(pPathFollowerStateUpdateData->spPath, start, afNextNodeParameter);
    }
    return 0.0f;
}
