// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include <float.h>
#include "f4_common.h"
#include "NiAVObject.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x140052fc0  shared/formcomponents/BGSModelMaterialSwap.cpp:498
extern void BGSModelMaterialSwap_Apply(void*, void*, float, float, uint64_t);

struct BGSModelMaterialSwap {
    char pad[0x30];
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
    void SwapMaterials(NiAVObject* ap3D);
};

void BGSModelMaterialSwap::SwapMaterials(NiAVObject* ap3D)
{
    if (!ap3D)
        return;
    float f = FLT_MAX;
    if (!pSwapForm && f <= fColorRemappingIndex)
        return;
    BGSModelMaterialSwap_Apply(ap3D, pSwapForm, fColorRemappingIndex, f, 0);
}

// @f4 0x1400531b0  shared/formcomponents/BGSModelMaterialSwap.cpp:344
namespace ns_BGSModelMaterialSwap_Apply {
class BGSMaterialSwap;
class NiAVObject;
struct Caps { float* afColorRemappingIndexOverride; void** apSwap; void** apRequestOnlyTask; void** ap3D; float* afBaseColorRemappingIndex; };
void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void*, const Caps&);
void BGSModelMaterialSwap_Apply(void* ap3D, void* apSwap, float afBaseColorRemappingIndex, float afColorRemappingIndexOverride, void* apRequestOnlyTask) {
    if (ap3D) {
        if (apSwap || afBaseColorRemappingIndex != FLT_MAX || afColorRemappingIndexOverride != FLT_MAX) {
            Caps caps = { &afColorRemappingIndexOverride, &apSwap, &apRequestOnlyTask, &ap3D, &afBaseColorRemappingIndex };
            BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(ap3D, caps);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_Apply
