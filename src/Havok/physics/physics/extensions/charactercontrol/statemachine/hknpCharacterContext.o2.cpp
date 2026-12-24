// Functions of Havok/physics/physics/extensions/charactercontrol/statemachine/hknpCharacterContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1416a5fe0
namespace ns_hknpCharacterContext_ctor {
class hknpCharacterState
{
public:
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0,
        HK_CHARACTER_JUMPING,
        HK_CHARACTER_IN_AIR,
        HK_CHARACTER_CLIMBING,
        HK_CHARACTER_FLYING
    };
};

class hknpCharacterStateManager : public hkReferencedObject
{
};

class hknpCharacterContext : public hkReferencedObject
{
public:
    enum CharacterType
    {
        HK_CHARACTER_PROXY = 0,
        HK_CHARACTER_RIGIDBODY = 1
    };

    hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState);

    CharacterType m_characterType;
    const hknpCharacterStateManager* m_stateManager;
    hknpCharacterState::hknpCharacterStateType m_currentState;
    hknpCharacterState::hknpCharacterStateType m_previousState;
    hkBool m_filterEnable;
    hkReal m_maxLinearAcceleration;
    hkReal m_maxLinearSpeed;
    hkReal m_gain;
    hkVector4 m_previousSurfaceVelocity;
    int m_numUpdatesInCurrentState;
};

// src: PC_PDB_2019 0x1416a5fe0
hknpCharacterContext::hknpCharacterContext(hknpCharacterStateManager const* Manager, hknpCharacterState::hknpCharacterStateType initialState)
    : m_characterType(HK_CHARACTER_PROXY)
    , m_stateManager(Manager)
    , m_currentState(initialState)
    , m_previousState(initialState)
    , m_filterEnable(true)
    , m_maxLinearAcceleration(625.0f)
    , m_maxLinearSpeed(20.0f)
    , m_gain(1.0f)
{
    m_previousSurfaceVelocity.setZero();
    m_numUpdatesInCurrentState = 0;
    m_stateManager->addReference();
}
}   // namespace ns_hknpCharacterContext_ctor
