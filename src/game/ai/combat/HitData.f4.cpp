// Functions of game/ai/combat/HitData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x140fbf390
namespace ns_HitData_PredictVATSCommandHealthDamage {
class TESForm;
class TESObjectWEAP;
class SpellItem;
class TESAmmo;
class VATSCommand;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    // Method and field names are guesses.
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    volatile long uiRefCount;   // +0x08
};

class BSIntrusiveRefCounted
{
public:
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }   // name is a guess

    volatile long uiRefCount;   // +0x00, name is a guess
};

class BGSAttackData : public NiRefObject
{
};

class bhkNPCollisionObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr);
};

template <class T>
void BSTSmartPointerIntrusiveRefCount<T>::Release(T* apPtr)
{
    if (apPtr && apPtr->DecRef() == 0)
        delete apPtr;
}

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

// The command keeps its own hit data, so its release is written in the command's unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class Actor;
class TESObjectREFR;

class BGSEquipIndex
{
public:
    BGSEquipIndex() : uiIndex(0xFFFFFFFF) {}

    uint32_t uiIndex;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

class BSTArrayHeapAllocator;
template <class T, class Allocator> class BSTArray;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };

    void Clear(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>*& arpArray);
}

// Three 16-byte vectors; the constructor is out of line, so only the layout matters here.
struct __declspec(align(16)) ImpactVector   // name is a guess
{
    float x;
    float y;
    float z;
    float w;
};

struct DamageImpactData
{
    DamageImpactData();

    ImpactVector unknown00;   // meaning unknown
    ImpactVector unknown10;   // meaning unknown
    ImpactVector unknown20;   // meaning unknown
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // +0x30, name is a guess
};

typedef int STAGGER_MAGNITUDE;

namespace BGSBodyPartDefs
{
    typedef int LIMB_ENUM;
}

namespace ActionPoints
{
    typedef int Action;
}

class HitData
{
public:
    HitData()
        : Weapon(0, 0), pDamageTypesA(0)
    {
        ClearData();
    }
    ~HitData()
    {
        if (pDamageTypesA)
            BGSTypedFormValuePair::Clear(pDamageTypesA);
    }

    void ClearData();
    void InitializeHitData(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand);
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand);

    DamageImpactData ImpactData;                       // +0x00
    BSPointerHandle<Actor> hAggressor;                 // +0x40
    BSPointerHandle<Actor> hTarget;                    // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // +0x48
    NiPointer<BGSAttackData> spAttackData;             // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // +0x58
    SpellItem* pCriticalEffect;                        // +0x68
    SpellItem* pHitEffect;                             // +0x70
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                              // +0x80
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pDamageTypesA;   // +0x88
    float fHealthDamage;                               // +0x90
    float fTotalDamage;                                // +0x94
    float fPhysicalDamage;                             // +0x98
    float fTargetedLimbDamage;                         // +0x9C
    float fPercentBlocked;                             // +0xA0
    float fResistedPhysicalDamage;                     // +0xA4
    float fResistedTypedDamage;                        // +0xA8
    STAGGER_MAGNITUDE eStagger;                        // +0xAC
    float fSneakAttackBonus;                           // +0xB0
    float fBonusHealthDamageMult;                      // +0xB4
    float fPushBack;                                   // +0xB8
    float fReflectedDamage;                            // +0xBC
    float fCriticalDamageMult;                         // +0xC0
    uint32_t uiFlags;                                  // +0xC4
    BGSEquipIndex EquipIndex;                          // +0xC8
    uint32_t uiMaterial;                               // +0xCC
    BGSBodyPartDefs::LIMB_ENUM eDamageLimb;            // +0xD0
};

class VATSCommand : public BSIntrusiveRefCounted
{
public:
    ActionPoints::Action eAction;   // +0x04
};

// src: PC_PDB_2019 0x140fbf390
float HitData::PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspVATSCommand)
{
    if (!aspVATSCommand)
        return 0.0f;

    HitData hitData;
    // Flag meanings unknown: bit 0x1000 is set for every action but action 4; bit 0x2000 is always set.
    if (aspVATSCommand->eAction != 4)
        hitData.uiFlags |= 0x1000u;
    else
        hitData.uiFlags &= ~0x1000u;
    hitData.uiFlags |= 0x2000u;
    hitData.InitializeHitData(aspVATSCommand);
    return hitData.fHealthDamage;
}
}   // namespace ns_HitData_PredictVATSCommandHealthDamage

// @f4 0x140fbf4e0
namespace ns_HitData_PredictBaseDamage {
class Actor;
class TESAmmo;
class EnchantmentItem;
class VATSCommand;
class TESForm {
public:
  virtual ~TESForm();
};
class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *pEnchantment;
};
struct Enchantments : BSTArrayHeapAllocator, BSTArrayBase {
  bool empty() const { return size == 0; }
  EnchantmentItem **begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  EnchantmentItem **end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class TBO_InstanceData {
public:
  struct Methods {
    void (*destroy)(TBO_InstanceData *, unsigned);
    void *other[6];
    Enchantments *(*enchantments)(TBO_InstanceData *);
  } *methods;
  long refs;
  void release() {
    if (!_InterlockedDecrement(&refs))
      methods->destroy(this, 1);
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {
    char attributes[0x100];
    unsigned uiFlags;
    char shootingData[0x1c];
    unsigned short usAmmoCapacity;
    bool automatic() const { return ((uiFlags >> 3) & 1) != 0; }
  };
  char weaponForm[0x190];
  InstanceData WeaponData;
  TBO_InstanceData *instance() {
    struct Methods {
      void *formMethods[87];
      TBO_InstanceData *(*get)(TESObjectWEAP *);
    };
    return (*reinterpret_cast<Methods **>(this))->get(this);
  }
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *spInstanceData;
};
class BGSExplosion {
public:
  char formAndModel[0x120];
  float damage, innerRadius, outerRadius;
};
class BGSProjectile {
public:
  char form[0xc0];
  unsigned flags;
  char projectileData[0x24];
  BGSExplosion *explosion;
  bool isExplosive() const { return hasFlag(1) && explosion; }
  BGSExplosion *getExplosion() const { return explosion; }
  bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refs;
  void release() {
    long count = _InterlockedDecrement(&refs);
    if (!count)
      DeleteThis();
  }
};
struct NiReference {
  NiRefObject *ptr;
  NiReference(NiRefObject *value = 0) : ptr(value) {}
  ~NiReference() {
    if (ptr)
      ptr->release();
  }
};
struct DamageImpactData {
  __m128 kLocation, kNormal, kVelocity;
  NiRefObject *spColObj;
  DamageImpactData();
  ~DamageImpactData() {
    if (spColObj)
      spColObj->release();
  }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    if (spInstanceData)
      spInstanceData->release();
  }
};
class HitData;
typedef BGSObjectInstanceT<TESObjectWEAP> WeaponInstance;
extern void HitData_ClearData(HitData *);
extern void HitData_InitializeHitData_HitData(HitData *, Actor *, Actor *, const WeaponInstance &,
                          unsigned, bool);
extern BGSProjectile *TESObjectWEAP_GetProjectile(const TESObjectWEAP *, const TESAmmo *,
                                    TESObjectWEAP::InstanceData *);
extern float CombatFormulas_CalcExplosionPower(float, float, float);
extern void HitData_InitializeExplosionData_HitData(HitData *, Actor *, Actor *, const WeaponInstance &,
                          BGSExplosion &, float, float);
extern void BGSTypedFormValuePair_Clear(void *&);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *);
struct DamageVisitor {
  float &total;
};
extern int lambda_a2ad2d38_operator_call(DamageVisitor *, EnchantmentItem *);
extern unsigned BGSEquipIndex_DEFAULT;
extern __declspec(thread) bool HitData_bPredictingBaseDamage;
extern const float real_3f800000, real_3f000000;
extern float fCombatPredictDamageExplosionAltDistance_uValue_str, fCombatPredictDamageExplosionDistance_uValue_str;
class HitData {
public:
  DamageImpactData ImpactData;
  unsigned hAggressor, hTarget, hSourceRef;
  NiReference spAttackData;
  BGSObjectInstance Weapon;
  void *pCriticalEffect, *pHitEffect;
  VATSCommand *spVATSCommand;
  const TESAmmo *pAmmo;
  void *pDamageTypesA;
  float fHealthDamage;
  float otherDamage[12];
  unsigned uiFlags, EquipIndex, uiMaterial, eDamageLimb;
  HitData()
      : hAggressor(0), hTarget(0), hSourceRef(0), spAttackData(0), Weapon(0, 0),
        spVATSCommand(0), pDamageTypesA(0), EquipIndex(-1) {
    HitData_ClearData(this);
  }
  ~HitData() {
    if (pDamageTypesA)
      BGSTypedFormValuePair_Clear(pDamageTypesA);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spVATSCommand);
  }
  static float PredictBaseDamage(Actor *, Actor *, const WeaponInstance &,
                                 const TESAmmo *);
};
// src: PC_PDB_2019 0x140fbf4e0
float HitData::PredictBaseDamage(Actor *apAggressor, Actor *apTarget,
                                 const WeaponInstance &arWeapon,
                                 const TESAmmo *apAmmo) {
  bool previous = HitData_bPredictingBaseDamage;
  HitData_bPredictingBaseDamage = true;
  HitData hitData;
  hitData.uiFlags |= 0x4000;
  hitData.pAmmo = apAmmo;
  HitData_InitializeHitData_HitData(&hitData, apAggressor, apTarget, arWeapon, BGSEquipIndex_DEFAULT,
                false);
  float damage = hitData.fHealthDamage;
  TESObjectWEAP *weapon = arWeapon.pObject;
  float factor =
      weapon && (arWeapon.spInstanceData ? arWeapon.spInstanceData->automatic()
                                         : weapon->WeaponData.automatic())
          ? (arWeapon.spInstanceData ? arWeapon.spInstanceData->usAmmoCapacity
                                     : weapon->WeaponData.usAmmoCapacity) *
                real_3f000000
          : real_3f800000;
  float fsecondaryDamage = 0;
  BGSProjectile *projectile =
      weapon ? TESObjectWEAP_GetProjectile(weapon, apAmmo, arWeapon.spInstanceData) : 0;
  BGSExplosion *explosion =
      projectile && projectile->isExplosive() ? projectile->getExplosion() : 0;
  if (explosion) {
    HitData secondaryHitData;
    secondaryHitData.uiFlags |= 0x4000;
    float power =
        CombatFormulas_CalcExplosionPower(explosion->innerRadius, explosion->outerRadius,
                      projectile->hasFlag(2) ? fCombatPredictDamageExplosionAltDistance_uValue_str : fCombatPredictDamageExplosionDistance_uValue_str);
    HitData_InitializeExplosionData_HitData(&secondaryHitData, apAggressor, apTarget, arWeapon,
                  *explosion, explosion->damage, power);
    fsecondaryDamage = secondaryHitData.fHealthDamage;
  }
  DamageVisitor visitor = {fsecondaryDamage};
  TBO_InstanceData *data = arWeapon.spInstanceData;
  if (!data)
    data = arWeapon.pObject ? arWeapon.pObject->instance() : 0;
  TESEnchantableForm *enchantable = dynamic_cast<TESEnchantableForm *>(
      static_cast<TESForm *>(arWeapon.pObject));
  if (enchantable) {
    Enchantments *list = data ? data->methods->enchantments(data) : 0;
    if (list) {
      for (EnchantmentItem *item : *list)
        if (lambda_a2ad2d38_operator_call(&visitor, item) != 1)
          break;
    }
    lambda_a2ad2d38_operator_call(&visitor, enchantable->pEnchantment);
  }
  HitData_bPredictingBaseDamage = previous;
  return damage * factor + fsecondaryDamage;
}
}   // namespace ns_HitData_PredictBaseDamage

// @f4 0x140fbf8f0
namespace ns_HitData_CalculateStagger {
enum STAGGER_MAGNITUDE { kNone, kSmall };
class ActorValueOwner;
class TESForm {
public:
  char formData[0x2a0];
  int stagger;
};
class TESObjectARMO : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
struct ArmorInstanceData : TBO_InstanceData {
  char armorProperties[0x50 - 0x10];
  int stagger;
};
struct WeaponInstanceData : TBO_InstanceData {
  char weaponProperties[0x108 - 0x10];
  int stagger;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  BGSObjectInstance(const BGSObjectInstance &);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class ActorBase {
public:
  virtual ~ActorBase();
  char state[0x50];
};
class Actor : public ActorBase, public ActorValueOwner {
public:
  char combatData[0x2d0 - 0x60];
  unsigned actorFlags;
  bool IsBashing() const;
  bool GetBlocking() const;
  BGSObjectInstanceT<TESObjectARMO> GetCurrentShield() const;
  BGSEquipIndex
  GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
  bool IgnoreBlock() const { return (actorFlags >> 31) & 1; }
};
struct TargetingState {
  char state[0x90];
  Actor *target;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern TargetingState *BSTSingletonSDMBase_pinstanceS_57;
extern int iStaggerBlockOffset_uValue_str;
class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcAttackStagger(ActorValueOwner *,
                                             ActorValueOwner *,
                                             const BGSObjectInstance &);
};
class HitData {
public:
  char impactAndSources[0x58];
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  char damage[0xc4 - 0x68];
  unsigned uiFlags;
  bool HasFlag(unsigned i) const { return (uiFlags >> i) & 1; }
  STAGGER_MAGNITUDE CalculateStagger(Actor *, Actor *);
};
// src: PC_PDB_2019 0x140fbf8f0
STAGGER_MAGNITUDE HitData::CalculateStagger(Actor *apAggressor,
                                            Actor *apTarget) {
  STAGGER_MAGNITUDE stagger = kNone;
  if (apAggressor && apTarget && !HasFlag(14)) {
    BGSObjectInstanceT<TESObjectARMO> attackShield(
        apAggressor->IsBashing() ? apAggressor->GetCurrentShield()
                                 : BGSObjectInstanceT<TESObjectARMO>());
    stagger = CombatFormulas::CalcAttackStagger(
        apAggressor, apTarget,
        attackShield.object
            ? static_cast<const BGSObjectInstance &>(attackShield)
            : static_cast<const BGSObjectInstance &>(Weapon));
    if (stagger > kNone && apTarget->GetBlocking() &&
        !apTarget->IgnoreBlock()) {
      int resistance;
      auto shield = apTarget->GetCurrentShield();
      if (shield.object)
        resistance =
            shield.instanceData
                ? static_cast<ArmorInstanceData *>(shield.instanceData)->stagger
                : shield.object->stagger;
      else {
        auto current = apTarget->GetCurrentWeapon(
            apTarget->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()));
        BGSObjectInstanceT<TESObjectWEAP> weapon(
            current.object ? current : apTarget->GetUnarmedWeapon());
        if (weapon.object)
          resistance =
              weapon.instanceData
                  ? static_cast<WeaponInstanceData *>(weapon.instanceData)
                        ->stagger
                  : weapon.object->stagger;
        else
          resistance = 0;
      }
      if (resistance + iStaggerBlockOffset_uValue_str >= stagger)
        stagger = kNone;
    }
    if (stagger == kNone && apAggressor == TESObjectREFR_pPlayerRefr &&
        apTarget->GetBlocking() && apTarget == BSTSingletonSDMBase_pinstanceS_57->target)
      stagger = kSmall;
  }
  return stagger;
}
}   // namespace ns_HitData_CalculateStagger

// @f4 0x140fbff70
namespace ns_HitData_CollectDamage {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
class HandleManager;
class BSTSmartPointerIntrusiveRefCount;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class TBO_InstanceData;

class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

class TESBoundObject : public TESForm
{
public:
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    // Returns the form's own instance data (slot 0x2b8; name is a guess).
    virtual TBO_InstanceData* GetBaseInstanceData() const;
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData;
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCurr;
        iterator(T* apCurr) : pCurr(apCurr) {}
        T& operator*() const { return *pCurr; }
        T* operator->() const { return pCurr; }
        bool operator!=(const iterator& aRhs) const { return pCurr != aRhs.pCurr; }
        iterator& operator++() { ++pCurr; return *this; }
    };

    T* GetData() const { return (T*)data; }
    iterator begin() const { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() const { return iterator(size == 0 ? 0 : GetData() + size); }
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> DamageTypePair;   // name is a guess

struct TESObjectWEAP::InstanceData : public TBO_InstanceData
{
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    uint64_t uiUnknown90;   // meaning unknown
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    BSTArray<DamageTypePair>* pDamageTypesA;   // +0xb0
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class HitData;

// The lambda of HitData::CollectDamage; its body is compiled on its own (0x140fc2110).
struct lambda_86cde3556b99907f66e79f12c3ac3a61
{
    NiPointer<Actor>& sptarget;
    float& afDamageMult;
    HitData* pThis;
    NiPointer<Actor>& spaggressor;

    int operator()(TESForm* apDamageType, unsigned int auiValue) const;
};

class HitData
{
public:
    uint64_t uiUnknown00;   // meaning unknown (start of DamageImpactData ImpactData)
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    BSPointerHandle<Actor> hAggressor;   // +0x40
    BSPointerHandle<Actor> hTarget;      // +0x44

private:
    void CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult);
};

// src: PC_PDB_2019 0x140fbff70
void HitData::CollectDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, float afDamageMult)
{
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hTarget), sptarget);
    NiPointer<Actor> spaggressor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hAggressor), spaggressor);

    TBO_InstanceData* pInstanceData = arWeapon.spInstanceData.pPtr;
    if (!pInstanceData && arWeapon.pObject)
        pInstanceData = static_cast<TESObjectWEAP*>(arWeapon.pObject)->GetBaseInstanceData();
    if (pInstanceData)
    {
        TESObjectWEAP::InstanceData* pWeaponData = static_cast<TESObjectWEAP::InstanceData*>(pInstanceData);
        BSTArray<DamageTypePair>* pDamageTypes = pWeaponData->pDamageTypesA;
        lambda_86cde3556b99907f66e79f12c3ac3a61 kCollect = { sptarget, afDamageMult, this, spaggressor };
        if (pDamageTypes)
        {
            for (BSTArray<DamageTypePair>::iterator iter = pDamageTypes->begin(), last = pDamageTypes->end(); iter != last; ++iter)
            {
                if (!kCollect(iter->first, iter->second.i))
                    break;
            }
        }
    }
}
}   // namespace ns_HitData_CollectDamage
