// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "Actor.h"

// @f4 0x140fbe300
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_HitData_InitializeHitData_HitData {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

class Projectile;
class SpellItem;
class TESAmmo;
class TESObjectARMO;

// src: PDB 1.10.155
enum STAGGER_MAGNITUDE : int
{
    STAGGER_NONE = 0x0,
    STAGGER_SMALL = 0x1,
    STAGGER_MEDIUM = 0x2,
    STAGGER_LARGE = 0x3,
    STAGGER_EXTRA_LARGE = 0x4,
};

// src: PDB 1.10.155
namespace BGSBodyPartDefs
{
enum LIMB_ENUM : int
{
    LIMB_NONE = -1,
    LIMB_TORSO = 0x0,
    LIMB_HEAD_1 = 0x1,
};
}

// src: PDB 1.10.155
struct __declspec(align(16)) DamageImpactData
{
    unsigned int unk_0000;
    unsigned int unk_0004;
    unsigned int unk_0008;
    unsigned int unk_000c;
    unsigned int unk_0010;
    unsigned int unk_0014;
    unsigned int unk_0018;
    unsigned int unk_001c;
    unsigned int unk_0020;
    unsigned int unk_0024;
    unsigned int unk_0028;
    unsigned int unk_002c;
    unsigned int unk_0030;
    unsigned int unk_0034;
    unsigned int unk_0038;
    unsigned int unk_003c;
};

// src: PDB 1.10.155
class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;   // 0x8 in TBO_InstanceData
};

// src: PDB 1.10.155
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)) == 0)
            delete pObject;
    }

    T* pPtr;   // 0x0
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject != nullptr)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld != nullptr)
                pOld->DecRefCount();
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& arOther) { return operator=(arOther.m_pObject); }

    T* m_pObject;   // 0x0
};

// src: PDB 1.10.155
class BGSObjectInstance
{
public:
    BGSObjectInstance() {}
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);   // 0x1402f7b50
    BGSObjectInstance(const BGSObjectInstance& arCopy);                       // 0x1402f7bf0
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);            // 0x1402f7c20

    TESForm* pObject;                                                                     // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

// src: PDB 1.10.155
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT() {}
    BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(apObject, apInstanceData) {}
};

// src: PDB 1.10.155
class BGSEquipIndex
{
public:
    unsigned int uiIndex;   // 0x0
};

// src: PDB 1.10.155
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    virtual ~VATSCommand();

    unsigned int unk_000c, unk_0010, unk_0014, unk_0018;
    unsigned int unk_001c, unk_0020, unk_0024, unk_0028;
    unsigned int unk_002c, unk_0030, unk_0034, unk_0038;
    unsigned int unk_003c, unk_0040, unk_0044, unk_0048;
    unsigned int unk_004c, unk_0050, unk_0054, unk_0058;
    unsigned int unk_005c, unk_0060, unk_0064, unk_0068;
    unsigned int unk_006c, unk_0070, unk_0074, unk_0078;
    unsigned int unk_007c, unk_0080, unk_0084, unk_0088;
    unsigned int unk_008c, unk_0090, unk_0094, unk_0098;
    unsigned int unk_009c, unk_00a0, unk_00a4, unk_00a8;
    unsigned int unk_00ac, unk_00b0, unk_00b4, unk_00b8;
    unsigned int unk_00bc, unk_00c0, unk_00c4, unk_00c8;
    unsigned int unk_00cc, unk_00d0, unk_00d4, unk_00d8;
    unsigned int unk_00dc, unk_00e0, unk_00e4, unk_00e8;
    unsigned int unk_00ec, unk_00f0, unk_00f4, unk_00f8;
    unsigned int unk_00fc, unk_0100, unk_0104, unk_0108;
    unsigned int unk_010c, unk_0110, unk_0114, unk_0118;
    unsigned int uiLoadedAmmoCount;   // 0x11c
    unsigned char ucFireShots;        // 0x120
};

// src: PDB 1.10.155
class BGSAttackData : public NiRefObject
{
public:
    struct AttackData
    {
        float fDamageMult;         // 0x18
        float fAttackChance;       // 0x1c
        SpellItem* pAttackSpell;   // 0x20
        unsigned int uiFlags;      // 0x28, kPowerAttack = bit 2
    };

    BSFixedString Event;   // 0x10
    AttackData Data;       // 0x18
};

// src: PDB 1.10.155
class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : TBO_InstanceData
    {
        unsigned int unk_0010, unk_0014, unk_0018, unk_001c;
        unsigned int unk_0020, unk_0024, unk_0028, unk_002c;
        unsigned int unk_0030, unk_0034, unk_0038, unk_003c;
        unsigned int unk_0040, unk_0044, unk_0048, unk_004c;
        unsigned int unk_0050, unk_0054, unk_0058, unk_005c;
        unsigned int unk_0060, unk_0064, unk_0068, unk_006c;
        unsigned int unk_0070, unk_0074, unk_0078, unk_007c;
        unsigned int unk_0080, unk_0084, unk_0088, unk_008c;
        unsigned int unk_0090, unk_0094, unk_0098, unk_009c;
        unsigned int unk_00a0, unk_00a4, unk_00a8, unk_00ac;
        unsigned int unk_00b0, unk_00b4, unk_00b8, unk_00bc;
        unsigned int unk_00c0, unk_00c4, unk_00c8, unk_00cc;
        unsigned int unk_00d0, unk_00d4, unk_00d8, unk_00dc;
        unsigned int unk_00e0, unk_00e4, unk_00e8, unk_00ec;
        unsigned int unk_00f0, unk_00f4, unk_00f8, unk_00fc;
        unsigned int unk_0100, unk_0104, unk_0108, unk_010c;
        unsigned int uiFlags;           // 0x110
        unsigned int unk_0114, unk_0118, unk_011c, unk_0120;
        unsigned int unk_0124, unk_0128, unk_012c, unk_0130;
        unsigned char unk_0134;
        unsigned char unk_0135;
        unsigned char unk_0136;
        char eType;                     // 0x137
    };

    // The slots between the TESForm virtuals and the instance-data accessor.
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apInstanceData);   // 0x2b0, src: reasoned
    virtual TBO_InstanceData* GetInstanceData() const;                                     // 0x2b8, src: reasoned

    unsigned __int64 unk_0020, unk_0028, unk_0030, unk_0038;
    unsigned __int64 unk_0040, unk_0048, unk_0050, unk_0058;
    unsigned __int64 unk_0060, unk_0068, unk_0070, unk_0078;
    unsigned __int64 unk_0080, unk_0088, unk_0090, unk_0098;
    unsigned __int64 unk_00a0, unk_00a8, unk_00b0, unk_00b8;
    unsigned __int64 unk_00c0, unk_00c8, unk_00d0, unk_00d8;
    unsigned __int64 unk_00e0, unk_00e8, unk_00f0, unk_00f8;
    unsigned __int64 unk_0100, unk_0108, unk_0110, unk_0118;
    unsigned __int64 unk_0120, unk_0128, unk_0130, unk_0138;
    unsigned __int64 unk_0140, unk_0148, unk_0150, unk_0158;
    unsigned __int64 unk_0160, unk_0168, unk_0170, unk_0178;
    unsigned __int64 unk_0180, unk_0188, unk_0190;
    InstanceData WeaponData;             // 0x198
    TESObjectWEAP* p1stPersonModel;      // 0x2a8
    TESObjectWEAP* pTemplate;            // 0x2b0
};

extern TESForm* pDefaultUnarmedWeapon_2;   // pDefaultUnarmedWeapon

const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* Actor_GetActorHandle(Actor* apActor, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >* apHandle);   // Actor::GetActorHandle
const BGSObjectInstanceT<TESObjectARMO>* Actor_GetCurrentShield(const Actor* apActor, BGSObjectInstanceT<TESObjectARMO>* apShield);   // Actor::GetCurrentShield
const NiPointer<BGSAttackData>* Actor_GetCurrentAttackData(const Actor* apActor);   // Actor::GetCurrentAttackData
bool Actor_IsBashing(const Actor* apActor);   // Actor::IsBashing
TESAmmo* Actor_GetCurrentAmmo(Actor* apActor, BGSEquipIndex aEquipIndex);   // Actor::GetCurrentAmmo
float Actor_GetCurrentWeaponHealthPct(const Actor* apActor, BGSEquipIndex aEquipIndex);   // Actor::GetCurrentWeaponHealthPct
bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor* apActor, ...);   // BGSEntryPoint::HandleEntryPoint
float CombatFormulas_CalcWeaponDamage_TESForm_TESObjectWEAP_InstanceData_TESAmmo_float_float(const TESForm* apAttacker, const TESObjectWEAP::InstanceData* apInstanceData, const TESAmmo* apAmmo, float afHealthPct, float afRangeMult);   // CombatFormulas::CalcWeaponDamage
float CombatFormulas_CalcBashDamage(ActorValueOwner* apOwner, const BGSObjectInstance& arWeapon);   // CombatFormulas::CalcBashDamage
float CombatFormulas_CalcWeaponRangeDamageMult(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDistance);   // CombatFormulas::CalcWeaponRangeDamageMult

// src: PDB 1.10.155
class HitData
{
public:
    enum FLAG
    {
        kPredictDamage = 13,
        kSkipDamageCalc = 14,
        kBashing = 15,
        kBashAttack = 16,
        kPowerAttack = 17,
        kMeleeAttack = 18,
    };

    bool GetFlag(FLAG aeFlag) const { return ((uiFlags >> aeFlag) & 1) != 0; }
    void SetFlag(FLAG aeFlag, bool abSet)
    {
        if (abSet)
            uiFlags |= 1u << aeFlag;
        else
            uiFlags &= ~(1u << aeFlag);
    }

    // src: PC_PDB_2019 0x140fbe300
    void InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abMeleeAttack);

    DamageImpactData ImpactData;                                                // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;          // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;             // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef; // 0x48
    NiPointer<BGSAttackData> spAttackData;                                     // 0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                                  // 0x58
    SpellItem* pCriticalEffect;                                                // 0x68
    SpellItem* pHitEffect;                                                     // 0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // 0x78
    const TESAmmo* pAmmo;                                                      // 0x80
    void* pDamageTypesA;                                                       // 0x88
    float fHealthDamage;                                                       // 0x90
    float fTotalDamage;                                                        // 0x94
    float fPhysicalDamage;                                                     // 0x98
    float fTargetedLimbDamage;                                                 // 0x9c
    float fPercentBlocked;                                                     // 0xa0
    float fResistedPhysicalDamage;                                             // 0xa4
    float fResistedTypedDamage;                                                // 0xa8
    STAGGER_MAGNITUDE eStagger;                                                // 0xac
    float fSneakAttackBonus;                                                   // 0xb0
    float fBonusHealthDamageMult;                                              // 0xb4
    float fPushBack;                                                           // 0xb8
    float fReflectedDamage;                                                    // 0xbc
    float fCriticalDamageMult;                                                 // 0xc0
    unsigned int uiFlags;                                                      // 0xc4
    BGSEquipIndex EquipIndex;                                                  // 0xc8
    unsigned int uiMaterial;                                                   // 0xcc
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;                                    // 0xd0
};

STAGGER_MAGNITUDE HitData_CalculateStagger(HitData* apThis, Actor* apAggressor, Actor* apTarget);   // HitData::CalculateStagger
void HitData_CollectDamage(HitData* apThis, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afRangeMult);   // HitData::CollectDamage
void HitData_ReduceDamage(HitData* apThis, bool abReducePhysical);   // HitData::ReduceDamage
void HitData_SetTargetedLimb(HitData* apThis, Projectile* apProjectile);   // HitData::SetTargetedLimb
void HitData_AdjustAttackDamage(HitData* apThis);   // HitData::AdjustAttackDamage
void HitData_DetermineOutcome(HitData* apThis);   // HitData::DetermineOutcome
float HitData_DetermineCriticalDamage(HitData* apThis);   // HitData::DetermineCriticalDamage
void HitData_MultLimbDamage(HitData* apThis);   // HitData::MultLimbDamage

// The infinity in every lane.
extern const __m128 DirectX_g_XMInfinity;

// The members of Actor this function calls that the shared header does not declare.
class ActorCombat : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> Actor_GetUnarmedWeapon() const;   // Actor::GetUnarmedWeapon
};

// A point in one 16-byte aligned block (the layout of the engine's aligned point).
__declspec(align(16)) struct AlignedPoint
{
    float x;
    float y;
    float z;
    float w;
};

// The length of a vector's x, y and z; zero when it is infinite.
inline float Length3(__m128 akVector)
{
    __m128 kLengthSquared = _mm_mul_ps(akVector, akVector);
    __m128 kTemp = _mm_shuffle_ps(kLengthSquared, kLengthSquared, _MM_SHUFFLE(1, 2, 1, 2));
    kLengthSquared = _mm_add_ss(kLengthSquared, kTemp);
    kTemp = _mm_shuffle_ps(kTemp, kTemp, _MM_SHUFFLE(1, 1, 1, 1));
    kLengthSquared = _mm_add_ss(kLengthSquared, kTemp);
    kLengthSquared = _mm_shuffle_ps(kLengthSquared, kLengthSquared, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 kLength = _mm_sqrt_ps(kLengthSquared);
    return _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(kLength, DirectX_g_XMInfinity), kLength));
}

// Fills the hit record for an attack of apAggressor on apTarget: handles, flags, weapon, damage, stagger and outcome.
// src: PC_PDB_2019 0x140fbe300
void HitData::InitializeHitData(Actor* apAggressor, Actor* apTarget, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abMeleeAttack)
{
    if (apAggressor != nullptr)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;
        hAggressor = *Actor_GetActorHandle(apAggressor, &hHandle);
    }

    if (apTarget != nullptr)
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hHandle;
        hTarget = *Actor_GetActorHandle(apTarget, &hHandle);
    }

    SetFlag(kMeleeAttack, abMeleeAttack);

    // A bash needs no weapon; any other attack uses the given weapon, else the aggressor's unarmed weapon, else the
    // default unarmed weapon.

    const bool bBashing = apAggressor != nullptr ? Actor_IsBashing(apAggressor) : false;
    if (bBashing)
    {
        SetFlag(kBashing, true);
        if (apTarget != nullptr && (apTarget->nMeleeAttackState - 1) <= 1)
            SetFlag(kBashAttack, true);
    }
    else
    {
        Weapon = arWeapon.pObject != nullptr
            ? arWeapon
            : (apAggressor != nullptr
                ? static_cast<const ActorCombat*>(apAggressor)->Actor_GetUnarmedWeapon()
                : BGSObjectInstanceT<TESObjectWEAP>(pDefaultUnarmedWeapon_2, nullptr));
        EquipIndex = aEquipIndex;
    }

    if (spAttackData.m_pObject == nullptr && apAggressor != nullptr && !GetFlag(kSkipDamageCalc))
        spAttackData = *Actor_GetCurrentAttackData(apAggressor);

    // The critical bonus is kept apart and added after the attack's own multiplier.
    float fCriticalHealthDamage = 0.0f;
    float fCriticalPhysicalDamage = 0.0f;

    BGSObjectInstance targetInstance(apTarget, nullptr);

    if (Weapon.pObject != nullptr)
    {
        float fWeaponHealthPct = 1.0f;
        float fRangeMult = 1.0f;

        if (!GetFlag(kSkipDamageCalc))
        {
            if (apAggressor != nullptr)
            {
                pAmmo = abMeleeAttack ? nullptr : Actor_GetCurrentAmmo(apAggressor, aEquipIndex);
                fWeaponHealthPct = Actor_GetCurrentWeaponHealthPct(apAggressor, aEquipIndex);
            }
            else
            {
                pAmmo = nullptr;
            }

            if (!abMeleeAttack && apAggressor != nullptr && apTarget != nullptr)
            {
                AlignedPoint kDelta;
                _mm_store_ps(&kDelta.x, _mm_sub_ps(_mm_load_ps(&apTarget->data.Location.x), _mm_load_ps(&apAggressor->data.Location.x)));
                fRangeMult = CombatFormulas_CalcWeaponRangeDamageMult(apAggressor, Weapon, Length3(_mm_load_ps(&kDelta.x)));
            }
        }

        const TESObjectWEAP::InstanceData* pInstanceData = static_cast<const TESObjectWEAP::InstanceData*>(Weapon.spInstanceData.pPtr);
        if (pInstanceData == nullptr)
        {
            pInstanceData = Weapon.pObject != nullptr
                ? static_cast<const TESObjectWEAP::InstanceData*>(static_cast<TESObjectWEAP*>(Weapon.pObject)->GetInstanceData())
                : nullptr;
        }

        fHealthDamage = CombatFormulas_CalcWeaponDamage_TESForm_TESObjectWEAP_InstanceData_TESAmmo_float_float(apAggressor, pInstanceData, pAmmo, fWeaponHealthPct, fRangeMult);

        bool bBashEntryPointApplied = false;
        if (abMeleeAttack && static_cast<TESObjectWEAP*>(Weapon.pObject)->WeaponData.eType == 9)
        {
            bBashEntryPointApplied = true;
            BGSEntryPoint_HandleEntryPoint(26, apAggressor, &targetInstance, &fHealthDamage);
        }

        const float fCriticalDamage = HitData_DetermineCriticalDamage(this);
        fPhysicalDamage = fHealthDamage;
        fCriticalHealthDamage += fCriticalDamage;
        fCriticalPhysicalDamage += fCriticalDamage;

        if (!bBashEntryPointApplied)
        {
            const float fBaseHealthDamage = fHealthDamage;
            const float fBasePhysicalDamage = fPhysicalDamage;
            HitData_CollectDamage(this, Weapon, fRangeMult);
            const float fCriticalMult = fCriticalDamageMult - 1.0f;
            fCriticalHealthDamage += (fHealthDamage - fBaseHealthDamage) * fCriticalMult;
            fCriticalPhysicalDamage += (fPhysicalDamage - fBasePhysicalDamage) * fCriticalMult;
        }

        if (!GetFlag(kSkipDamageCalc))
        {
            const VATSCommand* pCommand = spVATSCommand.pPtr;
            if (pCommand != nullptr && pCommand->uiLoadedAmmoCount != 0 && pAmmo != nullptr)
            {
                const TESObjectWEAP::InstanceData* pInstance = static_cast<const TESObjectWEAP::InstanceData*>(Weapon.spInstanceData.pPtr);
                const bool bChargingAttack = pInstance != nullptr
                    ? ((pInstance->uiFlags >> 3) & 1) != 0
                    : ((static_cast<TESObjectWEAP*>(Weapon.pObject)->WeaponData.uiFlags >> 3) & 1) != 0;
                if (bChargingAttack)
                {
                    unsigned int uiLoadedAmmoCount = pCommand->uiLoadedAmmoCount;
                    if (uiLoadedAmmoCount < 1)
                        uiLoadedAmmoCount = 1;
                    fHealthDamage = (float)uiLoadedAmmoCount * fHealthDamage;
                }
            }
        }
    }
    else if (bBashing)
    {
        // A bash with no weapon: the shield decides the damage when one is held.
        BGSObjectInstanceT<TESObjectARMO> shield;
        Actor_GetCurrentShield(apAggressor, &shield);

        const float fDamageMult = spAttackData.m_pObject != nullptr ? spAttackData.m_pObject->Data.fDamageMult : 1.0f;
        const BGSObjectInstance* pBashWeapon = shield.pObject != nullptr
            ? static_cast<const BGSObjectInstance*>(&shield)
            : static_cast<const BGSObjectInstance*>(&arWeapon);

        ActorValueOwner* pOwner = nullptr;
        if (apAggressor != nullptr)
            pOwner = apAggressor;

        fHealthDamage = CombatFormulas_CalcBashDamage(pOwner, *pBashWeapon) * fDamageMult;
        BGSEntryPoint_HandleEntryPoint(26, apAggressor, &targetInstance, &fHealthDamage);
        fPhysicalDamage = fHealthDamage;
    }

    eStagger = HitData_CalculateStagger(this, apAggressor, apTarget);

    const BGSAttackData* pAttackData = spAttackData.m_pObject;
    if (pAttackData != nullptr)
    {
        pHitEffect = pAttackData->Data.pAttackSpell;
        SetFlag(kPowerAttack, ((pAttackData->Data.uiFlags >> 2) & 1) != 0);
        if (GetFlag(kPowerAttack))
            BGSEntryPoint_HandleEntryPoint(28, apAggressor, &Weapon, &targetInstance, &fHealthDamage);
    }

    HitData_AdjustAttackDamage(this);

    if (Weapon.pObject != nullptr)
    {
        // Q14: the damage fields are reached through a reference to this object here; with plain member access the
        // first product takes its operands in the other order.
        HitData& rHit = *this;
        const BGSAttackData* pData = rHit.spAttackData.m_pObject;
        if (pData != nullptr)
        {
            rHit.fHealthDamage *= pData->Data.fDamageMult;
            rHit.fPhysicalDamage *= pData->Data.fDamageMult;
        }
    }

    fHealthDamage += fCriticalHealthDamage;
    fPhysicalDamage += fCriticalPhysicalDamage;

    HitData_SetTargetedLimb(this, nullptr);
    HitData_ReduceDamage(this, false);
    HitData_MultLimbDamage(this);

    if (GetFlag(kPredictDamage))
    {
        const VATSCommand* pCommand = spVATSCommand.pPtr;
        if (pCommand != nullptr && pCommand->ucFireShots > 1)
        {
            const float fShots = (float)pCommand->ucFireShots;
            fHealthDamage = fShots * fHealthDamage;
            fPhysicalDamage = fShots * fPhysicalDamage;
            fTotalDamage = fShots * fTotalDamage;
            fTargetedLimbDamage = fShots * fTargetedLimbDamage;
            fResistedPhysicalDamage = fShots * fResistedPhysicalDamage;
            fResistedTypedDamage = fShots * fResistedTypedDamage;
        }
    }

    HitData_DetermineOutcome(this);
}
}   // namespace ns_HitData_InitializeHitData_HitData
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
