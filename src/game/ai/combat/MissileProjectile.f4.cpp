// Functions of game/ai/combat/MissileProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "NiPoint3A.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"
#include "Setting.h"

// @f4 0x140fc3220
namespace ns_MissileProjectile_ctor_ProjectileLaunchData {
struct ObjectRefHandle {
  unsigned int value;
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
public:
  char projectileState[0x9c];
  ObjectRefHandle hDesiredTarget;
  char remainingState[0xc0];

public:
  Projectile(const ProjectileLaunchData &);
};

struct __declspec(align(16)) NiMatrix3 {
  float rows[3][4];
  NiMatrix3();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiMatrix3 NiMatrix3_IDENTITY;
inline NiMatrix3::NiMatrix3() {
  _mm_store_ps(rows[0], _mm_load_ps(NiMatrix3_IDENTITY.rows[0]));
  _mm_store_ps(rows[1], _mm_load_ps(NiMatrix3_IDENTITY.rows[1]));
  _mm_store_ps(rows[2], _mm_load_ps(NiMatrix3_IDENTITY.rows[2]));
}
extern const NiPoint3 NiPoint3_ZERO;
class BGSProjectile {
  char formState[0xc0];

public:
  unsigned int flags;
  bool GetFlag(unsigned int bit) const { return (flags >> bit) & 1; }
};
class Actor : public TESObjectREFR {
  char actorState[0x270];

public:
  ObjectRefHandle hCurrentCombatTarget;
};
class ProjectileLaunchData {
public:
  char originAndAngles[24];
  BGSProjectile *pProjectileBase;
  TESObjectREFR *pShooter;
  char sourceState[48];
  TESObjectREFR *pDesiredTarget;
};
struct TargetingSystem {
  char targetingState[0xc68];
  ObjectRefHandle hTarget;
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern TargetingSystem *pPlayer_2;
extern BGSProjectile *Projectile_GetProjectileBase(Projectile const *self);
extern bool Actor_IsInActiveCombat(Actor const *self);

template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
class bhkNPCollisionObject;
class MissileProjectile : public Projectile {
  NiMatrix3 DismemberedLimbRotation;
  NiPoint3 DismemberedLimbOffset;
  NiPointer<bhkNPCollisionObject> spModelCollision;
  unsigned int eImpactResult;
  bool bWaitingToInitialize3D, bDeferProcessImpale;

public:
  MissileProjectile(const ProjectileLaunchData &);
  virtual ~MissileProjectile();
};

// src: PC_PDB_2019 0x140fc3220
MissileProjectile::MissileProjectile(const ProjectileLaunchData &arLaunchData)
    : Projectile(arLaunchData), DismemberedLimbOffset(NiPoint3_ZERO),
      spModelCollision(), bWaitingToInitialize3D(false),
      bDeferProcessImpale(false) {
  cFormType = 0x42;
  eImpactResult =
      arLaunchData.pProjectileBase && arLaunchData.pProjectileBase->GetFlag(6)
          ? 2
          : 0;
  if (!arLaunchData.pDesiredTarget && arLaunchData.pShooter &&
      Projectile_GetProjectileBase(this)->GetFlag(13)) {
    Actor *actor = arLaunchData.pShooter->cFormType == 0x41
                       ? static_cast<Actor *>(arLaunchData.pShooter)
                       : 0;
    ObjectRefHandle target;
    if (arLaunchData.pShooter == TESObjectREFR_pPlayerRefr)
      target = pPlayer_2->hTarget;
    else if (actor && Actor_IsInActiveCombat(actor))
      target = actor->hCurrentCombatTarget;
    else
      return;
    hDesiredTarget = target;
  }
}
}   // namespace ns_MissileProjectile_ctor_ProjectileLaunchData

// @f4 0x140fc4410
namespace ns_MissileProjectile_AddImpact {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern SettingT<GameSettingCollection> fMissileIgnoreNearCollisionDist;

template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspSmartPointer);
};

ObjectRefHandle* TESObjectREFR_GetHandle(TESObjectREFR* refr, ObjectRefHandle* handle);

class CFilter
{
public:
    unsigned int uiFilterInfo;
};

struct hknpBodyId
{
    unsigned int serialAndIndex;
};

class bhkNPCollisionObject;
class BGSMaterialType;
class NiNode;

class BGSProjectileData
{
public:
    unsigned int iFlags;
};

class BGSProjectile
{
public:
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};

enum ImpactResult
{
    IMPACT_NONE,
    IMPACT_DESTROY,
    IMPACT_BOUNCE,
    IMPACT_IMPALE,
    IMPACT_STICK
};

template<class T> class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apElement) : pElement(apElement) {}
    T& operator*() const { return *pElement; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pElement != arOther.pElement; }
    void operator++() { ++pElement; }

    T* pElement;
};

template<class T, class A> BSTArrayIterator<T> begin(BSTArray<T, A>& arArray)
{
    T* pFirst = 0;
    if (arArray.size)
        pFirst = static_cast<T*>(arArray.data);
    return BSTArrayIterator<T>(pFirst);
}

template<class T, class A> BSTArrayIterator<T> end(BSTArray<T, A>& arArray)
{
    T* pLast;
    if (!arArray.size)
        pLast = 0;
    else
        pLast = static_cast<T*>(arArray.data) + arArray.size;
    return BSTArrayIterator<T>(pLast);
}

class Projectile : public TESObjectREFR
{
public:
    struct ImpactCreation
    {
        NiPoint3A ContactPoint;
        NiPoint3A ContactNormal;
        TESObjectREFR* pCollidee;
        CFilter CollisionFilter;
        hknpBodyId CollisionBodyId;
        unsigned int iCollisionShapeKey;
        bool bSpellCast;
        bool bBackface;
        bool bTrigger;
    };

    struct ImpactData
    {
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        unsigned int hImpactDecalQuery[2];
        ObjectRefHandle hCollidee;
        NiPointer<bhkNPCollisionObject> spColObj;
        BGSMaterialType* pMaterialType;
        int eDamageLimb;
        int eCollisionLayer;
        NiPointer<NiNode> spClosestBone;
        ImpactResult eResultOverride;
        float fDecalSize;
        unsigned int iCollisionShapeKey;
        short sTargetWorldObjectCount;
        short sTargetWorldObjectIndex;
        bool bProcessed;
        bool bSpellCast;
        bool bEffectSpawned;
        bool bBackface;
    };

    BGSProjectile* GetProjectileBase() const;

protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);
    static bool IsValidImpact(TESObjectREFR* apCollidee, CFilter aFilter, Projectile* apProjectile, hknpBodyId aBodyId);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;   // 0x110
    unsigned char pad_0128[0x1ac - 0x128];
    ObjectRefHandle hDesiredTarget;   // 0x1ac
    unsigned char pad_01b0[0x254 - 0x1b0];
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    unsigned __int64 uiFlags;   // 0x260
    unsigned char pad_0268[0x270 - 0x268];
};

class MissileProjectile : public Projectile
{
protected:
    virtual unsigned int AddImpact(const ImpactCreation& arCData);

public:
    unsigned char pad_0270[0x2b8 - 0x270];
    ImpactResult eImpactResult;   // 0x2b8
    bool bWaitingToInitialize3D;   // 0x2bc
    bool bDeferProcessImpale;   // 0x2bd
};

// src: reasoned (the game inlines a form-type cast helper here; its real name is unknown)
inline TESObjectREFR* AsActor(TESObjectREFR* apRefr)
{
    return apRefr->cFormType == 0x41 ? apRefr : 0;
}

// src: PC_PDB_2019 0x140fc4410
unsigned int MissileProjectile::AddImpact(const ImpactCreation& arCData)
{
    unsigned int uiIndex = (unsigned int)-1;
    ObjectRefHandle hactorResult;
    ObjectRefHandle himpactActor = (arCData.pCollidee && AsActor(arCData.pCollidee))
        ? ObjectRefHandle(*TESObjectREFR_GetHandle(AsActor(arCData.pCollidee), &hactorResult))
        : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);
    ObjectRefHandle hrefrResult;
    ObjectRefHandle himpactRefr = arCData.pCollidee
        ? ObjectRefHandle(*TESObjectREFR_GetHandle(arCData.pCollidee, &hrefrResult))
        : ObjectRefHandle(BSUntypedPointerHandle_21_5_hNull);

    bool bvalidImpact = true;
    auto IsNewImpact = [&](const ImpactData& arImpact) -> bool {
        bvalidImpact = !((himpactActor.iBits != BSUntypedPointerHandle_21_5_hNull.iBits && himpactActor.iBits == arImpact.hCollidee.iBits)
            || (arCData.pCollidee && himpactRefr.iBits == arImpact.hCollidee.iBits
                && arImpact.iCollisionShapeKey == arCData.iCollisionShapeKey));
        return bvalidImpact;
    };
    for (ImpactData& rImpact : ImpactsA) {
        if (!IsNewImpact(rImpact))
            break;
    }
    const bool bignoreNearCollision =  // name is a guess
        (uiFlags & 0x20000000000) != 0;
    if (bvalidImpact
        && !(bignoreNearCollision && hDesiredTarget.iBits != BSUntypedPointerHandle_21_5_hNull.iBits
            && hDesiredTarget.iBits != himpactRefr.iBits && fMissileIgnoreNearCollisionDist.uValue.f > fDistanceMoved)
        && IsValidImpact(arCData.pCollidee, arCData.CollisionFilter, this, arCData.CollisionBodyId)) {
        uiIndex = Projectile::AddImpact(arCData);
        if (uiIndex != (unsigned int)-1) {
            ImpactResult eresultOverride;
            if (eImpactResult == IMPACT_IMPALE && ImpactsA.size
                && static_cast<ImpactData*>(ImpactsA.data)[0].bProcessed) {
                eImpactResult = IMPACT_STICK;
            } else if (!(eresultOverride = static_cast<ImpactData*>(ImpactsA.data)[uiIndex].eResultOverride)) {
                eImpactResult = IMPACT_DESTROY;
                const bool bcanBePickedUp = (GetProjectileBase()->Data.iFlags & 0x100) != 0;
                if (bcanBePickedUp) {
                    NiPointer<TESObjectREFR> spinitialHitRefr;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                        static_cast<ImpactData*>(ImpactsA.data)[0].hCollidee, spinitialHitRefr);
                    eImpactResult = (spinitialHitRefr && AsActor(spinitialHitRefr)) ? IMPACT_IMPALE : IMPACT_STICK;
                } else {
                    const bool bdisableAimCorrection = (GetProjectileBase()->Data.iFlags & 0x40) != 0;
                    if (bdisableAimCorrection)
                        eImpactResult = IMPACT_BOUNCE;
                }
            } else {
                eImpactResult = eresultOverride;
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_MissileProjectile_AddImpact

// @f4 0x140fc4930
namespace ns_MissileProjectile_MakeClutter {
class NiAVObject;
class bhkWorld;
class hknpBSWorld;
class bhkNPCollisionObject;

class CFilter
{
public:
    CFilter() : m_uiFilter(0) {}

    void SetLayer(uint32_t auiLayer)
    {
        m_uiFilter = (m_uiFilter & 0xffffff80u) | (auiLayer & 0x7fu);
    }

    void SetSystemGroup(uint32_t auiGroup)
    {
        m_uiFilter = (m_uiFilter & 0x0000ffffu) | (auiGroup << 16);
    }

    uint32_t m_uiFilter;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkCollisionFilter
{
    uint32_t GetNewSystemGroup()
    {
        m_uiNextGroup = (m_uiNextGroup + 1) & 0xffff;
        if (m_uiNextGroup == 0)
        {
            m_uiNextGroup = 10;
        }
        return m_uiNextGroup;
    }

    uint64_t m_vtable;
    uint64_t m_field08;
    uint64_t m_field10;
    uint32_t m_field18;
    uint32_t m_uiNextGroup;
};

extern "C"
{
    extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
    extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

    hknpBSWorld* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* apColObj);
    void hknpBSWorld_markForWrite(hknpBSWorld* apWorld);
    void hknpBSWorld_unmarkForWrite(hknpBSWorld* apWorld);
    void hknpBSWorld_unmarkForRead(hknpBSWorld* apWorld);
}

struct BSWorldWriteLockGuard
{
    hknpBSWorld* m_pWorld;
    int32_t m_iMode;

    explicit BSWorldWriteLockGuard(hknpBSWorld* apWorld)
        : m_pWorld(apWorld)
        , m_iMode(1)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (m_pWorld)
            {
                hknpBSWorld_markForWrite(m_pWorld);
            }
        }
        else
        {
            m_pWorld = 0;
            m_iMode = 2;
        }
    }

    ~BSWorldWriteLockGuard()
    {
        if (m_pWorld)
        {
            if (m_iMode == 0)
            {
                hknpBSWorld_unmarkForRead(m_pWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(m_pWorld);
            }
        }
    }
};

class bhkNPCollisionObject
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44();
    virtual void RemoveFromWorld(bhkWorld* apWorld);
    virtual void AddToWorld(bhkWorld* apWorld);
    virtual void v47();
    virtual void SetCollisionFilterInfo(CFilter aFilter);

    CFilter GetCollisionFilterInfo() const;
};

class TESObjectREFR
{
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003();
    virtual void v004(); virtual void v005(); virtual void v006(); virtual void v007();
    virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015();
    virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027();
    virtual void v028(); virtual void v029(); virtual void v030(); virtual void v031();
    virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043();
    virtual void v044(); virtual void v045(); virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051();
    virtual void v052(); virtual void v053(); virtual void v054(); virtual void v055();
    virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063();
    virtual void v064(); virtual void v065(); virtual void v066(); virtual void v067();
    virtual void v068(); virtual void v069(); virtual void v070(); virtual void v071();
    virtual void v072(); virtual void v073(); virtual void v074(); virtual void v075();
    virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083();
    virtual void v084(); virtual void v085(); virtual void v086(); virtual void v087();
    virtual void v088(); virtual void v089(); virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093(); virtual void v094(); virtual void v095();
    virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103();
    virtual void v104(); virtual void v105(); virtual void v106(); virtual void v107();
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111();
    virtual void v112(); virtual void v113(); virtual void v114(); virtual void v115();
    virtual void v116(); virtual void v117(); virtual void v118(); virtual void v119();
    virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123();
    virtual void v124(); virtual void v125(); virtual void v126(); virtual void v127();
    virtual void v128(); virtual void v129(); virtual void v130(); virtual void v131();
    virtual void v132(); virtual void v133(); virtual void v134(); virtual void v135();
    virtual void v136(); virtual void v137(); virtual void v138(); virtual void v139();
    virtual NiAVObject* Get3D();

    uint64_t m_form08, m_form10, m_form18, m_form20, m_form28, m_form30, m_form38;
    uint64_t m_form40, m_form48, m_form50, m_form58, m_form60, m_form68, m_form70, m_form78;
    uint64_t m_form80, m_form88, m_form90, m_form98, m_formA0, m_formA8, m_formB0;
    TESObjectCELL* m_pParentCell;
};

class Projectile : public TESObjectREFR
{
};

class MissileProjectile : public Projectile
{
protected:
    void MakeClutter(bhkNPCollisionObject* apColObj);
};

// src: PC_PDB_2019 0x140fc4930
void MissileProjectile::MakeClutter(bhkNPCollisionObject* apColObj)
{
    if (!apColObj)
    {
        apColObj = bhkUtilFunctions::FindFirstCollisionObject(Get3D());
    }

    bhkWorld* pWorld = m_pParentCell ? m_pParentCell->GetHavokWorld() : 0;
    if (apColObj && pWorld)
    {
        apColObj->RemoveFromWorld(pWorld);
        CFilter filter = apColObj->GetCollisionFilterInfo();
        filter.SetLayer(4);
        filter.SetSystemGroup(BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->GetNewSystemGroup());

        BSWorldWriteLockGuard lock(bhkNPCollisionObject_AccessWorld(apColObj));
        apColObj->SetCollisionFilterInfo(filter);
        apColObj->AddToWorld(pWorld);
    }
}
}   // namespace ns_MissileProjectile_MakeClutter
