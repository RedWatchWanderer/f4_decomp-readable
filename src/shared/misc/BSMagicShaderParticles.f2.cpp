// Functions of shared/misc/BSMagicShaderParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>

// @f4 0x1401cc790
namespace ns_BSMagicShaderParticles_Apply_NiNode_u_int {
extern uint8_t MSParticleRootName_BSMagicShaderParticles;
extern uint8_t BSXFlags_TagS;
void BSMagicShaderParticles_Update3D(uint8_t *, uint8_t *);
int64_t NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(uint8_t *, uint8_t *, uint8_t *);
uint8_t * NiObject_Clone_void(uint8_t *);
uint8_t NiObjectNET_SetName_NiObjectNET(uint64_t, uint64_t *);
inline bool bit_14(uint64_t f) { return (f >> 14) & 1; }

inline void set_bit37(uint64_t &f) { f |= 0x2000000000; }

inline uint8_t *name_of(uint8_t *owner) { return *(uint8_t **)(owner + 0x20); }

void BSMagicShaderParticles_Apply_NiNode_u_int(uint8_t *self,uint8_t *a1,uint32_t a2)
{
    uint8_t *v1;
    int64_t *v2;
    int64_t v3;
    uint8_t *v4;
    uint64_t home_8;

    if (((self[0x10] != (uint8_t)0x0) && (self[0x11] == (uint8_t)0x0)) && (a1 != (uint8_t *)0x0)) {
        v3 = NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(a1,&BSXFlags_TagS,(uint8_t *)(&home_8));
        *(uint32_t *)(v3 + 0x18) = *(uint32_t *)(v3 + 0x18) | 0x400;
        v4 = NiObject_Clone_void(name_of(*(uint8_t **)self));
        v1 = *(uint8_t **)(self + 8);
        if (v1 != v4) {
            if (v4 != (uint8_t *)0x0) {
                _InterlockedIncrement((long *)&*(int *)(v4 + 8));
            }
            *(uint8_t **)(self + 8) = v4;
            if (v1 != (uint8_t *)0x0) {
                v4 = v1 + 8;
                if (_InterlockedDecrement((long *)&*(int *)v4) == 0) {
                    (*(void (**)(uint8_t *))(*(int64_t *)v1 + 8))(v1);
                }
            }
        }
        NiObjectNET_SetName_NiObjectNET(*(uint64_t *)(self + 8),(uint64_t *)(&MSParticleRootName_BSMagicShaderParticles));
        v2 = *(int64_t **)(self + 8);
        if (bit_14(*(uint64_t *)(v2 + 0x21))) {
            v3 = (*(int64_t (**)(int64_t *))(*v2 + 0x30))(v2);
            if (v3 != 0) {
                *(uint32_t *)(v3 + 0x1b4) = 0x3f800000;
                *(uint32_t *)(v3 + 0x1a4) = 0x3f800000;
                *(uint32_t *)(v3 + 0x1a0) = 0x3f800000;
                set_bit37(*(uint64_t *)(v3 + 0x108));
            }
        }
        BSMagicShaderParticles_Update3D(self,a1);
        (*(void (**)(uint8_t *, uint64_t, bool))(*(int64_t *)a1 + 0x1d0))(a1,*(uint64_t *)(self + 8),true);
        *(float *)(*(int64_t *)(self + 8) + 0x6c) = fabsf(1.0f / *(float *)(a1 + 0x6c));
        self[0x11] = (uint8_t)0x1;
    }
    return;
}
}   // namespace ns_BSMagicShaderParticles_Apply_NiNode_u_int
