// Functions of Havok/animation/animation/ik/footplacement/hkaFootPlacementIkSolver in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <math.h>

// @f4 0x14171ec60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaFootPlacementIkSolver_ctor {
#define HK_DISABLE_MATH_CONSTRUCTORS
class hkaSkeleton;
class hkaFootPlacementIkSolver : public hkReferencedObject {
public:
    struct Setup {
        const hkaSkeleton* m_skeleton;
        short m_hipIndex, m_kneeIndex, m_ankleIndex;
        hkVector4f m_kneeAxisLS, m_footEndLS, m_worldUpDirectionWS, m_modelUpDirectionMS;
        float m_originalGroundHeightMS, m_footPlantedAnkleHeightMS, m_footRaisedAnkleHeightMS;
        float m_maxAnkleHeightMS, m_minAnkleHeightMS, m_cosineMaxKneeAngle, m_cosineMinKneeAngle;
        float m_raycastDistanceUp, m_raycastDistanceDown;
        bool m_useFootLocking;
    };
    Setup m_setup;
    float m_currentWeight, m_previousGroundHeightWS;
    hkVector4f m_previousGroundNormalWS;
    float m_previousVerticalDisplacement;
    hkBool m_isFootLocked;
    hkVector4f m_lockedFootPositionInWS;
    float m_footLockUnlockFactor;
    hkBool m_firstTime;
    hkVector4f m_footUnlockingOffset;
    hkaFootPlacementIkSolver(const Setup& setup);
    virtual ~hkaFootPlacementIkSolver();
};
// src: PC_PDB_2019 0x14171ec60
hkaFootPlacementIkSolver::hkaFootPlacementIkSolver(const Setup& setup)
    : m_setup(setup), m_currentWeight(0), m_previousGroundHeightWS(0),
      m_previousGroundNormalWS(setup.m_worldUpDirectionWS), m_previousVerticalDisplacement(0), m_isFootLocked(false),
      m_lockedFootPositionInWS(hkVector4f::getZero()), m_footLockUnlockFactor(0), m_firstTime(true),
      m_footUnlockingOffset(hkVector4f::getZero())
{}
}   // namespace ns_hkaFootPlacementIkSolver_ctor
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14171f9f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkaFootPlacementIkSolver_castFoot {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkaRaycastInterface;
class hkaSkeleton;
class hkaFootPlacementIkSolver : public hkReferencedObject
{
public:
    struct Input;
    struct Setup;
    struct Setup
    {
        const hkaSkeleton* m_skeleton;   // 0x0
        short m_hipIndex;   // 0x8
        short m_kneeIndex;   // 0xa
        short m_ankleIndex;   // 0xc
        hkVector4f m_kneeAxisLS;   // 0x10
        hkVector4f m_footEndLS;   // 0x20
        hkVector4f m_worldUpDirectionWS;   // 0x30
        hkVector4f m_modelUpDirectionMS;   // 0x40
        float m_originalGroundHeightMS;   // 0x50
        float m_footPlantedAnkleHeightMS;   // 0x54
        float m_footRaisedAnkleHeightMS;   // 0x58
        float m_maxAnkleHeightMS;   // 0x5c
        float m_minAnkleHeightMS;   // 0x60
        float m_cosineMaxKneeAngle;   // 0x64
        float m_cosineMinKneeAngle;   // 0x68
        float m_raycastDistanceUp;   // 0x6c
        float m_raycastDistanceDown;   // 0x70
        bool m_useFootLocking;   // 0x74
    };
    struct Input
    {
        hkQsTransformf m_originalAnkleTransformMS;   // 0x0
        hkQsTransformf m_worldFromModel;   // 0x30
        bool m_footPlacementOn;   // 0x60
        hkaRaycastInterface* m_raycastInterface;   // 0x68
        float m_onOffGain;   // 0x70
        float m_groundAscendingGain;   // 0x74
        float m_groundDescendingGain;   // 0x78
        float m_footPlantedGain;   // 0x7c
        float m_footRaisedGain;   // 0x80
        float m_footLockingGain;   // 0x84
        float m_maxKneeAngleDifference;   // 0x88
        unsigned int m_collisionFilterInfo;   // 0x8c
        bool m_useCollisionFilterInfo;   // 0x90
        hkBool m_keepSourceFootEndAboveGround;   // 0x91
    };
    virtual ~hkaFootPlacementIkSolver();   // slot 0 (+0x0)
private:
    bool castFoot(hkaFootPlacementIkSolver::Input const & input, hkVector4f const & footWS, hkVector4f const & footEndWS, hkVector4f & projectedFootWSOut, hkVector4f & groundNormalWSOut) const;   // the target
public:
    hkaFootPlacementIkSolver::Setup m_setup;   // 0x10
    float m_currentWeight;   // 0x90
    float m_previousGroundHeightWS;   // 0x94
    hkVector4f m_previousGroundNormalWS;   // 0xa0
    float m_previousVerticalDisplacement;   // 0xb0
    hkBool m_isFootLocked;   // 0xb4
    hkVector4f m_lockedFootPositionInWS;   // 0xc0
    float m_footLockUnlockFactor;   // 0xd0
    hkBool m_firstTime;   // 0xd4
    hkVector4f m_footUnlockingOffset;   // 0xe0
};
class hkaRaycastInterface
{
public:
    virtual ~hkaRaycastInterface();
    virtual hkBool castRay(hkVector4f const & fromWS, hkVector4f const & toWS, hkReal & hitFractionOut, hkVector4f & normalWSOut);
    virtual hkBool castRay(hkVector4f const & fromWS, hkVector4f const & toWS, hkUint32 collisionFilterInfo, hkReal & hitFractionOut, hkVector4f & normalWSOut);
};

// src: PC_PDB_2019 fcos45S and its initialization flag in the function pack.
extern hkSimdFloat32 fcos45S_hkaFootPlacementIkSolver;
extern unsigned int S1_hkaFootPlacementIkSolver;
extern const float real_42340000;   // pi/4
extern const float real_7f7fffee;   // FLT_MAX ray sentinel
extern const hkVector4f xmm_3a83126f3a83126f3a83126f3a83126f;
extern const float real_3c23d70a;
extern const float real_bc23d70a;

// Tests the heel and toe rays against the minimum ground slope and selects the projected foot position.
// src: f3_decomp f3staging/f3blk_00940000_o2.cpp:25199 hkaFootPlacementIkSolver::castFoot (Havok 5.5 twin; structure and names)
// src: PC_PDB_2019 0x14171f9f0 (locals, line map: hkaFootPlacementIkSolver.cpp 515-736)
bool hkaFootPlacementIkSolver::castFoot(const hkaFootPlacementIkSolver::Input& input, const hkVector4f& footWS, const hkVector4f& footEndWS, hkVector4f& projectedFootWSOut, hkVector4f& groundNormalWSOut) const
{
    const hkSimdFloat32 rayUpDistance = hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceUp);
    const hkSimdFloat32 rayDownDistance = hkSimdFloat32::fromFloat(m_setup.m_raycastDistanceDown);
    const hkSimdFloat32 rayLength = rayDownDistance + rayUpDistance;
    if (!(S1_hkaFootPlacementIkSolver & 1u)) {
        S1_hkaFootPlacementIkSolver |= 1u;
        fcos45S_hkaFootPlacementIkSolver = hkSimdFloat32::fromFloat(cosf(real_42340000));
    }
    const hkSimdFloat32& fcos45S = fcos45S_hkaFootPlacementIkSolver;

    hkVector4f secondRayNormalWS;
    hkVector4f footEndHitPointWS;

    float footRayFraction = real_7f7fffee;
    hkVector4f firstRayNormalWS;
    hkVector4f footToWS; footToWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, -rayDownDistance);
    hkVector4f footFromWS; footFromWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
    bool firstRayOk;
    if (input.m_useCollisionFilterInfo) firstRayOk = input.m_raycastInterface->castRay(footFromWS, footToWS, input.m_collisionFilterInfo, footRayFraction, firstRayNormalWS);
    else firstRayOk = input.m_raycastInterface->castRay(footFromWS, footToWS, footRayFraction, firstRayNormalWS);
    firstRayOk &= (firstRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(fcos45S) != 0);
    hkVector4f footRayWS; footRayWS.setSub(footToWS, footFromWS);
    hkVector4f footHitPointWS; footHitPointWS.setAddMul(footFromWS, footRayWS, hkSimdFloat32::fromFloat(footRayFraction));

    bool secondRayOk = false;
    hkVector4f footDiffWS; footDiffWS.setSub(footEndWS, footWS);
    footDiffWS.setAbs(footDiffWS);
    if (!footDiffWS.lessEqual(xmm_3a83126f3a83126f3a83126f3a83126f).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    {
        hkVector4f footEndToWS; footEndToWS.setAddMul(footEndWS, m_setup.m_worldUpDirectionWS, -rayDownDistance);
        hkVector4f footEndFromWS; footEndFromWS.setAddMul(footEndWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
        float footEndRayFraction;
        if (input.m_useCollisionFilterInfo) secondRayOk = input.m_raycastInterface->castRay(footEndFromWS, footEndToWS, input.m_collisionFilterInfo, footEndRayFraction, secondRayNormalWS);
        else secondRayOk = input.m_raycastInterface->castRay(footEndFromWS, footEndToWS, footEndRayFraction, secondRayNormalWS);
        secondRayOk &= (secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(fcos45S) != 0);
        hkVector4f footEndRayWS; footEndRayWS.setSub(footEndToWS, footEndFromWS);
        footEndHitPointWS.setAddMul(footEndFromWS, footEndRayWS, hkSimdFloat32::fromFloat(footEndRayFraction));
    }

    const float maxCosDifference = real_3c23d70a;
    const float minCosDifference = real_bc23d70a;
    bool groundFound = true;
    hkSimdFloat32 fraction;
    for (;;)
    {
        if (!firstRayOk && !secondRayOk)
        {
            groundFound = false;
            break;
        }
        else if (firstRayOk && !secondRayOk)
        {
            fraction = hkSimdFloat32::fromFloat(footRayFraction);
            groundNormalWSOut = firstRayNormalWS;
            break;
        }
        else if (!firstRayOk && secondRayOk)
        {
            const hkSimdFloat32 d = -footEndHitPointWS.dot<3>(secondRayNormalWS);
            hkVector4f footFromAgainWS; footFromAgainWS.setAddMul(footWS, m_setup.m_worldUpDirectionWS, rayUpDistance);
            const hkSimdFloat32 Vd = secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS) * -rayLength;
            const hkSimdFloat32 Vo = -(secondRayNormalWS.dot<3>(footFromAgainWS) + d);
            groundNormalWSOut = secondRayNormalWS;
            fraction = Vo / Vd;
            break;
        }
        else
        {
            if (!secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreaterZero())
            {
                secondRayOk = false;
                continue;
            }
            hkVector4f hitDiffWS; hitDiffWS.setSub(footEndHitPointWS, footHitPointWS);
            const hkSimdFloat32 firstDist = hitDiffWS.dot<3>(firstRayNormalWS);
            const hkSimdFloat32 secondDist = -hitDiffWS.dot<3>(secondRayNormalWS);
            if (firstDist.isGreaterEqualZero() && secondDist.isGreaterEqualZero())
            {
                hkVector4f footToFootEndWS; footToFootEndWS.setSub(footEndHitPointWS, footHitPointWS);
                hkVector4f sideWS; sideWS.setCross(footToFootEndWS, firstRayNormalWS);
                groundNormalWSOut.setCross(sideWS, footToFootEndWS);
                groundNormalWSOut.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                fraction = hkSimdFloat32::fromFloat(footRayFraction);
                break;
            }
            else if (firstDist.isGreaterEqualZero())
            {
                firstRayOk = false;
            }
            else if (secondDist.isGreaterEqualZero())
            {
                secondRayOk = false;
            }
            else
            {
                const float cosDifference = firstRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).getReal() - secondRayNormalWS.dot<3>(m_setup.m_worldUpDirectionWS).getReal();
                if (cosDifference >= maxCosDifference)
                {
                    secondRayOk = false;
                }
                else if (!(cosDifference > minCosDifference))
                {
                    firstRayOk = false;
                }
                else if (!footHitPointWS.dot<3>(m_setup.m_worldUpDirectionWS).isGreater(footEndHitPointWS.dot<3>(m_setup.m_worldUpDirectionWS)))
                {
                    secondRayOk = false;
                }
                else
                {
                    firstRayOk = false;
                }
            }
        }
    }

    if (groundFound)
    {
        const hkSimdFloat32 verticalDistance = fraction * rayLength - rayUpDistance;
        projectedFootWSOut.setAddMul(footWS, m_setup.m_worldUpDirectionWS, -verticalDistance);
    }
    return groundFound;
}

}   // namespace ns_hkaFootPlacementIkSolver_castFoot
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
