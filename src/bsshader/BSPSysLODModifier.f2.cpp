// Functions of bsshader/BSPSysLODModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1428c7dd0  bsshader/BSPSysLODModifier.cpp:146
extern "C" bool NiPSysModifier_IsEqual(void* self, void* other);

struct Cls {
    uint8_t unk00[0x30];
    float fBeginLODDist;
    float fEndLODDist;
    float fEndEmitScale;
    float fEndSizeScale;
};

extern "C" bool BSPSysLODModifier_IsEqual(Cls* self, Cls* pkObject)
{
    if (!NiPSysModifier_IsEqual(self, pkObject)) {
        return false;
    }
    if (pkObject->fBeginLODDist != self->fBeginLODDist) {
        return false;
    }
    if (pkObject->fEndLODDist != self->fEndLODDist) {
        return false;
    }
    if (pkObject->fEndEmitScale != self->fEndEmitScale) {
        return false;
    }
    if (pkObject->fEndSizeScale != self->fEndSizeScale) {
        return false;
    }
    return true;
}
