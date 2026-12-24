// Functions of shared/formcomponents/BGSModelMaterialSwap in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140052fc0
namespace ns_BGSModelMaterialSwap_SwapMaterials_NiAVObject {
extern float real_7f7fffff;
extern void BGSModelMaterialSwap_Apply(void*, void*, float, float, uint64_t);

struct S {
    char pad[0x30];
    void* f30;
    float f38;
};

void BGSModelMaterialSwap_SwapMaterials_NiAVObject(S* self, void* p)
{
    if (!p)
        return;
    float f = real_7f7fffff;
    if (!self->f30 && f <= self->f38)
        return;
    BGSModelMaterialSwap_Apply(p, self->f30, self->f38, f, 0);
}
}   // namespace ns_BGSModelMaterialSwap_SwapMaterials_NiAVObject

// @f4 0x1400531b0
namespace ns_BGSModelMaterialSwap_Apply {
struct Caps { float* d; void** b; int* e; void** a; float* c; };
extern float real_7f7fffff;
void BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(void*, const Caps&);
void BGSModelMaterialSwap_Apply(void* a, void* b, float c, float d, int e) {
    if (a) {
        if (b || c != real_7f7fffff || d != real_7f7fffff) {
            Caps caps = { &d, &b, &e, &a, &c };
            BSVisit_TraverseScenegraphGeometries_lambda_c3b424f4(a, caps);
        }
    }
}
}   // namespace ns_BGSModelMaterialSwap_Apply
