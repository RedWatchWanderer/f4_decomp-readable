#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPointer.h"
#include "shared/HandleManager.h"
#include "TESForm.h"

class NiNode;
class TESRace {
public:
    uint64_t unk00;
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t strFullName_StringData_pData;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t pSpellData;
    uint64_t unk58;
    uint64_t pFormSkin;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pKeywordsA;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t spAttackDataMap_m_pObject;
    uint64_t unka8;
    uint64_t pProperties;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t Data_fHeight;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint16_t unk1a0;
    unsigned char cFlags;
};

class NiAVObject;
class Explosion;
class BGSProjectile;
class ProjectileLaunchData;

class __declspec(align(16)) NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& o)
    {
        f[0][0] = o.f[0][0]; f[0][1] = o.f[0][1]; f[0][2] = o.f[0][2]; f[0][3] = o.f[0][3];
        f[1][0] = o.f[1][0]; f[1][1] = o.f[1][1]; f[1][2] = o.f[1][2]; f[1][3] = o.f[1][3];
        f[2][0] = o.f[2][0]; f[2][1] = o.f[2][1]; f[2][2] = o.f[2][2]; f[2][3] = o.f[2][3];
        return *this;
    }
    // Q14: row 1 of the right matrix is read as a vector member, row 0 through a load at each use and row 2 once;
    // this mix gives the original's load order and register seats
    NiMatrix3 operator*(const NiMatrix3& b) const
    {
        NiMatrix3 res;
        __m128 a0 = _mm_load_ps(f[0]), a1 = _mm_load_ps(f[1]);
        __m128 b2 = _mm_load_ps(b.f[2]);
        _mm_store_ps(res.f[0], _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x55), b.r[1]),
                                                     _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0x00), _mm_load_ps(b.f[0]))),
                                          _mm_mul_ps(_mm_shuffle_ps(a0, a0, 0xaa), b2)));
        _mm_store_ps(res.f[1], _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x55), b.r[1]),
                                                     _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0x00), _mm_load_ps(b.f[0]))),
                                          _mm_mul_ps(_mm_shuffle_ps(a1, a1, 0xaa), b2)));
        __m128 a2 = _mm_load_ps(f[2]);
        _mm_store_ps(res.f[2], _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a2, a2, 0x55), b.r[1]),
                                                     _mm_mul_ps(_mm_shuffle_ps(a2, a2, 0x00), _mm_load_ps(b.f[0]))),
                                          _mm_mul_ps(_mm_shuffle_ps(a2, a2, 0xaa), b2)));
        return res;
    }
    void FromEulerAnglesZYX(float, float, float);
    union {
        float f[3][4];
        __m128 r[3];
    };
};



template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Q14: the handle manager's GetSmartPointer (const handle form), defined in this unit so the caller keeps the pointer in a register
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class TBO_InstanceData {
public:
    virtual void* DeleteInstance(unsigned int auiFlags);
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteInstance(1);
    }
    long refCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apPtr)
    {
        apPtr->DecRefCount();
    }
};

template <>
class BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> {
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            BSTSmartPointerIntrusiveRefCount<TBO_InstanceData>::Release(pPtr);
    }
    TBO_InstanceData* pPtr;
};

class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& rhs);
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, ::BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class NiAVObject {
public:
    virtual void VSlot000(); virtual void VSlot001(); virtual void VSlot002(); virtual void VSlot003();
    virtual NiNode* IsNode();
    virtual void VSlot005(); virtual void VSlot006(); virtual void VSlot007(); virtual void VSlot008(); virtual void VSlot009();
    virtual void VSlot010(); virtual void VSlot011(); virtual void VSlot012(); virtual void VSlot013(); virtual void VSlot014();
    virtual void VSlot015(); virtual void VSlot016(); virtual void VSlot017(); virtual void VSlot018(); virtual void VSlot019();
    virtual void VSlot020();
    virtual void VSlot021();
    virtual void VSlot022();
    virtual void VSlot023();
    virtual void VSlot024();
    virtual void VSlot025();
    virtual void VSlot026();
    virtual void VSlot027();
    virtual void VSlot028();
    virtual void VSlot029();
    virtual void VSlot030();
    virtual void VSlot031();
    virtual void VSlot032();
    virtual void VSlot033();
    virtual void VSlot034();
    virtual void VSlot035();
    virtual void VSlot036();
    virtual void VSlot037();
    virtual void VSlot038();
    virtual void VSlot039();
    virtual void VSlot040();
    virtual void VSlot041();
    virtual void VSlot042();
    virtual void VSlot043();
    virtual void VSlot044();
    virtual void SetAppCulled(bool b);
    uint64_t unk08;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    NiMatrix3 rotate;
    NiPoint3 translate;
};

class ProjectileLaunchData {
public:
    ProjectileLaunchData();
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    uint64_t pShooterCombatController;
    BGSObjectInstance FromWeapon;
    uint64_t pFromAmmo;
    unsigned int EquipIndex;
    float fZAngle;
    float fXAngle;
    uint32_t fYAngle;
    uint64_t pHomingTarget;
    uint64_t pParentCell;
    uint64_t pSpell;
    uint64_t unk70;
    uint64_t pPoison;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
};

class Projectile : public TESObjectREFR {
public:
    virtual void VSlot198();
    virtual void VSlot199();
    virtual void VSlot200();
    virtual void VSlot201();
    virtual void VSlot202();
    virtual void VSlot203();
    virtual void VSlot204();
    virtual void VSlot205();
    virtual void VSlot206();
    virtual void UpdateImpl(float afDelta) = 0;
    virtual void VSlot208();
    virtual void VSlot209();
    virtual void VSlot210();
    virtual void VSlot211();
    virtual void VSlot212();
    virtual void VSlot213();
    virtual void VSlot214();
    virtual void VSlot215();
    virtual void VSlot216();
    virtual void VSlot217();
    virtual void VSlot218();
    virtual void RunTargetPick();
    virtual void VSlot220();
    virtual void VSlot221();
    virtual void VSlot222();
    virtual void VSlot223();
    virtual void VSlot224();
    virtual void VSlot225();
    virtual void VSlot226();
    virtual void VSlot227();
    virtual void VSlot228();
    virtual void VSlot229();
    virtual void VSlot230();
    virtual void VSlot231();
    virtual void VSlot232();
    virtual bool ShouldUseDesiredTarget();
    bool GetFireNodePos(NiPoint3& arPos) const;
    BGSProjectile* GetProjectileBase() const;
    void SetProjectileOrientation(const NiMatrix3& arRotate);
    static bool SetOriginAndDirection(ProjectileLaunchData& arData);
    void SetHeading(float afAngle);
    void SetLooking(float afAngle);
    void Kill();
protected:
    void GetRotation(NiMatrix3& arRotate, NiAVObject* apNode);
    Explosion* CheckExplosion(float afDelta);
public:
    uint64_t ImpactsA_pBuffer;
    uint64_t unk118;
    unsigned int uiImpactCount;
    uint32_t unk124;
    uint64_t unk128;
    NiMatrix3 followOffset;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t spCollisionObject_m_pObject;
    uint64_t spDroppedRefr_m_pObject;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t spLight_m_pObject;
    uint64_t spActorCause_m_pObject;
    ObjectRefHandle shooter;
    uint32_t hDesiredTarget_iBits;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t pExplosion;
    uint64_t pSpell;
    uint64_t unk1d0;
    uint64_t pAVEffect;
    uint64_t spProjectileDBFiles_m_pObject;
    uint64_t hMuzzleFlashDBHandle_pEntry;
    uint64_t spMuzzleFlashArt_m_pObject;
    uint64_t pParticles;
    uint64_t unk200;
    uint64_t spTargetLimbObj_m_pObject;
    uint64_t pClonePoolKey;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    BGSObjectInstance weaponSource;
    uint64_t pAmmoSource;
    unsigned int equipIndex;
    uint32_t fDistanceMoved;
    uint64_t unk258;
    unsigned long long flags;
    uint64_t unk268;
};

class FlameProjectile : public Projectile {
    bool TestFormFlag(unsigned int bit) const { return ((iFormFlags >> bit) & 1) != 0; }
    bool TestProjFlag(unsigned int bit) const { return ((flags >> bit) & 1) != 0; }
protected:
    virtual void UpdateImpl(float afDelta);
public:
    float fExpirationTimer;
    float fConeAngle;
};

extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const NiMatrix3 NiMatrix3_IDENTITY;

bool TESObjectREFR_AddMasterParticleAddonNodes(NiNode* n, bool b);
bool TESObjectREFR_RemoveMasterParticleAddonNodes(NiNode* n);
void TESObjectREFR_SetLocationOnReference(Projectile* p, const NiPoint3& pos);

// src: PC_PDB_2019 0x140fb7330
void FlameProjectile::UpdateImpl(float afDelta)
{
    if (TestFormFlag(5))
        return;

    NiPointer<TESObjectREFR> spshooter;
    // Q14: the handle goes in as a temporary copy
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ObjectRefHandle(shooter), spshooter);
    NiAVObject* node = spshooter ? Get3D() : 0;

    // Q14: the start point's y and z are read as separate globals
    NiPoint3 fireNodePos(NiPoint3::ZERO.x, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    if (GetFireNodePos(fireNodePos) && node) {
        NiMatrix3 rotate = NiMatrix3_IDENTITY;
        GetRotation(rotate, 0);
        Actor* actor = 0;
        if (spshooter)
            actor = (spshooter->cFormType == ACHR_ID) ? (Actor*)(TESObjectREFR*)spshooter : actor;
        if (actor) {
            TESRace* race = actor->pRace;
            if ((race && (race->cFlags & 1)) || ShouldUseDesiredTarget()) {
                SetProjectileOrientation(rotate);
            } else {
                ProjectileLaunchData launchData;
                launchData.FromWeapon = weaponSource;
                launchData.EquipIndex = equipIndex;
                launchData.pShooter = spshooter;
                launchData.pProjectileBase = GetProjectileBase();
                SetOriginAndDirection(launchData);
                SetHeading(launchData.fZAngle);
                SetLooking(launchData.fXAngle);
            }
            rotate.FromEulerAnglesZYX(data.Angle.z, 0.0f, data.Angle.x);
        } else {
            rotate = rotate * followOffset;
            SetProjectileOrientation(rotate);
        }
        node->rotate = rotate;
        node->translate = fireNodePos;
        TESObjectREFR_SetLocationOnReference(this, fireNodePos);
    }
    if (fExpirationTimer == 0.0f) {
        RunTargetPick();
        CheckExplosion(afDelta);
    }
    if (node) {
        if (fExpirationTimer == 0.0f) {
            TESObjectREFR_AddMasterParticleAddonNodes(node->IsNode(), false);
            node->SetAppCulled(false);
        } else if (fExpirationTimer > 0.3f) {
            node->SetAppCulled(true);
            TESObjectREFR_RemoveMasterParticleAddonNodes(node->IsNode());
        }
    }
    afDelta += fExpirationTimer;
    fExpirationTimer = afDelta;
    if (afDelta > 1.0f) {
        if ((uiImpactCount == 0 || TestProjFlag(22)) && !ShouldUseDesiredTarget())
            Kill();
    }
}
