// Functions of gamebryo/corelibs/nimain/NiParticleMeshesData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <cmath>

// @f4 0x141bd3f30  gamebryo/corelibs/nimain/NiParticleMeshesData.cpp:70
struct Point {float x,y,z;Point& operator=(const Point& p){x=p.x;y=p.y;z=p.z;return *this;}};
struct Matrix{float m_pEntry[12];};
struct Rotation{float m_fW,m_fX,m_fY,m_fZ;void NiQuaternion_ToRotation(Matrix&);};
struct Mesh{unsigned long long unk000; unsigned long long unk008; unsigned long long m_kName; unsigned long long m_spControllers; unsigned long long pExtra; unsigned long long m_pkParent;Matrix m_kLocal_m_Rotate;Point m_kLocal_m_Translate;float m_kLocal_m_fScale;};
struct Node{unsigned long long unk000; unsigned long long unk008; unsigned long long m_kName; unsigned long long m_spControllers; unsigned long long pExtra; unsigned long long m_pkParent; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long m_spCollisionObject; unsigned long long m_uFlags; unsigned long long uiUserData; unsigned long long unk118; unsigned long long unk120;Mesh** m_kChildren_m_pBase;};
struct NiParticleMeshesData{unsigned long long unk000; unsigned long long unk008;unsigned unk10;unsigned short m_usActive,unk16;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028;Rotation* m_pkRotations;Point* pPositions;unsigned long long pColors;float* m_pfRadii;float* m_pfSizes;unsigned long long m_pfRotationAngles; unsigned long long m_pkRotationAxes; unsigned long long m_pkSubTextureOffsets; unsigned long long m_pucTextureIndices; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;Node* m_spParticleMeshes;void NiParticleMeshesData_UpdateParticles();};
void NiParticleMeshesData::NiParticleMeshesData_UpdateParticles(){for(unsigned i=0;i<m_usActive;++i){Mesh* pkMesh=m_spParticleMeshes->m_kChildren_m_pBase[i];if(pkMesh){pkMesh->m_kLocal_m_Translate=pPositions[i];if(m_pkRotations)m_pkRotations[i].NiQuaternion_ToRotation(pkMesh->m_kLocal_m_Rotate);pkMesh->m_kLocal_m_fScale=fabsf(m_pfRadii[i]*m_pfSizes[i]);}}}

// @f4 0x142af0000  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiParticleMeshesData;

void init_ISQRT_ADDITIVE_CONSTANT_NiParticleMeshesData()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiParticleMeshesData = result;
}

// @f4 0x142af0020  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiParticleMeshesData;

void init_ISQRT_FACTOR_NiParticleMeshesData()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiParticleMeshesData = result;
}
