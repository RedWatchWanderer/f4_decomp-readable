// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x1410aeac0
namespace ns_CombatUtilities_GetWeaponReach {
// src: PC_PDB_2019 0x1410aeac0

class TESForm {
public:
    __declspec(nothrow) virtual ~TESForm();
    volatile long refCount;
};

class TESObjectWEAP : public TESForm {
public:
    char unusedData[0xbc];
    float reach;
};

class TBO_InstanceData {
public:
    char unusedData[0x264];
    float reach;
};

class BGSObjectInstance {
public:
    TBO_InstanceData* instanceData;
    TESForm* form;

    BGSObjectInstance(const BGSObjectInstance& other);
    __declspec(nothrow) ~BGSObjectInstance()
    {
        TESForm* pForm = form;
        if (pForm && _InterlockedDecrement(&pForm->refCount) == 0) {
            delete pForm;
        }
    }
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class TESObjectREFR {
public:
    float GetScale() const;
};

class Actor : public TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;
};

class CombatFormulas {
public:
    static float CalcWeaponReach(float reach);
};

class CombatUtilities {
public:
    static float GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

float CombatUtilities::GetWeaponReach(Actor* apAttacker, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    BGSObjectInstance weapon = arWeapon.instanceData ? arWeapon : apAttacker->GetUnarmedWeapon();

    float baseReach = weapon.form ? static_cast<TESObjectWEAP*>(weapon.form)->reach
                                  : weapon.instanceData->reach;
    return CombatFormulas::CalcWeaponReach(baseReach) * apAttacker->GetScale();
}
}   // namespace ns_CombatUtilities_GetWeaponReach

// @f4 0x1410af8c0
namespace ns_CombatUtilities_CalculateProjectileSpeed {
class TESForm {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class TESObjectWEAP : public TESForm {
public:
  char weapPad[0x260 - 0x1b];
  float fSpeed;
  char weapPad2[0x2cf - 0x264];
  unsigned char eWeaponType;
};

struct RefCounted {
  virtual ~RefCounted() throw();
  mutable long refs;
};
class TBO_InstanceData : public RefCounted {
public:
  char instPad[0xc8 - 0x10];
  float fSpeed;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arOther) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *data = pInstanceData;
    if (data && !_InterlockedDecrement(&data->refs))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &arOther) throw() : BGSObjectInstance(arOther) {}
  BGSObjectInstanceT(TESForm *apObject, TBO_InstanceData *apInstanceData) throw() : BGSObjectInstance(apObject, apInstanceData) {}
};

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
};
class Actor {
public:
  char actorPad[0x58];
  ActorValueOwner actorValueOwner;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};
class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
  char avPad[0x290];
  ActorValueInfo *pProjectileSpeedValue;
};
class BGSProjectile {
public:
  char projPad[0xc0];
  unsigned int uiFlags;
  char projPad2[4];
  float fSpeed;
};
class CombatFormulas {
public:
  static float GetArrowWeaponSpeedMult(float afWeaponSpeed) throw();
};
extern const float real_3f800000;
extern const float real_7f7fffff;

class CombatUtilities {
public:
  static float CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x1410af8c0
float CombatUtilities::CalculateProjectileSpeed(Actor *apActor, BGSProjectile *apProjectile, const BGSObjectInstance &arItem) {
  float fSpeed = apProjectile->fSpeed;
  BGSObjectInstanceT<TESObjectWEAP> weapon(arItem.pObject && arItem.pObject->formType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(arItem) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
  if (weapon.pObject && static_cast<TESObjectWEAP *>(weapon.pObject)->eWeaponType == 7) {
    ActorValueInfo *pInfo = ActorValue::QInstance().pProjectileSpeedValue;
    float fSkill = apActor->actorValueOwner.GetActorValue(*pInfo);
    if (!(fSkill > 0.0f))
      fSkill = real_3f800000;
    float fWeaponSpeed = weapon.pInstanceData ? weapon.pInstanceData->fSpeed : static_cast<TESObjectWEAP *>(weapon.pObject)->fSpeed;
    fSpeed *= CombatFormulas::GetArrowWeaponSpeedMult(fWeaponSpeed * fSkill);
  }
  if ((apProjectile->uiFlags & 0x7f0000) == 0x40000 || (apProjectile->uiFlags & 0x7f0000) == 0x80000)
    fSpeed = real_7f7fffff;
  return fSpeed;
}
}   // namespace ns_CombatUtilities_CalculateProjectileSpeed

// @f4 0x1410b3290
namespace ns_CombatUtilities_CheckNavmeshLocation_CombatUtilities_2 {
// src: PC_PDB_2019 0x1410b3290
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();

    char data[48];  // src: reasoned (size only)
};

// src: PC_PDB_2019 0x1410b3290
class CombatUtilities {
public:
    static bool CheckNavmeshLocation(BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
    static bool CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius, unsigned char aucTraversalFlags);
};

bool CombatUtilities::CheckNavmeshLocation(const BSPathingLocation& arLocation, float afRadius,
                                           unsigned char aucTraversalFlags)
{
    BSPathingLocation location(arLocation);
    return CheckNavmeshLocation(location, afRadius, aucTraversalFlags);
}
}   // namespace ns_CombatUtilities_CheckNavmeshLocation_CombatUtilities_2

// @f4 0x1410b4720
namespace ns_CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3 {
class BSNavmeshInfo;

class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const NiPoint3& aLocation, const BSNavmeshInfo* apNavMesh, unsigned short ausTriangle);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);
    bool HasNavMeshData() const;
    bool ResolveNavMeshInfo();

    char data[48];
};

struct BSFastNavmeshEdgeLocation
{
    void* pNavmesh;             // 0x00
    unsigned short usTriangle;  // 0x08
    char pad0a[0x0e];
    NiPoint3 Location;          // 0x18
};

namespace CombatNavmeshUtilities
{
struct CheckNavmeshLineOfSightFilter {};

template <class Filter>
bool CheckNavmeshLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSFastNavmeshEdgeLocation& arIntersection, const Filter& arFilter);
}

const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(void* navmesh);

class CombatUtilities
{
public:
    static bool CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation);
};

// src: PC_PDB_2019 0x1410b4720
bool CombatUtilities::CheckNavmeshLineOfSight(BSPathingLocation& arStartLocation, const NiPoint3& arEndLocation)
{
    BSPathingLocation location;
    bool result = false;
    if (arStartLocation.ResolveNavMeshInfo() && arStartLocation.HasNavMeshData())
    {
        BSFastNavmeshEdgeLocation intersection;
        CombatNavmeshUtilities::CheckNavmeshLineOfSightFilter filter;
        result = CombatNavmeshUtilities::CheckNavmeshLineOfSight(arStartLocation, arEndLocation, intersection, filter);
        location = BSPathingLocation(intersection.Location, BSNavmesh_QNavmeshInfo(intersection.pNavmesh), intersection.usTriangle);
    }
    else
    {
        location = arStartLocation;
    }
    return result;
}
}   // namespace ns_CombatUtilities_CheckNavmeshLineOfSight_BSPathingLocation_NiPoint3

// @f4 0x1410b7f70
namespace ns_CombatUtilities_CalculateItemDPS {
class TESForm {
public:
  enum ENUM_FORM_ID { kFormMax = 0x7fffffff };
  char header[0x1a];
  unsigned char cFormType;
  ENUM_FORM_ID GetFormType() const {
    return static_cast<ENUM_FORM_ID>(cFormType);
  }
};
class TESAmmo : public TESForm {};
class Actor : public TESForm {};
class TESObjectREFR;

class BSIntrusiveRefCounted {
public:
  volatile long uiRefCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *p = pointer;
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
  operator T *() const { return pointer; }
};

class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x58];
    TESAmmo *pAmmo;
  };
  char pad1b[0xd0 - 0x1b];
  class MagicItem *pFormEnchanting;
  char padd8[0x198 - 0xd8];
  InstanceData weaponData;
  char pad208[0x2cf - 0x208];
  unsigned char eType;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData)
      : BGSObjectInstance(apObject, apInstanceData) {}
  T *GetObject() const { return static_cast<T *>(pObject); }
};

extern float CombatFormulas_CalcWeaponDamagePerSecond(TESForm *apActorForm, TESForm *apTargetForm,
                           const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                           const TESAmmo *apAmmo);

struct MagicItemMethods {
  const void *m000[105];
  int (*GetCastingType)(const void *);
  const void *m106[14];
  float (*GetChargeTime)(const void *);
};
class MagicItem : public TESForm {
public:
  int GetCastingType() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetCastingType(this);
  }
  float GetChargeTime() const {
    return (*reinterpret_cast<const MagicItemMethods *const *>(this))
        ->GetChargeTime(this);
  }
};

class TESShout : public TESForm {
public:
  struct Variation {
    void *pWord;
    MagicItem *pSpell;
    float fRecoveryTime;
  };
  char pad1b[0x68 - 0x1b];
  Variation Variations[3];
};
extern int TESShout_GetHighestVariation(const TESShout *self);

struct EffectItem;
class MagicItemTraversalFunctor {
public:
  virtual ~MagicItemTraversalFunctor() {}
  virtual int operator()(EffectItem *) = 0;
  union Result {
    float damage;
    void *object;
  } result;
  MagicItemTraversalFunctor() : result() {}
};
class HealthDamageFunctor : public MagicItemTraversalFunctor {
public:
  virtual int operator()(EffectItem *);
  TESObjectREFR *pCaster;
  TESObjectREFR *pTarget;
  HealthDamageFunctor(TESObjectREFR *caster = 0, TESObjectREFR *target = 0)
      : pCaster(caster), pTarget(target) {}
};
extern void MagicItem_Traverse(const MagicItem *self,
                          MagicItemTraversalFunctor &arFunctor);

class CombatUtilities {
public:
  static float CalculateItemDPS(Actor *apAttacker,
                                const BGSObjectInstance &arItem,
                                TESForm *apSecondaryItem, Actor *apTarget);
};

// src: PC_PDB_2019 0x1410b7f70
float CombatUtilities::CalculateItemDPS(Actor *apAttacker,
                                        const BGSObjectInstance &arItem,
                                        TESForm *apSecondaryItem,
                                        Actor *apTarget) {
  float fDPS = 0.0f;
  TESForm *pItem = arItem.pObject;
  if (!pItem)
    return CombatFormulas_CalcWeaponDamagePerSecond(apAttacker, apTarget,
                         BGSObjectInstanceT<TESObjectWEAP>(0, 0), 0);
  MagicItem *pMagicItem = 0;
  switch (pItem->GetFormType()) {
  case 0x18:
  case 0x19:
  case 0x1a:
    pMagicItem = static_cast<MagicItem *>(pItem);
    break;
  case 0x2b: {
    BGSObjectInstanceT<TESObjectWEAP> weapon(
        static_cast<TESObjectWEAP *>(pItem), arItem.spInstanceData);
    TESObjectWEAP *pWeapon = weapon.GetObject();
    if (!apSecondaryItem && (pWeapon->eType == 7 || pWeapon->eType == 9))
      apSecondaryItem =
          weapon.spInstanceData
              ? static_cast<TESObjectWEAP::InstanceData *>(
                    weapon.spInstanceData.pointer)
                    ->pAmmo
              : pWeapon->weaponData.pAmmo;
    if (pWeapon->eType == 8) {
      pMagicItem = pWeapon->pFormEnchanting;
    } else {
      TESAmmo *pAmmo =
          apSecondaryItem && apSecondaryItem->cFormType == 0x2c
              ? static_cast<TESAmmo *>(apSecondaryItem)
              : 0;
      fDPS = CombatFormulas_CalcWeaponDamagePerSecond(apAttacker, apTarget, weapon, pAmmo);
    }
    break;
  }
  case 0x7b: {
    TESShout *pShout = static_cast<TESShout *>(pItem);
    pMagicItem = pShout->Variations[TESShout_GetHighestVariation(pShout)].pSpell;
    break;
  }
  }
  if (pMagicItem) {
    HealthDamageFunctor functor(reinterpret_cast<TESObjectREFR *>(apAttacker));
    MagicItem_Traverse(pMagicItem, functor);
    if (functor.result.damage > 0.0f) {
      fDPS = functor.result.damage;
      if (pMagicItem->GetCastingType() == 1)
        fDPS /= pMagicItem->GetChargeTime() + 1.0f;
    }
  }
  return fDPS;
}
}   // namespace ns_CombatUtilities_CalculateItemDPS

// @f4 0x1410bc5b0
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo_void(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_operator_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (BSPathingLocation_ResolveNavMeshInfo_void(*name) && BSPathingLocation_HasNavMeshData(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_2(*name, table, &result, context);
        const char* text = BSNavmesh_QNavmeshInfo(result.data);
        BSPathingLocation_operator_assign(out, BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&result.source, text, result.count));
        return found;
    }
    BSPathingLocation_operator_assign(out, *name);
    return false;
}
}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities

// @f4 0x1410bc760
namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_3 {
// The engine's reference-counted fixed string. The shared headers do not define it yet, so this
// stand-in carries the size the original's temporary occupies; its contents are opaque.
class BSFixedString;

void BSPathingLocation_dtor(BSFixedString* str);

class BSFixedString {
public:
    ~BSFixedString() { BSPathingLocation_dtor(this); }

    void* data;
    uint8_t unk_08[0x30];
};

// True when the name is well formed enough to look up.
bool BSPathingLocation_ResolveNavMeshInfo_void(const BSFixedString& name);
bool BSPathingLocation_HasNavMeshData(const BSFixedString& name);
// Resolves the name through the table; writes the lookup record and reports success.
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4(const BSFixedString& name, void* table, void* result, void* context);
// Text behind a stored string handle.
const char* BSNavmesh_QNavmeshInfo(void* data);
// Builds the display string for one lookup record.
BSFixedString BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(const void* source, const char* text, uint16_t index);
// Assigns one fixed string to another.
void BSPathingLocation_operator_assign(BSFixedString* dest, const BSFixedString& source);

// CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_3
bool CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_3(BSFixedString* name, void* table, BSFixedString* out, void* context)
{
    if (BSPathingLocation_ResolveNavMeshInfo_void(*name) && BSPathingLocation_HasNavMeshData(*name)) {
        struct LookupResult {
            void* data;
            uint16_t count;
            uint8_t pad[0x0E];
            void* source;
            uint8_t tail[0x08];
        } result;

        bool found = CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_4(*name, table, &result, context);
        const char* text = BSNavmesh_QNavmeshInfo(result.data);
        BSPathingLocation_operator_assign(out, BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&result.source, text, result.count));
        return found;
    }
    BSPathingLocation_operator_assign(out, *name);
    return false;
}

}   // namespace ns_CombatNavmeshUtilities_CheckNavmeshLineOfSight_CombatUtilities_3

// @f4 0x1410bd660
namespace ns_StaticAvoidNodeManager_ForEachAvoidNode_lambda_5d91e673 {
// StaticAvoidNodeManager::ForEachAvoidNode<<lambda_5d91e673d4412315e1...> >
// src: PC_PDB_2019 0x1410bd660
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

struct Lambda { void* pCapture; };

template <class F> struct MapVisitor
{
    BSContainer::ForEachResult* peResult;
    F* pFunctor;
};

class AvoidNodeMap
{
public:
    unsigned int size() const { return uiSize - uiFree; }
    void BSTScatterTableBase_ForEachImpl_lambda_89419d57(MapVisitor<Lambda>& arVisitor); // BSTScatterTableBase<...StaticAvoidNodeArray*...>::ForEach
    unsigned int pad00;
    unsigned int uiSize;   // +0x04
    unsigned int uiFree;   // +0x08
    char pad0c[0x1c];
};

class StaticAvoidNodeManager
{
public:
    char pad00[0x20];
    AvoidNodeMap kAvoidNodes; // +0x20
    BSSpinLock kLock;                   // +0x48
    template <class F> BSContainer::ForEachResult ForEachAvoidNode(F& aFunctor);
};

template <class F> BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode(F& aFunctor)
{
    BSContainer::ForEachResult eresult = BSContainer::kContinue;
    if (kAvoidNodes.size())
    {
        BSAutoLock<BSSpinLock> kLocker(kLock);
        MapVisitor<F> kVisitor = { &eresult, &aFunctor };
        kAvoidNodes.BSTScatterTableBase_ForEachImpl_lambda_89419d57(kVisitor);
    }
    return eresult;
}

template BSContainer::ForEachResult StaticAvoidNodeManager::ForEachAvoidNode<Lambda>(Lambda&);
}   // namespace ns_StaticAvoidNodeManager_ForEachAvoidNode_lambda_5d91e673

// @f4 0x1410bd7e0
namespace ns_AIProcess_ForEachEquippedItem_lambda_287b762c {
// AIProcess_ForEachEquippedItem_lambda_287b762c: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_287b762c(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_287b762c(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_287b762c

// @f4 0x1410bd870
namespace ns_AIProcess_ForEachEquippedItem_lambda_3a5c52fb {
// AIProcess_ForEachEquippedItem_lambda_3a5c52fb: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_3a5c52fb(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_3a5c52fb(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_3a5c52fb

// @f4 0x1410bd900
namespace ns_AIProcess_ForEachEquippedItem_lambda_584bb344 {
// AIProcess_ForEachEquippedItem_lambda_584bb344: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_584bb344(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_584bb344(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_584bb344

// @f4 0x1410bd990
namespace ns_AIProcess_ForEachEquippedItem_lambda_7b4684cb {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown_Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        int iValue = static_cast<const Unknown_Form*>(arItem.pObject)->cData2CF;
        bool bFound = false;
        if (iValue >= -1 && iValue <= 6)
            bFound = true;
        *rpbFound = bFound;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bd990
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_7b4684cb

// @f4 0x1410bda90
namespace ns_AIProcess_ForEachEquippedItem_lambda_a25b16e5 {
// AIProcess_ForEachEquippedItem_lambda_a25b16e5: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_a25b16e5(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_a25b16e5(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a25b16e5

// @f4 0x1410bdbb0
namespace ns_AIProcess_ForEachEquippedItem_lambda_a35ff238 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }
        T* pEntry;
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T& rElement : *this) {
            eResult = arFunctor(rElement);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

class TESForm {
public:
    uint8_t auiData00[0x1A];
    uint8_t ucFormType;  // +0x1A
};

class Unknown_Form : public TESForm {
public:
    uint8_t auiData1B[0x2CF - 0x1B];
    int8_t cData2CF;  // +0x2CF
};

class EquippedItem {
public:
    TESForm* pObject;
    uint8_t auiData08[0x18];
    void* pData;  // +0x20
};

struct Unknown_Lambda {
    BSContainer::ForEachResult operator()(const EquippedItem& arItem) const
    {
        bool*& rpbFound = *ppbFound;
        uint8_t ucValue = static_cast<const Unknown_Form*>(arItem.pObject)->cData2CF;
        *rpbFound = ucValue >= 7 && ucValue <= 9;
        return *rpbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool** ppbFound;
};

class AIProcess {
public:
    BSSpinLock* AIProcess_GetEquippedItemArrayLock() const;
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* AIProcess_GetEquippedItemArray() const;

    template <class F>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const F& arFunctor) const;
};

// src: PC_PDB_2019 0x1410bdbb0
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<Unknown_Lambda>(unsigned char aeFormType, const Unknown_Lambda& arFunctor) const
{
    BSAutoLock<BSSpinLock> kAutoLock(AIProcess_GetEquippedItemArrayLock());
    BSTArray<EquippedItem, BSTArrayHeapAllocator>* pArray = AIProcess_GetEquippedItemArray();
    if (pArray) {
        return pArray->ForEach([&](EquippedItem& arItem) -> BSContainer::ForEachResult {
            return arItem.pObject->ucFormType == aeFormType ? arFunctor(arItem) : BSContainer::kContinue;
        });
    }
    return BSContainer::kContinue;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_a35ff238

// @f4 0x1410bdcb0
namespace ns_AIProcess_ForEachEquippedItem_lambda_dc037346 {
// AIProcess_ForEachEquippedItem_lambda_dc037346: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346 and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_lambda_dc037346(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_lambda_dc037346(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_lambda_dc037346

// @f4 0x1410bddd0
namespace ns_AIProcess_ForEachEquippedItem_CheckMagicFunctor {
// AIProcess_ForEachEquippedItem_CheckMagicFunctor: under the owner's spin lock, hands the owner's container and the visitor to BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor and
// returns its result; 1 when there is no container. The owner, the container and the visitor are
// private stand-ins; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock* lock) : lock(lock)
    {
        if (lock)
            BSSpinLock_Lock(lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

class Owner;
class Container;

class Visitor;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(Owner* owner);
Container* AIProcess_GetEquippedItemArray(Owner* owner);
uint32_t BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(Container* container, Visitor& visitor);

uint32_t AIProcess_ForEachEquippedItem_CheckMagicFunctor(Owner* owner, Visitor& visitor)
{
    AutoLock guard(AIProcess_GetEquippedItemArrayLock(owner));
    Container* container = AIProcess_GetEquippedItemArray(owner);
    uint32_t result;
    if (container)
    {
        result = BSTArray_EquippedItem_BSTArrayHeapAllocator_ForEach_CheckMagicFunctor(container, visitor);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_ForEachEquippedItem_CheckMagicFunctor

// @f4 0x142abb430
namespace ns_init_bDebugCombatLOS {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace ns_init_bDebugCombatLOS

// @f4 0x142abb490
namespace ns_init_bDebugCombatProjectileLOS {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace ns_init_bDebugCombatProjectileLOS

// @f4 0x142abb4f0
namespace ns_init_bDebugCombatTextColorDark {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace ns_init_bDebugCombatTextColorDark

// @f4 0x142abb570
namespace ns_init_fDebugCombatProjectileLOSTime {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace ns_init_fDebugCombatProjectileLOSTime

// @f4 0x142abb700
namespace ns_init_fMountedAttackRangeMultiplier {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace ns_init_fMountedAttackRangeMultiplier

// @f4 0x142beb0f0
namespace ns_atexit_bDebugCombatLOS {
// src: PC_PDB_2019 0x142abb430: bDebugCombatLOS. One definition, two functions: its dynamic initializer 0x142abb430 and its atexit
// destructor 0x142beb0f0.
SettingT<INISettingCollection> bDebugCombatLOS("bDebugCombatLOS:Combat", false);
}   // namespace ns_atexit_bDebugCombatLOS

// @f4 0x142beb130
namespace ns_atexit_bDebugCombatProjectileLOS {
// src: PC_PDB_2019 0x142abb490: bDebugCombatProjectileLOS. One definition, two functions: its dynamic initializer 0x142abb490 and its atexit
// destructor 0x142beb130.
SettingT<INISettingCollection> bDebugCombatProjectileLOS("bDebugCombatProjectileLOS:Combat", false);
}   // namespace ns_atexit_bDebugCombatProjectileLOS

// @f4 0x142beb170
namespace ns_atexit_bDebugCombatTextColorDark {
// src: PC_PDB_2019 0x142abb4f0: bDebugCombatTextColorDark. One definition, two functions: its dynamic initializer 0x142abb4f0 and its atexit
// destructor 0x142beb170.
SettingT<INISettingCollection> bDebugCombatTextColorDark("bDebugCombatTextColorDark:Combat", false);
}   // namespace ns_atexit_bDebugCombatTextColorDark

// @f4 0x142beb1b0
namespace ns_atexit_fDebugCombatProjectileLOSTime {
// src: PC_PDB_2019 0x142abb570: fDebugCombatProjectileLOSTime. One definition, two functions: its dynamic initializer 0x142abb570 and its atexit
// destructor 0x142beb1b0.
SettingT<INISettingCollection> fDebugCombatProjectileLOSTime("fDebugCombatProjectileLOSTime:Combat", 5.0f);
}   // namespace ns_atexit_fDebugCombatProjectileLOSTime

// @f4 0x142beb1f0
namespace ns_atexit_fDebugCombatTextSize {
// src: PC_PDB_2019 0x142abb5e0: fDebugCombatTextSize. One definition, two functions: its dynamic initializer 0x142abb5e0 and its atexit
// destructor 0x142beb1f0.
SettingT<INISettingCollection> fDebugCombatTextSize("fDebugCombatTextSize:Combat", 0.5f);
}   // namespace ns_atexit_fDebugCombatTextSize

// @f4 0x142beb230
namespace ns_atexit_fLowPerfCombatantVoiceDistance {
// src: PC_PDB_2019 0x142abb650: fLowPerfCombatantVoiceDistance. One definition, two functions: its dynamic initializer 0x142abb650 and its atexit
// destructor 0x142beb230.
SettingT<INISettingCollection> fLowPerfCombatantVoiceDistance("fLowPerfCombatantVoiceDistance", 1000.0f);
}   // namespace ns_atexit_fLowPerfCombatantVoiceDistance

// @f4 0x142beb270
namespace ns_atexit_fMountedAttackRangeMultiplier {
// src: PC_PDB_2019 0x142abb700: fMountedAttackRangeMultiplier. One definition, two functions: its dynamic initializer 0x142abb700 and its atexit
// destructor 0x142beb270.
SettingT<INISettingCollection> fMountedAttackRangeMultiplier("fMountedAttackRangeMultiplier:Combat", 1.1f);
}   // namespace ns_atexit_fMountedAttackRangeMultiplier
