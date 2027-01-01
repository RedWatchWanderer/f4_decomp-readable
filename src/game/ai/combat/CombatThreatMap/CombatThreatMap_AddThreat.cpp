#include <float.h>
#include "f4_common.h"

#include "TESObjectREFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/EffectItem.h"
#include "types/TESObjectCELL.h"
#include "types/EffectSetting.h"
#include "shared/QueuedFile.h"
#include "types/NiNode.h"
#include "types/BSMagicShaderParticles.h"
#include "NiAVObject.h"
#include "TESForm.h"
#include "types/TBO_InstanceData.h"
#include "types/CombatObjectBase.h"

class BGSExplosion;


struct HandleEntry
{
    unsigned int uiBits;   // 0x0: age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;   // 0x8
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];   // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        const unsigned int uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            const unsigned int uiIndex = uiHandle & 0x1fffff;
            const unsigned int uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge || (aspObject->m_uiRefCount >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


// src: reasoned (BGSProjectile DATA, laid out as in the Fallout 3 / New Vegas projectile data)
class TESObjectLIGH;
struct BGSProjectileData
{
    unsigned int iFlags;   // 0x0
    float fGravity;   // 0x4
    float fSpeed;   // 0x8
    float fRange;   // 0xc
    TESObjectLIGH* pLight;   // 0x10
    TESObjectLIGH* pMuzzleFlashLight;   // 0x18
    float fExplosionProximity;   // 0x20
    float fExplosionTimer;   // 0x24
    BGSExplosion* pExplosionType;   // 0x28
};

class BGSProjectile
{
public:
    unsigned char cBaseComponents[0xc0];   // TESBoundObject .. BGSDestructibleObjectForm, not used here
    BGSProjectileData Data;   // 0xc0
    uint64_t Data_pActiveSoundLoop;
    uint64_t uiUnknownF8;
    uint64_t uiUnknown100;
    uint64_t Data_pCountdownSound;
    uint64_t Data_pDeactivateSound;
    uint64_t Data_pDefaultWeaponSource;
    float fConeSpread;   // 0x120  src: reasoned (degrees, turned into radians)
    float fCollisionRadius;   // 0x124  src: reasoned
    bool HasAltTrigger() const { return ((Data.iFlags >> 2) & 1) != 0; }
};

class BGSExplosion
{
public:
    unsigned char cBaseComponents[0x120];   // TESBoundObject .. data start, not used here
    float fDamage;   // 0x120  src: reasoned
};

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (MagicItemTraversalFunctor; vftable 0x142c4fc10)
class MagicItemTraversalFunctor
{
public:
    MagicItemTraversalFunctor() : kResult() {}
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffectItem) = 0;

    // src: reasoned name and type (the traversal's result slot: CombatMagicItemData's own fields start at 0x10 in the PDB, so
    // the base holds 8 bytes at 0x8; HealthDamageFunctor sums its damage there as a float).
    // Q14: a union value-initialised by the constructor gives the game's one 8-byte zero store through a register; a float
    // plus a 4-byte field, a 64-bit field or a value-initialised two-field struct give other stores.
    union Result
    {
        float fValue;
        void* pObject;
    } kResult;   // 0x8
};

// src: PC_PDB_2019 (HealthDamageFunctor; vftable 0x142d58768) fields reasoned
class HealthDamageFunctor : public MagicItemTraversalFunctor
{
public:
    HealthDamageFunctor() : pCaster(0), pTarget(0) {}
    virtual BSContainer::ForEachResult operator()(EffectItem* apEffectItem);

    TESObjectREFR* pCaster;   // 0x10  src: PDB 1.10.155 (name) (second argument of EffectSetting::CheckConditions)
    TESObjectREFR* pTarget;   // 0x18  src: PDB 1.10.155 (name) (first argument of EffectSetting::CheckConditions)
};

class MagicItem
{
public:
    void Traverse(MagicItemTraversalFunctor& arFunctor) const;
};

class TESAmmo;
class Projectile : public TESObjectREFR
{
public:
    virtual void UnknownVirtual198();   // slot 198 (+0x630)
    virtual void UnknownVirtual199();   // slot 199 (+0x638)
    virtual bool IsFlameProjectile() const;   // slot 200 (+0x640): src: reasoned (only FlameProjectile overrides it)
    virtual void UnknownVirtual201();   // slot 201 (+0x648)
    virtual void UnknownVirtual202();   // slot 202 (+0x650)
    virtual void UnknownVirtual203();   // slot 203 (+0x658)
    virtual void UnknownVirtual204();   // slot 204 (+0x660)
    virtual void UnknownVirtual205();   // slot 205 (+0x668)
    virtual void UnknownVirtual206();   // slot 206 (+0x670)
    virtual void UnknownVirtual207();   // slot 207 (+0x678)
    virtual void UnknownVirtual208();   // slot 208 (+0x680)
    virtual void UnknownVirtual209();   // slot 209 (+0x688)
    virtual void UnknownVirtual210();   // slot 210 (+0x690)
    virtual void UnknownVirtual211();   // slot 211 (+0x698)
    virtual void UnknownVirtual212();   // slot 212 (+0x6a0)
    virtual void UnknownVirtual213();   // slot 213 (+0x6a8)
    virtual void UnknownVirtual214();   // slot 214 (+0x6b0)
    virtual void UnknownVirtual215();   // slot 215 (+0x6b8)
    virtual void UnknownVirtual216();   // slot 216 (+0x6c0)
    virtual float GetGravity() const;   // slot 217 (+0x6c8): src: reasoned (ArrowProjectile overrides it)
    BGSProjectile* GetProjectileBase() const;
    float GetTotalDamage() const;
    float GetSpeed() const;

    unsigned char ImpactsA[0x20];   // 0x110 BSTArray<Projectile::ImpactData>
    unsigned char kFollowOffset[0x40];   // 0x130 NiTransform
    NiRefObject* spCollisionObject;   // 0x170
    NiPointer<TESObjectREFR> spDroppedRefr;   // 0x178
    float MovementDirection[3];   // 0x180
    float Velocity[3];   // 0x18c
    NiRefObject* spLight;   // 0x198
    NiRefObject* spActorCause;   // 0x1a0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;   // 0x1a8
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;   // 0x1ac
    uint64_t hSndHandle;   // 0x1b0
    uint64_t hSndCountdown;   // 0x1b8
    BGSExplosion* pExplosion;   // 0x1c0
    MagicItem* pSpell;   // 0x1c8
    int eCastingSource;   // 0x1d0
    EffectSetting* pAVEffect;   // 0x1d8
    QueuedFile* spProjectileDBFiles;   // 0x1e0
    void* hMuzzleFlashDBHandle;   // 0x1e8
    NiNode* spMuzzleFlashArt;   // 0x1f0
    BSMagicShaderParticles* pParticles;   // 0x1f8
    int eTargetLimb;   // 0x200
    NiAVObject* spTargetLimbObj;   // 0x208
    NiAVObject* pClonePoolKey;   // 0x210
    float fPower;   // 0x218
    float fSpeedMult;   // 0x21c
    float fRange;   // 0x220
    float fAge;   // 0x224
    float fDamage;   // 0x228
    float fAlpha;   // 0x22c
    float fExplosionTimer;   // 0x230
    float fBlinkTimer;   // 0x234
    TESForm* WeaponSource_pObject;   // 0x238
    TBO_InstanceData* WeaponSource_spInstanceData;   // 0x240
    TESAmmo* pAmmoSource;   // 0x248
    unsigned int EquipIndex;   // 0x250
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    uint64_t uiFlags;   // 0x260
    bool bArtRequested;   // 0x268
    bool bAnimationsLoaded;   // 0x269
};

class FlameProjectile : public Projectile
{
public:
    float fUnknown270;
    float fFlameLength;   // 0x274  src: reasoned
};

class PlayerCharacter
{
public:
    float GetAutoAimDistance() const;
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;   // the player as a reference
extern PlayerCharacter* pPlayer;   // the player character
extern const float DEG_1_CombatThreatMap;   // DEG_1
extern float fMineExteriorRadiusMult_uValue_str;
extern const float real_7f7fffff;
extern float fCombatThreatLOFSpeedThreshold_uValue_str;
extern float fCombatThreatMineEndTime_uValue_str;
extern float fCombatThreatGrenadeStartTime_uValue_str;
extern float fCombatThreatProjectileMaxDistance_uValue_str;
extern float fCombatThreatBufferRadius_uValue_str;
extern unsigned int CombatThreatProjectile_GetClassType_local_static_guard;
extern unsigned int CombatThreatProjectile_GetClassType_uiclassType;
extern unsigned int CombatThreatLOF_GetClassType_local_static_guard;
extern unsigned int CombatThreatLOF_GetClassType_uiclassType;


class CombatThreatProjectile : public CombatObjectBase
{
public:
    static unsigned int GetClassType()
    {
        if (!(CombatThreatProjectile_GetClassType_local_static_guard & 1))
        {
            CombatThreatProjectile_GetClassType_local_static_guard |= 1;
            CombatThreatProjectile_GetClassType_uiclassType = GenerateClassType("CombatThreatProjectile");
        }
        return CombatThreatProjectile_GetClassType_uiclassType;
    }
};

class CombatThreatLOF : public CombatObjectBase
{
public:
    static unsigned int GetClassType()
    {
        if (!(CombatThreatLOF_GetClassType_local_static_guard & 1))
        {
            CombatThreatLOF_GetClassType_local_static_guard |= 1;
            CombatThreatLOF_GetClassType_uiclassType = GenerateClassType("CombatThreatLOF");
        }
        return CombatThreatLOF_GetClassType_uiclassType;
    }
};

unsigned int CombatThreatExplosion_GetClassType();

// src: reasoned field names (layout from the stores before the call)
class CombatThreatData
{
public:
    unsigned int uiThreatType;   // 0x0
    TESObjectREFR* pThreat;   // 0x8
    float fDamage;   // 0x10
    float fRadius;   // 0x14
    float fStartTime;   // 0x18
    float fEndTime;   // 0x1c
    float fLength;   // 0x20
    float fHeight;   // 0x24
    float fAngle;   // 0x28
    float fGravity;   // 0x2c
    unsigned int uiFlags;   // 0x30
};

class CombatThreatMap
{
public:
    void AddThreat(Projectile* apProjectile);
protected:
    void AddThreat(const CombatThreatData& arThreatData);
    float CalculateExplosionThreatRadius(BGSExplosion* apExplosion) const;
};

// src: PC_PDB_2019 0x1410a7e90
void CombatThreatMap::AddThreat(Projectile* apProjectile)
{
    unsigned int uiClassType = CombatThreatProjectile::GetClassType();
    float fConeAngle = 0.0f;
    TESObjectREFR* pthreatRef = apProjectile;
    float fRange = 0.0f;
    float fspeed;
    if (apProjectile->uiFlags & 1)
        fspeed = FLT_MAX;
    else
        fspeed = apProjectile->GetSpeed();

    if (fspeed > fCombatThreatLOFSpeedThreshold_uValue_str)
    {
        NiPointer<TESObjectREFR> spshooter;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(apProjectile->hShooter), spshooter);
        // Q14: the shooter read through spshooter's conversion at each use and the actor test as one select (a local copy of the pointer
        // or an if/else lets VS2012 thread the null paths), and fRange read after the auto-aim limit, as the game orders them.
        Actor* pShooter = spshooter ? (spshooter->cFormType == ACHR_ID ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spshooter)) : 0) : 0;
        pthreatRef = pShooter ? static_cast<TESObjectREFR*>(spshooter) : 0;
        float fMaxRange = (pthreatRef && pthreatRef == TESObjectREFR_pPlayerRefr) ? pPlayer->GetAutoAimDistance() : real_7f7fffff;
        fRange = apProjectile->fRange;
        if (fRange >= fMaxRange)
            fRange = fMaxRange;
        uiClassType = CombatThreatLOF::GetClassType();
    }

    if (!pthreatRef)
        return;

    float fradius = apProjectile->GetProjectileBase()->fCollisionRadius;
    float fdamage = apProjectile->GetTotalDamage();
    float fendTime = real_7f7fffff;
    float fDangerTime = 0.0f;
    BGSProjectile* pBase = apProjectile->GetProjectileBase();
    BGSExplosion* pexplosion = pBase->Data.pExplosionType;
    bool bExplodes = (pBase->Data.iFlags >> 1) & 1;
    if (bExplodes && pexplosion)
    {
        fdamage += pexplosion->fDamage;
        if (pBase->HasAltTrigger() && pBase->Data.fExplosionProximity > 0.0f)
        {
            fendTime = fCombatThreatMineEndTime_uValue_str;
            fradius = pBase->Data.fExplosionProximity * ((apProjectile->pParentCell->sCellFlags & 1) ? 1.0f : fMineExteriorRadiusMult_uValue_str);
            uiClassType = CombatThreatExplosion_GetClassType();
        }
        else if (pBase->HasAltTrigger() && 0.0f < pBase->Data.fExplosionTimer)
        {
            fendTime = apProjectile->fExplosionTimer;
            fDangerTime = fCombatThreatGrenadeStartTime_uValue_str;
            float fLeft = fendTime - fDangerTime;
            if (!(fLeft > 0.0f))
                fLeft = 0.0f;
            if (!(fDangerTime < fLeft))
                fDangerTime = fLeft;
            fradius = CalculateExplosionThreatRadius(pexplosion);
            uiClassType = CombatThreatExplosion_GetClassType();
        }
    }

    if (fradius >= 0.0f)
    {
        if (apProjectile->pSpell)
        {
            HealthDamageFunctor functor;
            apProjectile->pSpell->Traverse(functor);
            fdamage += functor.kResult.fValue;
        }
        if (apProjectile->IsFlameProjectile())
        {
            pBase = apProjectile->GetProjectileBase();
            fConeAngle = static_cast<FlameProjectile*>(apProjectile)->fFlameLength;
            fRange = pBase->Data.fRange;
        }
        else if (apProjectile->cFormType == PCON_ID)
        {
            pBase = apProjectile->GetProjectileBase();
            fConeAngle = DEG_1_CombatThreatMap * pBase->fConeSpread;
        }
        if (fendTime == FLT_MAX)
            fendTime = fCombatThreatProjectileMaxDistance_uValue_str / fspeed;

        float fPadRadius = fCombatThreatBufferRadius_uValue_str;
        float fGravity = apProjectile->GetGravity();
        CombatThreatData threatData;
        threatData.uiThreatType = uiClassType;
        threatData.pThreat = pthreatRef;
        threatData.fDamage = fdamage;
        threatData.fRadius = fPadRadius + fradius;
        threatData.fStartTime = fDangerTime;
        threatData.fEndTime = fendTime;
        threatData.fLength = fRange;
        threatData.fHeight = 0.0f;
        threatData.fAngle = fConeAngle;
        threatData.fGravity = fGravity;
        threatData.uiFlags = 4;
        AddThreat(threatData);
    }
}
