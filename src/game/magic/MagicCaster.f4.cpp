// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "Setting.h"

// @f4 0x140c66750
namespace ns_MagicCaster_FinishCast {
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// An intrusively counted object (count at 0x08) deleted through its virtual destructor.
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 in place of the destructor below

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            DeleteThis(1);
    }

    unsigned int uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    T* pObject;
};

class TESObjectREFR;
class BGSProjectile;

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    BGSProjectile* GetProjectile(bool abDualCast);
};

// src: PC_PDB_2019 (MagicItem: GetCastingType in slot 105, GetDelivery in slot 107)
class MagicItem : public TESForm
{
public:
    virtual void unresolved_vfunc_074();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_075();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_076();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_077();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_078();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_079();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_080();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_081();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_082();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_083();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_084();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_085();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_086();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_087();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_088();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_089();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_090();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_091();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_092();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_093();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_094();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_095();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_096();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_097();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_098();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_099();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual int GetCastingType() const;   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual int GetDelivery() const;   // slot 107 (+0x358)
    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (ProjectileLaunchData, 0xa0 bytes: the projectile at 0x18, the shooter at 0x20, a counted
// reference at 0x38, the casting source at 0x70)
class ProjectileLaunchData
{
public:
    ProjectileLaunchData();

    char cData00[0x18];
    BGSProjectile* pProjectileBase;                     // 0x18
    TESObjectREFR* pShooter;                            // 0x20
    char cData28[0x38 - 0x28];
    BSTSmartPointer<BSIntrusiveRefCounted> spData;      // 0x38
    char cData40[0x70 - 0x40];
    int eCastingSource;                                 // 0x70
    char cData74[0xa0 - 0x74];
};

class Projectile : public TESForm, public BSHandleRefObject
{
public:
    void Kill();

    // The functor that matches a launch data to a live projectile.
    class FindMatchingProjectileFunctor
    {
    };

    class Manager
    {
    public:
        template <class Functor>
        __declspec(noalias) NiPointer<Projectile> Find(const ProjectileLaunchData& arData, const Functor& arFunctor);
    };
};

extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_42;   // Projectile::Manager singleton
extern unsigned int BSUntypedPointerHandle_21_5_hNull;           // the null handle

// src: PC_PDB_2019 (MagicCaster)
class MagicCaster
{
public:
    enum State
    {
        kState_None = 0
    };

    virtual ~MagicCaster();
    virtual void unresolved_vfunc_001();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_002();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_003();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_004();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_005();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_006();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_007();   // slot 7 (+0x38)
    virtual void ClearSounds();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_009();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_010();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_011();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_012();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_013();   // slot 13 (+0x68)
    virtual TESObjectREFR* GetCasterStatsObject(bool abAllowNone) const;   // slot 14 (+0x70)
    virtual void unresolved_vfunc_015();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_016();   // slot 16 (+0x80)
    virtual void SetCurrentState(State aeState);   // slot 17 (+0x88)
    virtual void unresolved_vfunc_018();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_019();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_020();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_021();   // slot 21 (+0xa8)
    virtual int GetCastingSource() const;   // slot 22 (+0xb0)
    virtual bool GetIsDualCasting() const;   // slot 23 (+0xb8)
    virtual void SetDualCasting(bool abDualCasting);   // slot 24 (+0xc0)

    void FinishCast();

    char hSounds[0x20 - 0x08];      // 0x08 BSTArray<BSSoundHandle>
    unsigned int hDesiredTarget;    // 0x20
    char cData24[0x28 - 0x24];
    MagicItem* pCurrentSpell;       // 0x28
    State eState;                   // 0x30
    float fCastingTimer;            // 0x34
    float fCurrentSpellCost;        // 0x38
    float fMagnitudeOverride;       // 0x3c
    float fNextTargetUpdate;        // 0x40
    float fProjectileTimer;         // 0x44
};

// Ends the current cast: a concentration spell fired as a projectile stops the projectile it launched; then the
// caster's sounds, spell, timers, state, target and dual casting are reset.
// src: PC_PDB_2019 0x140c66750
void MagicCaster::FinishCast()
{
    MagicItem* pSpell = pCurrentSpell;
    if (BSTSingletonSDMBase_pinstanceS_42 && pSpell && pSpell->GetCastingType() == 2 && pSpell->GetDelivery() == 2)
    {
        ProjectileLaunchData kData;
        kData.pShooter = GetCasterStatsObject(false);
        const bool bDualCasting = GetIsDualCasting();
        kData.pProjectileBase = pSpell->GetAVEffect()->GetProjectile(bDualCasting);
        kData.eCastingSource = GetCastingSource();
        Projectile::FindMatchingProjectileFunctor kFunctor;
        NiPointer<Projectile> spProjectile = BSTSingletonSDMBase_pinstanceS_42->Find(kData, kFunctor);
        if (spProjectile)
            spProjectile->Kill();
    }
    ClearSounds();
    pCurrentSpell = 0;
    fNextTargetUpdate = 0.0f;
    fCastingTimer = 0.0f;
    fCurrentSpellCost = 1.0f;
    eState = kState_None;
    SetCurrentState(kState_None);
    hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
    eState = kState_None;
    SetDualCasting(false);
}
}   // namespace ns_MagicCaster_FinishCast

// @f4 0x140c69390
namespace ns_Projectile_Manager_Find_Projectile_FindMatchingProjectileFunctor {
// src: PC_PDB_2019 0x140c69390

extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedDecrement(long volatile*);

class HandleManager {};
class ProjectileLaunchData {};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRef() {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_refCount;
};

template <class T, class HM>
class BSPointerHandleManagerInterface {};

template <class T>
class BSPointerHandleSmartPointer;

class Projectile {
public:
    struct FindMatchingProjectileFunctor {
        bool operator()(
            const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& proj,
            const ProjectileLaunchData& data) const;
    };
    uint8_t m_unk00[0x20];
    NiRefObject m_refObj;
};

template <class T>
class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer() : m_ptr(0) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs) : m_ptr(rhs.m_ptr) {
        if (m_ptr) {
            m_ptr->m_refObj.IncRef();
        }
    }
    ~BSPointerHandleSmartPointer() {
        if (m_ptr) {
            m_ptr->m_refObj.DecRef();
        }
    }

    BSPointerHandleSmartPointer& operator=(const BSPointerHandleSmartPointer& rhs) {
        Projectile* old = m_ptr;
        Projectile* next = rhs.m_ptr;
        if (old != next) {
            if (next) {
                next->m_refObj.IncRef();
            }
            m_ptr = next;
            if (old) {
                old->m_refObj.DecRef();
            }
        }
        return *this;
    }

    Projectile* m_ptr;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjHandlePtr;

template <class T>
struct SimpleArray {
    __forceinline uint32_t FindMatch(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor) const {
        uint32_t idx = 0xFFFFFFFFu;
        uint32_t count = m_size;
        for (uint32_t i = 0; i < count; ++i) {
            if (idx != 0xFFFFFFFFu) {
                break;
            }
            if (functor(m_data[i], data)) {
                idx = i;
            }
        }
        return idx;
    }

    T* m_data;
    uint32_t m_capacity;
    uint32_t m_pad0C;
    uint32_t m_size;
    uint32_t m_pad14;
};

class ProjectileManager {
public:
    ProjHandlePtr FindMatching(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor);

    uint8_t m_unk00[0x08];
    SimpleArray<ProjHandlePtr> m_arr08;
    SimpleArray<ProjHandlePtr> m_arr20;
    uint8_t m_unk38[0x50 - 0x38];
    BSSpinLock m_lock;
};

ProjHandlePtr ProjectileManager::FindMatching(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    ProjHandlePtr result;
    uint32_t idx = m_arr08.FindMatch(data, functor);
    if (idx < m_arr08.m_size) {
        result = m_arr08.m_data[idx];
    } else {
        idx = m_arr20.FindMatch(data, functor);
        if (idx < m_arr20.m_size) {
            result = m_arr20.m_data[idx];
        }
    }
    return result;
}
}   // namespace ns_Projectile_Manager_Find_Projectile_FindMatchingProjectileFunctor

// @f4 0x142a96aa0
namespace ns_init_bMagicDebug {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace ns_init_bMagicDebug

// @f4 0x142a96b90
namespace ns_init_fMagicTargetLocationNormalActorRadius {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace ns_init_fMagicTargetLocationNormalActorRadius

// @f4 0x142bd5530
namespace ns_atexit_bMagicDebug {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace ns_atexit_bMagicDebug

// @f4 0x142bd5570
namespace ns_atexit_fMagicTargetLocationExtraLargeActorRadius {
// src: PC_PDB_2019 0x142a96b20: fMagicTargetLocationExtraLargeActorRadius. One definition, two functions: its dynamic initializer 0x142a96b20 and its atexit
// destructor 0x142bd5570.
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);
}   // namespace ns_atexit_fMagicTargetLocationExtraLargeActorRadius

// @f4 0x142bd55b0
namespace ns_atexit_fMagicTargetLocationNormalActorRadius {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace ns_atexit_fMagicTargetLocationNormalActorRadius
