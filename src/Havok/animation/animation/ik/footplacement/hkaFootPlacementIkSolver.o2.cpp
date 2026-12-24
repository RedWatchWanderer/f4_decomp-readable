// Functions of Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14171eb60
namespace ns_hkaRaycastInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f {
unsigned char* hkaRaycastInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f(const void* context, unsigned char* value)
{
    *value = 0;
    return value;
}
}   // namespace ns_hkaRaycastInterface_castRay_hkVector4f_hkVector4f_float_hkVector4f

// @f4 0x14171eb70
namespace ns_hkaRaycastInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f {
// hkaRaycastInterface::castRay -- ray cast stub that refuses the cast.
// hkaRaycastInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f: hkaRaycastInterface, virtual function slot 1.
char* hkaRaycastInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f(void* self, char* result) {
    *result = 0;
    return result;
}
}   // namespace ns_hkaRaycastInterface_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f

// @f4 0x14171eb80
namespace ns_hkaFootPlacementIkSolver_Setup_ctor {
// src: PC_PDB_2019 0x14171eb80
// Havok/Animation/Animation/Ik/FootPlacement/hkaFootPlacementIkSolver.cpp

class hkaSkeleton;

struct hkVector4f
{
    float x;
    float y;
    float z;
    float w;
};

extern __declspec(align(16)) const hkVector4f g_vectorfConstants_2_m128_f32_0;

class hkaFootPlacementIkSolver
{
public:
    struct Setup
    {
        Setup();

        const hkaSkeleton* m_skeleton;      // +0x00
        short m_hipIndex;                   // +0x08
        short m_kneeIndex;                  // +0x0A
        short m_ankleIndex;                 // +0x0C
        hkVector4f m_kneeAxisLS;            // +0x10
        hkVector4f m_footEndLS;             // +0x20
        hkVector4f m_worldUpDirectionWS;    // +0x30
        hkVector4f m_modelUpDirectionMS;    // +0x40
        float m_originalGroundHeightMS;     // +0x50
        float m_footPlantedAnkleHeightMS;   // +0x54
        float m_footRaisedAnkleHeightMS;    // +0x58
        float m_maxAnkleHeightMS;           // +0x5C
        float m_minAnkleHeightMS;           // +0x60
        float m_cosineMaxKneeAngle;         // +0x64
        float m_cosineMinKneeAngle;         // +0x68
        float m_raycastDistanceUp;          // +0x6C
        float m_raycastDistanceDown;        // +0x70
        bool m_useFootLocking;              // +0x74
    };
};

hkaFootPlacementIkSolver::Setup::Setup()
{
    m_skeleton = nullptr;
    m_hipIndex = -1;
    m_kneeIndex = -1;
    m_ankleIndex = -1;
    m_kneeAxisLS = g_vectorfConstants_2_m128_f32_0;
    m_footEndLS = g_vectorfConstants_2_m128_f32_0;
    m_worldUpDirectionWS = g_vectorfConstants_2_m128_f32_0;
    m_modelUpDirectionMS = g_vectorfConstants_2_m128_f32_0;
    m_originalGroundHeightMS = 0.0f;
    m_footPlantedAnkleHeightMS = 0.0f;
    m_footRaisedAnkleHeightMS = 0.0f;
    m_maxAnkleHeightMS = 0.7f;
    m_minAnkleHeightMS = -0.1f;
    m_cosineMaxKneeAngle = -1.0f;
    m_cosineMinKneeAngle = 1.0f;
    m_raycastDistanceUp = 0.5f;
    m_raycastDistanceDown = 0.8f;
    m_useFootLocking = false;
}
}   // namespace ns_hkaFootPlacementIkSolver_Setup_ctor

// @f4 0x14171ec00
namespace ns_hkaFootPlacementIkSolver_Input_ctor {
// src: PC_PDB_2019 0x14171ec00 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkaRaycastInterface;

struct hkBool
{
    hkBool() : unk00((uint8_t)0x1) {}

    uint8_t unk00;   // 00
    uint8_t pad01[0xe];
};

namespace hkaFootPlacementIkSolver {
class Input
{
public:
    Input();

    uint8_t m_originalAnkleTransformMS[0x30];   // 00 hkQsTransformf
    uint8_t m_worldFromModel[0x30];   // 30 hkQsTransformf
    bool m_footPlacementOn;   // 60
    hkaRaycastInterface* m_raycastInterface;   // 68
    float m_onOffGain;   // 70
    float m_groundAscendingGain;   // 74
    float m_groundDescendingGain;   // 78
    float m_footPlantedGain;   // 7C
    float m_footRaisedGain;   // 80
    float m_footLockingGain;   // 84
    float m_maxKneeAngleDifference;   // 88
    unsigned int m_collisionFilterInfo;   // 8C
    bool m_useCollisionFilterInfo;   // 90
    hkBool m_keepSourceFootEndAboveGround;   // 91 hkBool
};
}


hkaFootPlacementIkSolver::Input::Input()
    : m_footPlacementOn(true), m_raycastInterface(0), m_onOffGain(0.2f), m_groundAscendingGain(1.0f), m_groundDescendingGain(1.0f), m_footPlantedGain(1.0f), m_footRaisedGain(1.0f), m_footLockingGain(1.0f), m_maxKneeAngleDifference(0.0f), m_collisionFilterInfo(0), m_useCollisionFilterInfo(false), m_keepSourceFootEndAboveGround()
{
}
}   // namespace ns_hkaFootPlacementIkSolver_Input_ctor
