// Functions of shared/ai/ActionPoints in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140699380
namespace ns_ActionPoints_AdjustActionPoints {
class PlayerCharacter : public Actor
{
public:
    static bool IsGodMode();
};

template<class T>
class NiPointer
{
public:
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    NiPointer(const NiPointer& arOther)
    {
        // Q14: copy through a local; the member-initializer form does not match
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

private:
    T* m_pObject;
};

class VATSCommand;
class VATSCameraContext;
class Projectile;
class TESIdleForm;
class BSLight;
struct WeaponFiredEvent;
struct ProjectileBeginUpdateEvent;
struct TESHitEvent;
struct TESDeathEvent;

// src: PC_PDB_2019 VATS layout through spVATSAttacker
class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent>
{
public:
    enum VATS_MODE_ENUM : int {};

    BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> CommandsA;
    VATS_MODE_ENUM eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    NiPointer<BSLight> spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT : int {};
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> fActionPointsPowerAttackMult;
extern SettingT<GameSettingCollection> fActionPointsVATSMeleeMult;
extern SettingT<GameSettingCollection> fActionPointsRunAndGunMult;

class ActionPoints
{
public:
    enum Action : int {};
    static float AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack);
};

// src: PC_PDB_2019 0x140699380
float ActionPoints::AdjustActionPoints(Action aeAction, float afBaseActionPoints, bool abVATS, bool abSpecialAttack)
{
    float freloadAdjust;
    float fResult = afBaseActionPoints;
    if (PlayerCharacter::IsGodMode())
        fResult = 0.0f;
    else
    {
        switch (aeAction)
        {
        case static_cast<Action>(5):
            if (abVATS)
            {
                freloadAdjust = 1.0f;
                // Q14: named attacker temporaries; the ternary inline in the call does not match
                const NiPointer<Actor>& rspAttacker = BSTSingletonSDMBase_pinstanceS_VATS->spVATSAttacker;
                Actor* pAttacker = rspAttacker ? rspAttacker : NiPointer<Actor>(pPlayer);
                BGSEntryPoint::HandleEntryPoint(static_cast<BGSEntryPoint::ENTRY_POINT>(0x75), pAttacker, &freloadAdjust);
                fResult = freloadAdjust * fResult;
            }
            break;
        case static_cast<Action>(0):
        case static_cast<Action>(1):
        case static_cast<Action>(2):
            if (abSpecialAttack)
                fResult = fActionPointsPowerAttackMult.Float() * fResult;
            if (abVATS)
                fResult *= fActionPointsVATSMeleeMult.Float();
            break;
        }

        if (!abVATS)
            fResult *= fActionPointsRunAndGunMult.Float();
    }
    return fResult;
}
}   // namespace ns_ActionPoints_AdjustActionPoints

// @f4 0x142bb7ba0
namespace ns_atexit_fActionPointsAttackMagic {
// src: PC_PDB_2019 0x142a54d60: fActionPointsAttackMagic. One definition, two functions: its dynamic initializer 0x142a54d60 and its atexit
// destructor 0x142bb7ba0.
SettingT<GameSettingCollection> fActionPointsAttackMagic("fActionPointsAttackMagic", 1.0f);
}   // namespace ns_atexit_fActionPointsAttackMagic

// @f4 0x142bb7be0
namespace ns_atexit_fActionPointsAttackOneHandMelee {
// src: PC_PDB_2019 0x142a54dd0: fActionPointsAttackOneHandMelee. One definition, two functions: its dynamic initializer 0x142a54dd0 and its atexit
// destructor 0x142bb7be0.
SettingT<GameSettingCollection> fActionPointsAttackOneHandMelee("fActionPointsAttackOneHandMelee", 1.0f);
}   // namespace ns_atexit_fActionPointsAttackOneHandMelee

// @f4 0x142bb7c20
namespace ns_atexit_fActionPointsAttackRanged {
// src: PC_PDB_2019 0x142a54e40: fActionPointsAttackRanged. One definition, two functions: its dynamic initializer 0x142a54e40 and its atexit
// destructor 0x142bb7c20.
SettingT<GameSettingCollection> fActionPointsAttackRanged("fActionPointsAttackRanged", 20.0f);
}   // namespace ns_atexit_fActionPointsAttackRanged

// @f4 0x142bb7c60
namespace ns_atexit_fActionPointsAttackTwoHandMelee {
// src: PC_PDB_2019 0x142a54eb0: fActionPointsAttackTwoHandMelee. One definition, two functions: its dynamic initializer 0x142a54eb0 and its atexit
// destructor 0x142bb7c60.
SettingT<GameSettingCollection> fActionPointsAttackTwoHandMelee("fActionPointsAttackTwoHandMelee", 1.0f);
}   // namespace ns_atexit_fActionPointsAttackTwoHandMelee

// @f4 0x142bb7ca0
namespace ns_atexit_fActionPointsAttackUnarmed {
// src: PC_PDB_2019 0x142a54f20: fActionPointsAttackUnarmed. One definition, two functions: its dynamic initializer 0x142a54f20 and its atexit
// destructor 0x142bb7ca0.
SettingT<GameSettingCollection> fActionPointsAttackUnarmed("fActionPointsAttackUnarmed", 1.0f);
}   // namespace ns_atexit_fActionPointsAttackUnarmed

// @f4 0x142bb7ce0
namespace ns_atexit_fActionPointsHeal {
// src: PC_PDB_2019 0x142a54f90: fActionPointsHeal. One definition, two functions: its dynamic initializer 0x142a54f90 and its atexit
// destructor 0x142bb7ce0.
SettingT<GameSettingCollection> fActionPointsHeal("fActionPointsHeal", 1.0f);
}   // namespace ns_atexit_fActionPointsHeal

// @f4 0x142bb7d20
namespace ns_atexit_fActionPointsPowerAttackMult {
// src: PC_PDB_2019 0x142a55000: fActionPointsPowerAttackMult. One definition, two functions: its dynamic initializer 0x142a55000 and its atexit
// destructor 0x142bb7d20.
SettingT<GameSettingCollection> fActionPointsPowerAttackMult("fActionPointsPowerAttackMult", 1.5f);
}   // namespace ns_atexit_fActionPointsPowerAttackMult

// @f4 0x142bb7d60
namespace ns_atexit_fActionPointsReload {
// src: PC_PDB_2019 0x142a55070: fActionPointsReload. One definition, two functions: its dynamic initializer 0x142a55070 and its atexit
// destructor 0x142bb7d60.
SettingT<GameSettingCollection> fActionPointsReload("fActionPointsReload", 10.0f);
}   // namespace ns_atexit_fActionPointsReload

// @f4 0x142bb7da0
namespace ns_atexit_fActionPointsRestoreRate {
// src: PC_PDB_2019 0x142a550e0: fActionPointsRestoreRate. One definition, two functions: its dynamic initializer 0x142a550e0 and its atexit
// destructor 0x142bb7da0.
SettingT<GameSettingCollection> fActionPointsRestoreRate("fActionPointsRestoreRate", 1.0f);
}   // namespace ns_atexit_fActionPointsRestoreRate

// @f4 0x142bb7de0
namespace ns_atexit_fActionPointsRunAndGunMult {
// src: PC_PDB_2019 0x142a55150: fActionPointsRunAndGunMult. One definition, two functions: its dynamic initializer 0x142a55150 and its atexit
// destructor 0x142bb7de0.
SettingT<GameSettingCollection> fActionPointsRunAndGunMult("fActionPointsRunAndGunMult", 0.5f);
}   // namespace ns_atexit_fActionPointsRunAndGunMult

// @f4 0x142bb7e20
namespace ns_atexit_fActionPointsSwitchWeapon {
// src: PC_PDB_2019 0x142a551c0: fActionPointsSwitchWeapon. One definition, two functions: its dynamic initializer 0x142a551c0 and its atexit
// destructor 0x142bb7e20.
SettingT<GameSettingCollection> fActionPointsSwitchWeapon("fActionPointsSwitchWeapon", 1.0f);
}   // namespace ns_atexit_fActionPointsSwitchWeapon

// @f4 0x142bb7e60
namespace ns_atexit_fActionPointsToggleWeaponDrawn {
// src: PC_PDB_2019 0x142a55230: fActionPointsToggleWeaponDrawn. One definition, two functions: its dynamic initializer 0x142a55230 and its atexit
// destructor 0x142bb7e60.
SettingT<GameSettingCollection> fActionPointsToggleWeaponDrawn("fActionPointsToggleWeaponDrawn", 1.0f);
}   // namespace ns_atexit_fActionPointsToggleWeaponDrawn

// @f4 0x142bb7ea0
namespace ns_atexit_fActionPointsVATSMeleeMult {
// src: PC_PDB_2019 0x142a552a0: fActionPointsVATSMeleeMult. One definition, two functions: its dynamic initializer 0x142a552a0 and its atexit
// destructor 0x142bb7ea0.
SettingT<GameSettingCollection> fActionPointsVATSMeleeMult("fActionPointsVATSMeleeMult", 5.0f);
}   // namespace ns_atexit_fActionPointsVATSMeleeMult
