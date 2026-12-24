// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPointerHandle.h"
#include "NiPoint3A.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x140fdf800
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_VATSCommand_ctor_void {
// VATSCommand::VATSCommand() — the default constructor of the VATS command record.
// src: PC_PDB_2019 0x140fdf800 (function name, declaration, class layouts and member names)

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;
class bhkNPCollisionObject;
class NiAVObject;
class SpellItem;
class TESForm;
class TESObjectREFR;
class TESAmmo;
template <class T> class NiPointer;

// src: PC_PDB_2019 enumeration ActionPoints::Action; ACTION_COUNT is the value the constructor stores
namespace ActionPoints
{
    enum Action
    {
        ACTION_ATTACK_UNARMED = 0,
        ACTION_ATTACK_ONE_HAND_MELEE = 1,
        ACTION_ATTACK_TWO_HAND_MELEE = 2,
        ACTION_ATTACK_MAGIC = 3,
        ACTION_ATTACK_RANGED = 4,
        ACTION_RELOAD = 5,
        ACTION_SWITCH_WEAPON = 6,
        ACTION_TOGGLE_WEAPON_DRAWN = 7,
        ACTION_HEAL = 8,
        ACTION_PLAYER_VATS_DEATH = 9,
        ACTION_PLAYER_DIALOGUE = 10,
        ACTION_SIGHTED_ENTER = 11,
        ACTION_COUNT = 12
    };
}

// src: PC_PDB_2019 enumeration BGSBodyPartDefs::LIMB_ENUM; LIMB_NONE is the value the constructor stores
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_BEGIN = 0,
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1,
        LIMB_EYE_1 = 2,
        LIMB_LOOKAT_1 = 3,
        LIMB_FLY_GRAB = 4,
        LIMB_HEAD_2 = 5,
        LIMB_LEFT_ARM_1 = 6,
        LIMB_LEFT_ARM_2 = 7,
        LIMB_RIGHT_ARM_1 = 8,
        LIMB_RIGHT_ARM_2 = 9,
        LIMB_LEFT_LEG_1 = 10,
        LIMB_LEFT_LEG_2 = 11,
        LIMB_LEFT_LEG_3 = 12,
        LIMB_RIGHT_LEG_1 = 13,
        LIMB_RIGHT_LEG_2 = 14,
        LIMB_RIGHT_LEG_3 = 15,
        LIMB_BRAIN = 0x10,
        LIMB_WEAPON = 0x11,
        LIMB_ROOT = 0x12,
        LIMB_COM = 0x13,
        LIMB_PELVIS = 0x14,
        LIMB_CAMERA = 0x15,
        LIMB_OFFSET_ROOT = 0x16,
        LIMB_LEFT_FOOT = 0x17,
        LIMB_RIGHT_FOOT = 0x18,
        LIMB_FACE_TARGET_SOURCE = 0x19,
        LIMB_COUNT = 0x1a
    };
}

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the no-argument constructor zeroes the count; the
// other special members; the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    ~BSIntrusiveRefCounted() {}
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;   // 0x0
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the no-argument constructor clears the pointer; the
// other special members; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {}
    NiPointer(const NiPointer<T>& arPtr);
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);

    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the members at their offsets; the size, 0x40)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;   // 0x0
    NiPoint3A kNormal;   // 0x10
    NiPoint3A kVelocity;   // 0x20
    NiPointer<bhkNPCollisionObject> spColObj;   // 0x30
    void* unk38;   // 0x38
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the special members; the members at their offsets,
// pointer-size members of a class type held as plain pointers; the size, 0xe0)
class __declspec(align(16)) HitData
{
public:
    HitData();
    HitData(const HitData& arThat);
    HitData& operator=(const HitData& arThat);
    ~HitData();

    static bool bPredictingBaseDamage;

    DamageImpactData ImpactData;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;   // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;   // 0x48
    unsigned int unk4c;   // 0x4c
    void* spAttackData;   // 0x50
    TESForm* pObject;   // 0x58
    void* spInstanceData;   // 0x60
    SpellItem* pCriticalEffect;   // 0x68
    SpellItem* pHitEffect;   // 0x70
    void* spVATSCommand;   // 0x78
    const TESAmmo* pAmmo;   // 0x80
    void* pDamageTypesA;   // 0x88
    float fHealthDamage;   // 0x90
    float fTotalDamage;   // 0x94
    float fPhysicalDamage;   // 0x98
    float fTargetedLimbDamage;   // 0x9c
    float fPercentBlocked;   // 0xa0
    float fResistedPhysicalDamage;   // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;   // 0xac
    float fSneakAttackBonus;   // 0xb0
    float fBonusHealthDamageMult;   // 0xb4
    float fPushBack;   // 0xb8
    float fReflectedDamage;   // 0xbc
    float fCriticalDamageMult;   // 0xc0
    unsigned int uiFlags;   // 0xc4
    unsigned int EquipIndex;   // 0xc8
    unsigned int uiMaterial;   // 0xcc
    int eDamageLimb;   // 0xd0
    unsigned int unkD4;   // 0xd4
    unsigned int unkD8;   // 0xd8
    unsigned int unkDC;   // 0xdc
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (base, the special members, the members at their offsets,
// the size, 0x130)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    VATSCommand();
    VATSCommand(const VATSCommand& arCommand);
    ~VATSCommand();

    ActionPoints::Action eAction;   // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x8
    BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0xc
    NiPointer<NiAVObject> spAimAtObj;   // 0x10
    HitData hitData;   // 0x20
    SpellItem* pMeleeImpactEffect;   // 0x100
    float fActionPointCost;   // 0x108
    float fMinActionTime;   // 0x10c
    float fActionExecuteDelay;   // 0x110
    float fFakeShotFrequency;   // 0x114
    float fDamageMult;   // 0x118
    unsigned int uiLoadedAmmoCount;   // 0x11c
    unsigned char ucFireShots;   // 0x120
    bool bStranger : 1;   // 0x121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;   // 0x122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(DamageImpactData) == 0x40, "DamageImpactData layout");
static_assert(sizeof(HitData) == 0xe0, "HitData layout");
static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand layout");

// src: PC_PDB_2019 0x140fdf800
VATSCommand::VATSCommand()
{
    bStranger = false;
    bParalyzingPalm = false;
    bLeftHandCast = false;
    bExecuteAction = false;
    bActionExecuteSuccess = false;
    eAction = ActionPoints::ACTION_COUNT;
    // Q14: the target handle is cleared through memset so that the store stands on its own: written as a plain
    // member store the compiler would carry the flag assignments above over it and fold them with ucFireShots
    // into one word store
    memset(&hTarget, 0, sizeof(hTarget));
    bNextShotCausesCritical = false;
    bSpendCriticalCharge = false;
    bAttackChanceHit = true;
    fActionPointCost = 0.0f;
    fMinActionTime = 0.0f;
    bShotFired = false;
    bCriticalAttack = false;
    bSyncedAnim = false;
    bAttemptChain = true;
    bAllowWarp = false;
    bMeleeSneakAttack = false;
    fActionExecuteDelay = 0.0f;
    fFakeShotFrequency = 0.0f;
    fDamageMult = 1.0f;
    uiLoadedAmmoCount = 0;
    ucFireShots = 0;
    eLimb = BGSBodyPartDefs::LIMB_NONE;
    pMeleeImpactEffect = 0;
}
}   // namespace ns_VATSCommand_ctor_void
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140fe5d50
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_VATS_FreeHeadAction {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class Actor;
class BSLight;
class Projectile;
class TESIdleForm;
class TESObjectREFR;
class VATSCameraContext;
class VATSCommand;
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
class TESDeathEvent;

// src: modding community, intrusive pointer policies
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (object)
            object->DecRefCount();
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

    __forceinline ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* pointer;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw() { if (pointer) pointer->DecRefCount(); }

    T* pointer;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 ActionPoints::Action
namespace ActionPoints
{
    enum Action
    {
        kReload = 5,
        kReloadAlternate = 11
    };
}

// src: PC_PDB_2019 HitData methods and VATS command link
class HitData
{
public:
    ~HitData() throw(); // Q14: Original has no unwind cleanup for the command release.
    void ClearVATSCommand();

    float hitPositionX;
    float hitPositionY;
    float hitPositionZ;
    float hitDirectionX;
    float hitDirectionY;
    float hitDirectionZ;
    uint32_t aggressor;
    uint32_t target;
    uint32_t source;
    const void* weapon;
    const void* weaponInstance;
    const void* criticalEffect;
    const void* damageTypes;
    const void* attackData;
    const void* hitMaterial;
    float healthDamage;
    float totalDamage;
    float physicalDamage;
    float stagger;
    float sneakAttackMultiplier;
    float bonusHealthDamageMultiplier;
    uint32_t flags;
    float reflectedDamage;
    VATSCommandPtr vatsCommand;
    const void* unk80;
    const void* unk88;
    const void* unk90;
    const void* unk98;
    const void* unkA0;
    const void* unkA8;
    const void* unkB0;
    const void* unkB8;
    const void* unkC0;
    const void* unkC8;
    const void* unkD0;
    const void* unkD8;
};

static_assert(offsetof(HitData, vatsCommand) == 0x78, "HitData::vatsCommand offset");
static_assert(sizeof(HitData) == 0xE0, "HitData size");

// src: PC_PDB_2019 VATSCommand; fields verified from VATSCommand::VATSCommand and SetupReloadCommand
class VATSCommand
{
public:
    ~VATSCommand() throw() {}
    __forceinline void DecRefCount()
    {
        if (refCount == 2 && hitData.vatsCommand.pointer == this)
            hitData.ClearVATSCommand();
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~VATSCommand();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long refCount;
    ActionPoints::Action actionType;
    ObjectRefHandle targetHandle;
    int32_t bodyPartIndex;
    NiPointer<NiRefObject> targetNode;
    const void* unk18;
    HitData hitData;
    const void* unk100;
    float actionPointsCost;
    float unk10C;
    const void* unk110;
    float damageMultiplier;
    float unk11C;
    uint8_t attackCount;
};

static_assert(offsetof(VATSCommand, actionType) == 0x04, "VATSCommand::actionType offset");
static_assert(offsetof(VATSCommand, targetHandle) == 0x08, "VATSCommand::targetHandle offset");
static_assert(offsetof(VATSCommand, targetNode) == 0x10, "VATSCommand::targetNode offset");
static_assert(offsetof(VATSCommand, hitData) == 0x20, "VATSCommand::hitData offset");
static_assert(offsetof(VATSCommand, attackCount) == 0x120, "VATSCommand::attackCount offset");

// src: PC_PDB_2019 ActionPoints::IsMeleeAttackAction (0x140699520)
extern "C" bool ActionPoints_IsAttackAction(ActionPoints::Action actionType);

namespace VATSUtils
{
    // src: PC_PDB_2019 0x140fe85b0
    void StopCommandAction(const VATSCommand& command, Actor& attacker);
}

// src: reasoned name for the stateless command removal predicate (lambda in VATS::FreeHeadAction)
struct InvalidCommandPredicate
{
    bool operator()(const VATSCommandPtr& command) const
    {
        return command.pointer == nullptr;
    }
};

// src: PC_PDB_2019 BSTArrayIterator
template <class T>
struct BSTArrayIterator
{
    T* pointer;

    T& operator*() const { return *pointer; }
    T* operator->() const { return pointer; }
    bool operator==(const BSTArrayIterator& other) const { return pointer == other.pointer; }
    bool operator!=(const BSTArrayIterator& other) const { return pointer != other.pointer; }
    BSTArrayIterator& operator--()
    {
        --pointer;
        return *this;
    }
};

// src: PC_PDB_2019 BSTArray members and layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    bool empty() const { return size == 0; }
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    Iterator rbegin()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() + (size - 1);
        return it;
    }

    Iterator rend()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() - 1;
        return it;
    }

    void Remove(uint32_t index, uint32_t count);

    __forceinline void RemoveRange(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (GetData()) {
                DestructItems(0, size);
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i)
                GetData()[index + i].~T();
            MoveItems(GetData(), index, index + count, size - (index + count), sizeof(T));
            size -= count;
        }
    }

    __forceinline Iterator RRemoveAt(Iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.pointer - GetData());
        Remove(index, 1);
        Iterator result;
        result.pointer = empty() ? nullptr : GetData() + (index - 1);
        return result;
    }

    // Q14: Stand-in body for BSTArray::ConditionalRemove<lambda> (0x140fe9d40), a header
    // template defined in VATS.cpp whose body the compiler inspects to see the empty
    // predicate is untouched, keeping the second home slot free for saved registers.
    void ConditionalRemove(const InvalidCommandPredicate& predicate, bool fastRemove)
    {
        T* it = empty() ? nullptr : GetData();
        while (it != (empty() ? nullptr : GetData() + size)) {
            if (predicate(*it)) {
                uint32_t idx = static_cast<uint32_t>(it - GetData());
                if (fastRemove) {
                    Remove(idx, 1);
                    Remove(idx, 1);
                } else {
                    RemoveRange(idx, 1);
                }
                it = empty() ? nullptr : GetData() + idx;
            } else {
                ++it;
            }
        }
    }

private:
    friend class VATS;

    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<VATSCommandPtr, BSTArrayHeapAllocator> VATSCommandArray;

// src: PC_PDB_2019 VATS layout
class VATS :
    public BSTEventSink<WeaponFiredEvent>,
    public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
protected:
    void FreeHeadAction();

    enum VATS_MODE_ENUM : uint32_t;
    VATSCommandArray CommandsA;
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
    NiPointer<Actor> spStranger;
    NiPointer<Projectile> spPredictionProjectile;
    VATSCommandPtr spReloadCommand;
    VATSCommandPtr spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
    bool bProjectileNearTarget;
    bool bApplyCritical;
    bool bFirstAttackExecuted;
    bool bFirstAttackFired;
    bool bReadyForShutdown;
    bool bWantsStranger;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x140fe5d50
void VATS::FreeHeadAction()
{
    if (!CommandsA.empty()) {
        if (spVATSAttacker.pointer && ActionPoints_IsAttackAction(CommandsA[0]->actionType)) {
            const VATSCommand& command = *CommandsA[0];
            if (command.attackCount > 0)
                VATSUtils::StopCommandAction(command, *spVATSAttacker.pointer);
        }

        CommandsA.RemoveRange(0, 1);

        const InvalidCommandPredicate predicate;
        CommandsA.ConditionalRemove(predicate, false);

        ObjectRefHandle lastTargetHandle;
        VATSCommandArray::Iterator command = CommandsA.rbegin();
        while (command != CommandsA.rend()) {
            if ((*command)->actionType == ActionPoints::kReload ||
                (*command)->actionType == ActionPoints::kReloadAlternate) {
                if (command == CommandsA.rbegin()) {
                    command = CommandsA.RRemoveAt(command);
                    continue;
                }
                (*command)->targetHandle = lastTargetHandle;
            } else {
                lastTargetHandle = (*command)->targetHandle;
            }
            --command;
        }

        fVATSCommandTimer = 0.0f;
    }
}
}   // namespace ns_VATS_FreeHeadAction
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
