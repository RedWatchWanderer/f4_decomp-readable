// Functions of shared/misc/BSMagicShaderParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "fields/BSMagicShaderParticles.h"
#include "fields/NiNode.h"
#include "types/NiNode.h"
#include "types/BSMagicShaderParticles.h"
#include "NiObject.h"

// @f4 0x1401cc790  shared/misc/BSMagicShaderParticles.cpp:156
struct BSFadeNode
{
    char pad0[0x108];
    uint64_t m_uFlags; // +0x108
    char pad110[0x90];
    uint32_t fCurrentFade; // +0x1A0
    uint32_t fCurrentDecalFade; // +0x1A4
    char pad1A8[0xC];
    uint32_t fPreviousMaxA; // +0x1B4
};

extern uint8_t MSParticleRootName;
extern uint8_t BSXFlags_TagS;
void BSMagicShaderParticles_Update3D(uint8_t *, uint8_t *);
int64_t NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(uint8_t *, uint8_t *, uint8_t *);
uint8_t * NiObject_Clone(uint8_t *);
uint8_t NiObjectNET_SetName(uint64_t, uint64_t *);
inline bool bit_14(uint64_t f) { return (f >> 14) & 1; }

inline void set_bit37(uint64_t &f) { f |= 0x2000000000; }

inline uint8_t *name_of(uint8_t *owner) { return *(uint8_t **)(owner + 0x20); }

void BSMagicShaderParticles_Apply_NiNode(uint8_t *self,uint8_t *apNode,uint32_t auiBoneDepth)
{
    BSMagicShaderParticles* pThis = reinterpret_cast<BSMagicShaderParticles*>(self);
    uint8_t *spParticlesRoot_m_pObject2;
    int64_t *spParticlesRoot_m_pObject3;
    int64_t v3;
    uint8_t *v4;
    uint64_t home_8;

    if (((pThis->bHasData != (uint8_t)0x0) && (pThis->bAttached == (uint8_t)0x0)) && (apNode != nullptr)) {
        v3 = NiObjectNET_GetOrCreateExtraData_lambda_13df97d2(apNode,&BSXFlags_TagS,(uint8_t *)(&home_8));
        *(uint32_t *)(v3 + 0x18) |= 0x400;
        v4 = NiObject_Clone(name_of(*(uint8_t **)self));
        spParticlesRoot_m_pObject2 = *(uint8_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject;
        if (spParticlesRoot_m_pObject2 != v4) {
            if (v4 != nullptr) {
                _InterlockedIncrement((long *)&((NiObject*)v4)->m_uiRefCount);
            }
            *(uint8_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject = v4;
            if (spParticlesRoot_m_pObject2 != nullptr) {
                v4 = spParticlesRoot_m_pObject2 + 8;
                if (_InterlockedDecrement((long *)&*v4) == 0) {
                    (*(void (**)(uint8_t *))(*(int64_t *)spParticlesRoot_m_pObject2 + 8))(spParticlesRoot_m_pObject2);
                }
            }
        }
        NiObjectNET_SetName(*(uint64_t *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject,(uint64_t *)(&MSParticleRootName));
        spParticlesRoot_m_pObject3 = *(int64_t * *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject;
        if (bit_14(*(uint64_t *)(spParticlesRoot_m_pObject3 + 0x21))) {
            v3 = (int64_t)((NiNode *)spParticlesRoot_m_pObject3)->IsFadeNode();
            if (v3 != 0) {
                reinterpret_cast<BSFadeNode*>(v3)->fPreviousMaxA = 0x3f800000;
                reinterpret_cast<BSFadeNode*>(v3)->fCurrentDecalFade = 0x3f800000;
                reinterpret_cast<BSFadeNode*>(v3)->fCurrentFade = 0x3f800000;
                set_bit37(reinterpret_cast<BSFadeNode*>(v3)->m_uFlags);
            }
        }
        BSMagicShaderParticles_Update3D(self,apNode);
        ((NiNode *)apNode)->AttachChild((NiAVObject *)(*(uint64_t *)&((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject), true);
        ((NiNode*)((fields::BSMagicShaderParticles *)self)->spParticlesRoot_m_pObject)->m_kLocal.m_fScale = fabsf(1.0f / ((fields::NiNode *)apNode)->m_kLocal_m_fScale);
        pThis->bAttached = (uint8_t)0x1;
    }
}
