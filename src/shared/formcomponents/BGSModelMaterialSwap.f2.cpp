// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140052fc0
namespace ns_BGSModelMaterialSwap_SwapMaterials {
class NiAVObject;
extern float real_7f7fffff;
extern void BGSModelMaterialSwap_Apply(void*, void*, float, float, uint64_t);

class BGSMaterialSwap;
struct BGSModelMaterialSwap {
    char pad[0x30];
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
    void SwapMaterials(NiAVObject* p);
};

void BGSModelMaterialSwap::SwapMaterials(NiAVObject* p)
{
    if (!p)
        return;
    float f = real_7f7fffff;
    if (!pSwapForm && f <= fColorRemappingIndex)
        return;
    BGSModelMaterialSwap_Apply(p, pSwapForm, fColorRemappingIndex, f, 0);
}
}   // namespace ns_BGSModelMaterialSwap_SwapMaterials

// @f4 0x1400531b0
namespace ns_BGSModelMaterialSwap_Apply {
class BGSMaterialSwap;
class NiAVObject;
struct Caps { float* d; void** b; void** e; void** a; float* c; };
extern float real_7f7fffff;
void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void*, const Caps&);
void BGSModelMaterialSwap_Apply(void* a, void* b, float c, float d, void* e) {
    if (a) {
        if (b || c != real_7f7fffff || d != real_7f7fffff) {
            Caps caps = { &d, &b, &e, &a, &c };
            BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(a, caps);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_Apply
