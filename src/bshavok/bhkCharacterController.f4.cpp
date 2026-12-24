// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stddef.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x141d96170
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("s_memoryRouter")
namespace ns_bhkCharacterControllerCinfo_ctor {
#define s_memoryRouter hkMemoryRouter_s_memoryRouter
#define g_vectorfConstants g_vectorfConstants_2
#undef s_memoryRouter
#undef g_vectorfConstants

class NiAVObject;
class bhkWorld;
template <class T> class NiPointer
{
  public:
    __forceinline NiPointer() : m_pObject(0)
    {
    }
    ~NiPointer();
    T *m_pObject;
};
class CFilter
{
  public:
    __forceinline CFilter() : uiFilter(0)
    {
    }
    unsigned int uiFilter;
};
enum MEM_CONTEXT : int
{
};
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;
// Temporarily direct allocations to the selected thread memory category.
class AutoMemContext
{
  public:
    __forceinline AutoMemContext(MEM_CONTEXT context) : iOldMemContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    __forceinline ~AutoMemContext()
    {
        etMemContextS_2 = iOldMemContext;
    }
    MEM_CONTEXT iOldMemContext;
};
class hknpCharacterState : public hkReferencedObject
{
  public:
    enum hknpCharacterStateType : int
    {
    };
    __forceinline hknpCharacterState()
    {
    }
    virtual ~hknpCharacterState();
};
class bhkCharacterState : public hknpCharacterState
{
  public:
    __forceinline bhkCharacterState()
    {
    }
    virtual ~bhkCharacterState();
};
class bhkCharacterStateOnGround : public bhkCharacterState
{
  public:
    bhkCharacterStateOnGround();
    virtual ~bhkCharacterStateOnGround();
    bool bKillVelocityOnLaunch;
};
class bhkCharacterStateInAir : public bhkCharacterState
{
  public:
    bhkCharacterStateInAir();
    virtual ~bhkCharacterStateInAir();
    float fMaxVelocityDelta;
};
class bhkCharacterStateJumping : public bhkCharacterState
{
  public:
    bhkCharacterStateJumping();
    virtual ~bhkCharacterStateJumping();
};
class bhkCharacterStateSwimming : public bhkCharacterState
{
  public:
    bhkCharacterStateSwimming();
    virtual ~bhkCharacterStateSwimming();
};
class bhkCharacterStateFloating : public bhkCharacterState
{
  public:
    bhkCharacterStateFloating();
    virtual ~bhkCharacterStateFloating();
};
class bhkCharacterStateClimbing : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateClimbing()
    {
    }
    virtual ~bhkCharacterStateClimbing();
};
class bhkCharacterStateFlying : public bhkCharacterState
{
  public:
    __forceinline bhkCharacterStateFlying()
    {
    }
    virtual ~bhkCharacterStateFlying();
};
class hknpCharacterStateManager : public hkReferencedObject
{
  public:
    hknpCharacterStateManager();
    virtual ~hknpCharacterStateManager();
    void registerState(hknpCharacterState *, hknpCharacterState::hknpCharacterStateType);
    hknpCharacterState *m_states[11];
};
// Only the inherited reference interface is needed for shape pointers here.
class hknpShape : public hkReferencedObject
{
};
class hknpCollisionFilter : public hkReferencedObject
{
  public:
    enum Type : int
    {
    };
    hkEnum<Type, unsigned char> m_type;
};
template <class T> struct BSTSingletonSDMOpStaticBuffer
{
};
template <class T, class Ops> struct BSTSDMTraits
{
    typedef Ops Operations;
};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Operations
{
};
template <class T, template <class> class Ops> struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Ops<T>>>
{
};
// The remaining collision-filter fields are unused by group allocation.
class bhkCollisionFilter : public hknpCollisionFilter,
                           public BSTSingletonSDM<bhkCollisionFilter, BSTSingletonSDMOpStaticBuffer>
{
  public:
    unsigned int uiNextGroup;
    __forceinline unsigned int GetNewGroup()
    {
        uiNextGroup = (uiNextGroup + 1) & 0xffff;
        if (uiNextGroup == 0)
            uiNextGroup = 10;
        return uiNextGroup;
    }
};
enum SHAPE_TYPES : int
{
};
class bhkCharacterControllerCinfo
{
  public:
    bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex);
    virtual ~bhkCharacterControllerCinfo();
    void SetManager(hknpCharacterStateManager *);
    NiAVObject *pObject;
    CFilter iColFilter;
    bhkWorld *pWorld;
    float fAcrobatics;
    float fGravity;
    hknpCharacterState::hknpCharacterStateType eStartState;
    NiPointer<NiAVObject> spNiShape;
    hkRefPtr<hknpCharacterStateManager> spManager;
    float fStepHeight;
    float fScale;
    SHAPE_TYPES eShapeType;
    unsigned int iPriority;
    float fCenter;
    float fHeight;
    float fRadius;
    float fDestRadius;
    float fActorHeight;
    unsigned int uiFlags;
    hkVector4f RotCenter;
    hkRefPtr<hknpShape> spShapes[2];
    bool bInit;
    bool bCollisionBox;
    bool bUseDefaultShape;
    bool bHasBumper;
    bool bKeepScaledCharacterStep;
    bool bAllowCustomControllerShapes;
    bool bShrinkConvex;
    bool bCalculateRotationCenter;
    bool bImmobile;
    bool ScaleCustomShape;
};
extern float fHk2BSScaleSC_bhkCharacterController;
static const float fBS2HkScaleSC_bhkCharacterController = 1.0f / fHk2BSScaleSC_bhkCharacterController;
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_53;
extern hknpCharacterStateManager *bhkCharacterControllerCinfo_pDefaultManager;

// src: PC_PDB_2019 0x141d96170
bhkCharacterControllerCinfo::bhkCharacterControllerCinfo(bool abDefaultStates, bool abShrinkConvex)
    : pObject(0), pWorld(0), fAcrobatics(0.0f), fGravity(1.0f),
      eStartState(static_cast<hknpCharacterState::hknpCharacterStateType>(0)), fStepHeight(fBS2HkScaleSC_bhkCharacterController * 31.0f),
      fScale(1.0f), eShapeType(static_cast<SHAPE_TYPES>(1)), iPriority(0), fCenter(0.0f), fHeight(10.0f), fRadius(2.0f),
      fDestRadius(2.0f), fActorHeight(0.0f), uiFlags(0), RotCenter(hkVector4f::getZero()), bInit(false),
      bCollisionBox(false), bUseDefaultShape(false), bHasBumper(false), bKeepScaledCharacterStep(false),
      bAllowCustomControllerShapes(true), bShrinkConvex(abShrinkConvex), bCalculateRotationCenter(true),
      bImmobile(false), ScaleCustomShape(false)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(53));
    iColFilter.uiFilter = (BSTSingletonSDMBase_pinstanceS_53->GetNewGroup() << 16) | 30;
    if (abDefaultStates)
    {
        if (!bhkCharacterControllerCinfo_pDefaultManager)
        {
            bhkCharacterControllerCinfo_pDefaultManager = new hknpCharacterStateManager;
            // Registration retains each state; this pointer owns the initial reference.
            hkRefPtr<bhkCharacterState> state;
            state.setAndDontIncrementRefCount(new bhkCharacterStateOnGround);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(0));
            state.setAndDontIncrementRefCount(new bhkCharacterStateSwimming);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(5));
            state.setAndDontIncrementRefCount(new bhkCharacterStateJumping);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(1));
            state.setAndDontIncrementRefCount(new bhkCharacterStateInAir);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(2));
            state.setAndDontIncrementRefCount(new bhkCharacterStateClimbing);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(3));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFlying);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(4));
            state.setAndDontIncrementRefCount(new bhkCharacterStateFloating);
            bhkCharacterControllerCinfo_pDefaultManager->registerState(state.val(), static_cast<hknpCharacterState::hknpCharacterStateType>(6));
        }
        SetManager(bhkCharacterControllerCinfo_pDefaultManager);
    }
}

static_assert(sizeof(bhkCharacterControllerCinfo) == 160, "Cinfo size");
static_assert(offsetof(bhkCharacterControllerCinfo, pObject) == 8, "pObject offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iColFilter) == 16, "iColFilter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, pWorld) == 24, "pWorld offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fAcrobatics) == 32, "fAcrobatics offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fGravity) == 36, "fGravity offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eStartState) == 40, "eStartState offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spNiShape) == 48, "spNiShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spManager) == 56, "spManager offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fStepHeight) == 64, "fStepHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fScale) == 68, "fScale offset");
static_assert(offsetof(bhkCharacterControllerCinfo, eShapeType) == 72, "eShapeType offset");
static_assert(offsetof(bhkCharacterControllerCinfo, iPriority) == 76, "iPriority offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fCenter) == 80, "fCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fHeight) == 84, "fHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fRadius) == 88, "fRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fDestRadius) == 92, "fDestRadius offset");
static_assert(offsetof(bhkCharacterControllerCinfo, fActorHeight) == 96, "fActorHeight offset");
static_assert(offsetof(bhkCharacterControllerCinfo, uiFlags) == 100, "uiFlags offset");
static_assert(offsetof(bhkCharacterControllerCinfo, RotCenter) == 112, "RotCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, spShapes) == 128, "spShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bInit) == 144, "bInit offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCollisionBox) == 145, "bCollisionBox offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bUseDefaultShape) == 146, "bUseDefaultShape offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bHasBumper) == 147, "bHasBumper offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bKeepScaledCharacterStep) == 148,
              "bKeepScaledCharacterStep offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bAllowCustomControllerShapes) == 149,
              "bAllowCustomControllerShapes offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bShrinkConvex) == 150, "bShrinkConvex offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bCalculateRotationCenter) == 151,
              "bCalculateRotationCenter offset");
static_assert(offsetof(bhkCharacterControllerCinfo, bImmobile) == 152, "bImmobile offset");
static_assert(offsetof(bhkCharacterControllerCinfo, ScaleCustomShape) == 153, "ScaleCustomShape offset");
static_assert(sizeof(CFilter) == 4, "CFilter size");
static_assert(sizeof(AutoMemContext) == 4, "AutoMemContext size");
static_assert(sizeof(NiPointer<NiAVObject>) == 8, "NiPointer<NiAVObject> size");
static_assert(sizeof(hknpCharacterState) == 16, "hknpCharacterState size");
static_assert(sizeof(bhkCharacterState) == 16, "bhkCharacterState size");
static_assert(sizeof(hknpCharacterStateManager) == 104, "hknpCharacterStateManager size");
static_assert(sizeof(bhkCharacterStateOnGround) == 24, "bhkCharacterStateOnGround size");
static_assert(sizeof(bhkCharacterStateInAir) == 24, "bhkCharacterStateInAir size");
static_assert(sizeof(hknpCollisionFilter) == 24, "hknpCollisionFilter size");
static_assert(offsetof(bhkCollisionFilter, uiNextGroup) == 28, "uiNextGroup offset");
}   // namespace ns_bhkCharacterControllerCinfo_ctor
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("s_memoryRouter")

// @f4 0x141d966a0
namespace ns_bhkCharacterControllerCinfo_dtor {
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void DecRefCount() {
    unsigned int count = _InterlockedDecrement(&m_uiRefCount);
    if (count == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};
class NiAVObject : public NiRefObject {};

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class hknpCharacterStateManager : public hkReferencedObject {};
class hknpShape : public hkReferencedObject {};
class bhkWorld;

class bhkCharacterControllerCinfo {
public:
  virtual ~bhkCharacterControllerCinfo();
  NiAVObject *pObject;
  unsigned iColFilter;
  bhkWorld *pWorld;
  float fAcrobatics, fGravity;
  unsigned eStartState;
  NiPointer<NiAVObject> spNiShape;
  hkRefPtr<hknpCharacterStateManager> spManager;
  float fStepHeight, fScale;
  unsigned eShapeType, iPriority;
  float fCenter, fHeight, fRadius, fDestRadius, fActorHeight;
  unsigned uiFlags;
  hkVector4f RotCenter;
  hkRefPtr<hknpShape> spShapes[2];
  bool bInit, bCollisionBox, bUseDefaultShape, bHasBumper, bKeepScaledCharacterStep, bAllowCustomControllerShapes,
      bShrinkConvex, bCalculateRotationCenter, bImmobile, ScaleCustomShape;
};

// src: PC_PDB_2019 0x141d966a0
bhkCharacterControllerCinfo::~bhkCharacterControllerCinfo() {
  spManager = 0;
  for (int i = 0; i < 2; ++i)
    spShapes[i] = 0;
}
}   // namespace ns_bhkCharacterControllerCinfo_dtor

// @f4 0x141d98360
namespace ns_bhkCharacterController_dtor {
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  void DecRefCount() {
    unsigned newRefCount = _InterlockedDecrement(&m_uiRefCount);
    if (newRefCount == 0)
      DeleteThis();
  }
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *m_pObject;
};

class NiExtraData : public NiObject {
public:
  virtual ~NiExtraData();
  const char *m_name;
};

class BSBound : public NiExtraData {
public:
  float center[3];
  float extents[3];
};

class bhkNPCollisionObject : public NiObject {
public:
  virtual ~bhkNPCollisionObject();
  char data[0x20];
};

template <class Event> class BSTEventSource {
public:
  ~BSTEventSource();
  char data[0x58];
};

class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;

struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;
template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Size> struct BSTScatterTableTraits;

template <class Traits> class BSTScatterTableBase {
protected:
  ~BSTScatterTableBase();
  char data[0x28];
};

struct BSTScatterTableHead {
  void *pad;
};

template <class Key, class Value>
class BSTHashMap
    : public BSTScatterTableHead,
      public BSTScatterTableBase<BSTScatterTableTraits<
          Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class hknpShape : public hkReferencedObject {};

class hknpCharacterContext : public hkReferencedObject {
public:
  virtual ~hknpCharacterContext();
  char data[0x50];
};

class bhkICharOrientationController {
public:
  virtual ~bhkICharOrientationController();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual bool DeleteWithController();
};

struct DamageImpactData;

class bhkCharacterController : public bhkNPCollisionObject,
                               public BSTEventSource<bhkCharacterMoveFinishEvent>,
                               public BSTEventSource<bhkNonSupportContactEvent>,
                               public BSTEventSource<bhkCharacterStateChangeEvent> {
public:
  virtual ~bhkCharacterController();
  void ClearHurtfulHits();

  char state_138[0x1f0 - 0x138];
  BSBound CollisionBound;
  BSBound BumperCollisionBound;
  char state_250[0x268 - 0x250];
  bhkICharOrientationController *pOrientationCtrl;
  char SurfaceInfo[0x30];
  hknpCharacterContext Context;
  char state_300[0x360 - 0x300];
  hkRefPtr<hknpShape> spShapes[2];
  char state_370[0x390 - 0x370];
  NiPointer<bhkNPCollisionObject> spSupportBody;
  float fBumpedForce;
  NiPointer<bhkNPCollisionObject> spBumpedBody;
  NiPointer<bhkNPCollisionObject> spBumpedCharCollisionObject;
  BSTHashMap<unsigned int, float> BumpedBodyIdExpirationM;
  void *pUserData;
  BSTHashMap<bhkNPCollisionObject *, DamageImpactData *> DamageImpacts;
  char state_418[0x450 - 0x418];
};

// src: PC_PDB_2019 0x141d98360
bhkCharacterController::~bhkCharacterController() {
  MemoryContext context(0x38);
  ClearHurtfulHits();
  if (pOrientationCtrl->DeleteWithController())
    delete pOrientationCtrl;
}
}   // namespace ns_bhkCharacterController_dtor

// @f4 0x141d98730
namespace ns_bhkCharacterController_CheckGoodPos {
class hknpBody;
class hknpWorld;
class bhkWorld;

// src: PC_PDB_2019 (hkcdRay, 0x30 bytes); setEndPoints is the body of its kept copy 0x140027460
struct hkcdRay;
inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray);

struct hkcdRay
{
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction)
    {
        hkVector4f dir;
        dir.setSub(end, start);
        hkcdRay_setDirection(dir, fraction, this);
        m_origin = start;
    }

    hkVector4f m_origin;         // 0x00
    hkVector4f m_direction;      // 0x10
    hkVector4f m_invDirection;   // 0x20
};

inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    hkVector4f zero;
    zero.setZero();
    dir.zeroIfTrue(zero.equal(dir));
    const hkVector4f& cleanDir = dir;
    hkVector4f invDirection;
    {
        const hkQuadFloat32 equalsZero = zero.equal(cleanDir).m_mask;
        hkVector4f aNonZero = cleanDir;
        hkVector4_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, aNonZero.m_quad);
        hkQuadFloat32 e;
        hkVector4_AdvancedInterface::unrollf_setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>::apply(e, aNonZero);
        hkQuadFloat32 huge = _mm_set_ps1(3.40282e+38f);
        const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(cleanDir.m_quad), 31), 31);
        huge = _mm_xor_ps(huge, _mm_castsi128_ps(mask));
        invDirection.m_quad = _mm_or_ps(_mm_and_ps(equalsZero, huge), _mm_andnot_ps(equalsZero, e));
    }
    invDirection.setInt24W(cleanDir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray->m_direction = cleanDir;
    ray->m_invDirection = invDirection;
}

// src: reasoned (Havok's hknpShapeType::Enum: the capsule shape)
struct hknpShapeType
{
    enum Enum
    {
        CAPSULE = 3
    };
};

// src: PC_PDB_2019 (hknpShape, 0x30 bytes: hkReferencedObject, then m_convexRadius at 0x14); getType is virtual slot 4
class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const = 0;

    hkUint16 m_flags;             // 0x10
    hkUint8 m_numShapeKeyBits;    // 0x12
    hkUint8 m_dispatchType;       // 0x13
    float m_convexRadius;         // 0x14
    hkUint64 m_userData;          // 0x18
    void* m_properties;           // 0x20
};

// src: PC_PDB_2019 (CFilter, 4 bytes)
class CFilter
{
public:
    unsigned int uiFilter;   // 0x0
};

// src: PC_PDB_2019 (hknpCollisionFilter, 0x18 bytes)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    enum Type
    {
        TYPE_UNKNOWN,
        TYPE_CONSTRAINT,
        TYPE_GROUP,
        TYPE_PAIR,
        TYPE_USER
    };

    hknpCollisionFilter(Type type) : m_type(type) {}

    hkEnum<Type, hkUint8> m_type;   // 0x10
};

// src: PC_PDB_2019 (hknpBSCustomCollisionFilter, 0x28 bytes); the default constructor is the body of its kept copy
// 0x1410be5e0
class hknpBSCustomCollisionFilter : public hknpCollisionFilter
{
public:
    hknpBSCustomCollisionFilter(unsigned __int64 auiCollideAgainstLayers, CFilter aCustomFilter)
        : hknpCollisionFilter(TYPE_USER), CollideAgainstLayers(auiCollideAgainstLayers), CustomFilter(aCustomFilter),
          IgnoreNoCollisionFlag(false)
    {
    }

    unsigned __int64 CollideAgainstLayers;   // 0x18
    CFilter CustomFilter;                    // 0x20
    bool IgnoreNoCollisionFlag;              // 0x24
};

// src: PC_PDB_2019 (hknpQueryFilterData, 0x10 bytes)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;                       // 0x0
    hkPadSpu<hkUint32> m_collisionFilterInfo;    // 0x4
    hkPadSpu<hkUint64> m_userData;               // 0x8
};

// src: PC_PDB_2019 (hknpCollisionQuery, 0x20 bytes)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<const hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;                // 0x08
    hkUint8 m_levelOfDetail;                         // 0x18
};

// src: PC_PDB_2019 (hknpClosestPointsQuery, 0x38 bytes)
struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, float maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkPadSpu<float> m_maxDistance;        // 0x28
    hkPadSpu<const hknpBody*> m_body;     // 0x30
};

// src: PC_PDB_2019 (hknpShapeCastQuery, 0x80 bytes); the constructor is the body of its kept copy 0x140065000
struct hknpShapeCastQuery : public hknpCollisionQuery
{
    __forceinline hknpShapeCastQuery(const hknpShape& shape, const hkVector4f& castStart, const hkVector4f& castEnd)
        : m_shape(&shape), m_accuracy(0.001f), m_body(0)
    {
        // Q14: the tolerances are set in the body (not the initialiser list): this keeps the body pointer store first
        m_startTolerance = 0.0f;
        m_hitTolerance = 0.0f;
        m_ray.setEndPoints(castStart, castEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }

    hkPadSpu<const hknpShape*> m_shape;         // 0x20
    hkcdRay m_ray;                              // 0x30
    hkPadSpu<float> m_accuracy;                 // 0x60
    hkPadSpu<float> m_startTolerance;           // 0x64
    hkPadSpu<float> m_hitTolerance;             // 0x68
    hkPadSpu<const hknpBody*> m_body;           // 0x70
};

// src: PC_PDB_2019 (hknpCollisionResult, 0x60 bytes); BodyInfo's empty constructor is its kept copy 0x14001f3a0, reset
// as the stores of hknpClosestHitCollector::reset 0x1400273f0
struct hknpCollisionResult
{
    struct BodyInfo
    {
        BodyInfo() {}

        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;                           // 0x00 (hknpBodyId)
        hkUint16 m_shapeMaterialId;                  // 0x04 (hknpMaterialId)
        hkUint32 m_shapeKey;                         // 0x08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;   // 0x0c
        hkPadSpu<hkUint64> m_shapeUserData;          // 0x10
    };

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    hkPadSpu<float> m_fraction;                  // 0x20
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58 (hknpCollisionQueryType::Enum)
    hkPadSpu<hkUint32> m_hitResult;              // 0x5c
};

// src: PC_PDB_2019 (hknpCollisionQueryCollector, 0x20 bytes); the constructor is the body of its kept copy 0x14001f990
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;                         // 0x08
    hkSimdFloat32 m_earlyOutThreshold;   // 0x10
};

// src: PC_PDB_2019 (hknpClosestHitCollector, 0x90 bytes); the constructor, reset and hasHit are the bodies of the kept
// copies 0x14001f8a0, 0x1400273f0 and 0x140027260
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }

    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const { return m_hasHit; }
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;   // 0x20
    hkBool m_hasHit;             // 0x80
};

// src: PC_PDB_2019 (hknpAnyHitCollector: a closest-hit collector with the any-hit hint)
class hknpAnyHitCollector : public hknpClosestHitCollector
{
public:
    hknpAnyHitCollector() { m_hints |= 1; }

    virtual void addHit(const hknpCollisionResult& hit);
};

// src: PC_PDB_2019 (hknpThreadSafetyCheck)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The world's read access for a scope (as the verified 0x141f957f0).  src: reasoned name
class hknpReadAccessScope
{
public:
    explicit hknpReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { rCheck.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& rCheck;
};

// src: PC_PDB_2019 (hknpModifierManager: m_collisionFilter at 0x5e8)
class hknpModifierManager
{
public:
    hkUint8 pad_000[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;   // 0x5e8
};

// src: PC_PDB_2019 (hknpWorld, 0x6d0 bytes: m_modifierManager at 0x150, m_threadSafetyCheck at 0x690)
class hknpWorld : public hkReferencedObject
{
public:
    void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform,
                          hknpCollisionQueryCollector* collector) const;
    void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
                   hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startPointCollector) const;

    // src: reasoned name (the world's collision filter, read under the world's read access)
    __forceinline hknpCollisionFilter* getCollisionFilter()
    {
        hknpReadAccessScope readAccess(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    hkUint8 pad_010[0x150 - 0x10];
    hknpModifierManager* m_modifierManager;          // 0x150
    hkUint8 pad_158[0x690 - 0x158];
    hknpThreadSafetyCheck m_threadSafetyCheck;       // 0x690
};

// src: PC_PDB_2019 (hknpBSWorld); its read and write marks are not in the map
class hknpBSWorld : public hknpWorld
{
public:
    void markForRead();   // marks the world for reading
    void unmarkForRead();   // unmarks a read
    void unmarkForWrite();   // unmarks a write
};

// src: PC_PDB_2019 (bhkWorld: spWorldNP at 0x60)
class bhkWorld
{
public:
    hkUint8 pad_000[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;   // 0x60
};

// Set on a thread that already holds the physics world (no read mark needed).  src: reasoned name (thread-local bool)
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Holds the physics world for reading for its scope (unless the thread already holds it).  src: reasoned name; the
// constructor and destructor are the game's inlined code (as in the verified 0x140d72ae0)
class bhkWorldReadScope
{
public:
    explicit bhkWorldReadScope(hknpBSWorld* apWorld) : pWorld(apWorld), iMode(0)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->markForRead();
        }
        else
        {
            pWorld = 0;
            iMode = 2;
        }
    }
    ~bhkWorldReadScope()
    {
        if (pWorld)
        {
            if (iMode == 0)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    int iMode;
};

// src: PC_PDB_2019 (bhkNPCollisionObject, 0x30 bytes); only SetCollisionFilterInfo (slot 48) is named, the other slots
// are placeholders
class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual bool SetCollisionFilterInfo(CFilter aFilter);   // 0x141d80740

    CFilter GetCollisionFilterInfo() const;   // 0x141d80640

    hkUint8 pad_008[0x28];
};

// src: PC_PDB_2019 (bhkNPCollisionObjectUnlinked: the base of bhkCharacterController)
class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject
{
};

// src: PC_PDB_2019 (bhkCharacterController, 0x450 bytes: spShapes at 0x360, fRadius at 0x370; the pure private Impl
// virtuals from slot 49, named where a controller's override has a map name, reasoned names for slots 55 and 64)
class bhkCharacterController : public bhkNPCollisionObjectUnlinked
{
public:
    // src: PC_PDB_2019 (CheckGoodType, 5 bytes)
    struct CheckGoodType
    {
        bool bCheckDangerous;         // 0x0
        bool bCheckActors;            // 0x1
        bool bCheckGround;            // 0x2
        bool bCheckEnvironment;       // 0x3
        bool bUseHitToleranceCheck;   // 0x4
    };

    hknpShape* GetShape() const;   // 0x14082c130
    bool CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint);

private:
    virtual void unresolved_vfunc_49() = 0;
    virtual void unresolved_vfunc_50() = 0;
    virtual void GetPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void SetPositionImpl(const hkVector4f& arPosition, bool abApplyCenterOffset, bool abForceWarp) = 0;
    virtual void GetPredictedPositionImpl(hkVector4f& arPosition, bool abApplyCenterOffset) const = 0;
    virtual void unresolved_vfunc_54() = 0;
    virtual void GetTransformImpl(hkTransformf& arTransform) const = 0;
    virtual void SetTransformImpl(const hkTransformf& arTransform) = 0;
    virtual void unresolved_vfunc_57() = 0;
    virtual void unresolved_vfunc_58() = 0;
    virtual bool CheckPenetrationImpl() = 0;
    virtual void unresolved_vfunc_60() = 0;
    virtual void unresolved_vfunc_61() = 0;
    virtual void unresolved_vfunc_62() = 0;
    virtual void SetWorldImpl(bhkWorld* apWorld) = 0;
    virtual bhkWorld* GetWorldImpl() const = 0;

public:
    hkUint8 pad_030[0x360 - 0x30];
    hkRefPtr<hknpShape> spShapes[2];   // 0x360
    float fRadius;                     // 0x370
};

// Unnamed globals of the unit: the closest-points clearance bound, the hit tolerance bound and the closest-points
// query's filter info.  src: reasoned names (data)
extern const float fGoodPosCheckDepthS_uValue_str;
extern const float fGoodPosCastCheckDepthS_uValue_str;
extern unsigned int hknpBSCustomCollisionFilter_QueryFilterValueSC;
// Havok world scale (game units to Havok units)
extern float fBS2HkScaleSC_bhkCharacterController;

// src: PC_PDB_2019 0x141d98730
bool bhkCharacterController::CheckGoodPos(const NiPoint3& arPosition, const CheckGoodType& arCheckType, bool abCastToPoint)
{
    bool bBlocked = false;
    float fRadius = this->fRadius;
    if (spShapes[0] && spShapes[0]->getType() == hknpShapeType::CAPSULE)
        fRadius = spShapes[0]->m_convexRadius;
    const float fNearDistance = -0.9f * fRadius;
    const float fClearance = fNearDistance > -fGoodPosCheckDepthS_uValue_str ? fNearDistance : -fGoodPosCheckDepthS_uValue_str;
    const float fTolerance = -fNearDistance > fGoodPosCastCheckDepthS_uValue_str ? -fNearDistance : fGoodPosCastCheckDepthS_uValue_str;
    hknpBSWorld* pWorld = GetWorldImpl() ? GetWorldImpl()->spWorldNP.val() : 0;
    hknpShape* pShape = GetShape();
    if (pWorld && pShape)
    {
        bhkWorldReadScope kReadScope(pWorld);
        unsigned __int64 uiLayers = 0;
        if (arCheckType.bCheckDangerous)
            uiLayers |= 0x1c15000;
        if (arCheckType.bCheckActors)
            uiLayers |= 0x340000100ULL;
        if (arCheckType.bCheckGround)
            uiLayers |= 1ULL << 17;
        if (arCheckType.bCheckEnvironment)
            uiLayers |= 0x9c00220eU;
        CFilter charFilter = GetCollisionFilterInfo();
        hknpClosestPointsQuery goalPositionQuery(*pShape, fClearance);
        hknpBSCustomCollisionFilter customFilter(uiLayers, charFilter);
        goalPositionQuery.m_filterData.m_collisionFilterInfo = hknpBSCustomCollisionFilter_QueryFilterValueSC;
        goalPositionQuery.m_filter = &customFilter;
        hknpAnyHitCollector goalPositionCollector;
        hkTransformf currentTransf;
        GetTransformImpl(currentTransf);
        hkVector4f offsetPos;
        GetPositionImpl(offsetPos, true);
        hkVector4f goalPos;
        goalPos(0) = arPosition.x * fBS2HkScaleSC_bhkCharacterController;
        goalPos(1) = arPosition.y * fBS2HkScaleSC_bhkCharacterController;
        goalPos(2) = arPosition.z * fBS2HkScaleSC_bhkCharacterController;
        goalPos(3) = 0.0f;
        hkTransformf goalTransf = currentTransf;
        goalTransf.getTranslation().sub(offsetPos);
        goalTransf.getTranslation().add(goalPos);
        pWorld->getClosestPoints(goalPositionQuery, goalTransf, &goalPositionCollector);
        bBlocked = goalPositionCollector.hasHit();
        if (abCastToPoint && !goalPositionCollector.hasHit())
        {
            hknpShapeCastQuery pathToGoalQuery(*pShape, currentTransf.getTranslation(), goalTransf.getTranslation());
            pathToGoalQuery.m_filterData.m_collisionFilterInfo = charFilter.uiFilter;
            pathToGoalQuery.m_filter = pWorld->getCollisionFilter();
            if (arCheckType.bUseHitToleranceCheck)
                pathToGoalQuery.m_hitTolerance = fTolerance;
            hknpAnyHitCollector pathToGoalCollector;
            pWorld->castShape(pathToGoalQuery, currentTransf.getRotation(), &pathToGoalCollector, 0);
            bBlocked = pathToGoalCollector.hasHit();
        }
    }
    return !bBlocked;
}
}   // namespace ns_bhkCharacterController_CheckGoodPos

// @f4 0x141d990f0
namespace ns_bhkCharacterController_SetBumperEnabled {
struct hknpShapeType
{
	enum Enum
	{
		DYNAMIC_COMPOUND = 8,
	};
};

class hknpShape : public hkReferencedObject
{
public:
	virtual hknpShapeType::Enum getType() const;
};

struct hknpShapeInstanceIdDiscriminant;

typedef hkHandle<short, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpShapeInstance
{
	enum Flags
	{
		IS_ENABLED = 1 << 6,
	};

	hknpShapeInstance(const hknpShapeInstance& other);

	unsigned int getFlags() const { return m_transform[0].getInt24W(); }
	void setFlags(int flags) { m_transform[0].setInt24W(flags); }
	bool isEnabled() const { return (getFlags() >> 6) & 1; }
	void setEnabled(bool enabled)
	{
		setFlags(enabled ? getFlags() | IS_ENABLED : getFlags() & ~IS_ENABLED);
	}
	const hknpShape* getShape() const { return m_shape.val(); }

	hkVector4f m_transform[4];
	hkVector4f m_scale;
	hkRefPtr<const hknpShape> m_shape;
	uint16_t m_shapeTag;
	uint16_t m_destructionTag;
	uint8_t m_padding[4];
	uint8_t m_isFree;
	uint8_t m_padding2[25];
};

class hknpDynamicCompoundShape : public hknpShape
{
public:
	struct InstanceIterator
	{
		const void* m_owner;
		union { int m_index; short m_id; };
	};

	hknpShapeInstanceId getId(const InstanceIterator& it) const { return hknpShapeInstanceId(it.m_id); }
	bool isValid(const InstanceIterator& it) const { return it.m_index != -1; }
	const hknpShapeInstance& getValue(const InstanceIterator& it) const { return m_instances[getId(it).m_value]; }
	void next(InstanceIterator& it) const
	{
		while (++it.m_index < m_numInstances)
		{
			if (!m_instances[getId(it).m_value].m_isFree)
				return;
		}
		it.m_index = -1;
	}
	InstanceIterator getShapeInstanceIterator() const { InstanceIterator it; it.m_owner = this; it.m_index = -1; next(it); return it; }

	void updateInstances(const hknpShapeInstanceId* ids, int numIds, const hknpShapeInstance* instances);

	char pad10[0x50];
	hknpShapeInstance* m_instances;
	int m_numInstances;
};

namespace bhkUtilFunctions
{
	unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiDefault);
}

extern unsigned int bhkCharacterController_uiBumperMaterialIDS;

class bhkWorld
{
public:
	char pad0[0x60];
	void* pWorld;
};

class bhkCharacterController
{
public:
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
	virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
	virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
	virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
	virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual void v1f();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v2a(); virtual void v2b();
	virtual void v2c(); virtual void v2d(); virtual void v2e(); virtual void v2f();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
	virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual void v38(); virtual void v39(); virtual void v3a(); virtual void v3b();
	virtual void v3c(); virtual void v3d(); virtual void v3e(); virtual void v3f();
	virtual bhkWorld* GetWorld();

	hknpShape* GetShape() const;
	bool IsInWorld() { bhkWorld* world = GetWorld(); return world && world->pWorld; }
	void SetBumperEnabled(bool abEnable);

	char pad8[0x438];
	bool bUseBumper;
	bool bHasBumper;
};

inline bool ShapeHasMaterial(const hknpShape* shape, unsigned int material)
{
	return bhkUtilFunctions::GetMaterialForShape(shape, 0xffffffff) == material;
}

// src: PC_PDB_2019 0x141d990f0
void bhkCharacterController::SetBumperEnabled(bool abEnable)
{
	if (!bHasBumper || bUseBumper == abEnable)
		return;
	bUseBumper = abEnable;
	hknpShape* shape = GetShape();
	if (!shape || shape->getType() != hknpShapeType::DYNAMIC_COMPOUND || !IsInWorld())
		return;
	hknpDynamicCompoundShape* compound = static_cast<hknpDynamicCompoundShape*>(shape);
	for (hknpDynamicCompoundShape::InstanceIterator it = compound->getShapeInstanceIterator(); compound->isValid(it); compound->next(it))
	{
		const hknpShapeInstance& instance = compound->getValue(it);
		if (ShapeHasMaterial(instance.getShape(), bhkCharacterController_uiBumperMaterialIDS) && instance.isEnabled() != abEnable)
		{
			hknpShapeInstanceId newId = compound->getId(it);
			hknpShapeInstance newInstance(instance);
			newInstance.setEnabled(abEnable);
			compound->updateInstances(&newId, 1, &newInstance);
		}
	}
}
}   // namespace ns_bhkCharacterController_SetBumperEnabled

// @f4 0x141d993f0
#pragma push_macro("VSLOT")
namespace ns_bhkCharacterController_SetImmobile {
struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC = 0,
        DYNAMIC,
        KEYFRAMED,
        FROZEN,
        DEBRIS,
        NUM_PRESETS
    };

    hknpMotionPropertiesId() {}
    hknpMotionPropertiesId(Preset aePreset) : m_value((hkUint16)aePreset) {}

    hkUint16 m_value;
};

extern const float real_3f800000;   // 1.0f
extern const float real_411cf5c3;   // default gravity

class hknpMotionProperties
{
public:
    hknpMotionProperties()
    {
        m_isExclusive = 0;
        setPreset(hknpMotionPropertiesId::DYNAMIC);
    }

    void setPreset(hknpMotionPropertiesId::Preset preset, float gravity = real_411cf5c3, float unitScale = real_3f800000);

    hkUint32 m_isExclusive;   // 00
    hkUint8 pad04[0x40 - 0x04];
};

class hknpMotionPropertiesLibrary
{
public:
    hknpMotionPropertiesId addEntry(const hknpMotionProperties& motionProperties);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    struct WriteScope
    {
        WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
        ~WriteScope() { m_pCheck->releaseWriteAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline hknpMotionPropertiesLibrary* accessMotionPropertiesLibrary()
    {
        hknpThreadSafetyCheck::WriteScope scope(&m_threadSafetyCheck);
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        return m_motionPropertiesLibrary;
    }

    void setBodyMotionProperties(hknpBodyId bodyId, hknpMotionPropertiesId motionPropertiesId);

    hkUint8 pad000[0x5d0];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;   // 5D0
    hkUint8 pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;                // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    void hknpBSWorld_markForWrite();   // markForWrite
    void hknpBSWorld_markForRead();   // markForRead
    void hknpBSWorld_unmarkForWrite();   // unmarkForWrite
    void hknpBSWorld_unmarkForRead();   // unmarkForRead
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dc7b90 / 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->hknpBSWorld_markForRead();
        else
            pWorld->hknpBSWorld_markForWrite();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->hknpBSWorld_unmarkForRead();
            else
                pWorld->hknpBSWorld_unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

#define VSLOT(n) virtual void VirtualSlot##n();

class bhkCharacterController
{
public:
    VSLOT(00) VSLOT(01) VSLOT(02) VSLOT(03) VSLOT(04) VSLOT(05) VSLOT(06) VSLOT(07) VSLOT(08) VSLOT(09)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64)
    virtual void GetBodyId(hknpBodyId& arBodyId) const;   // slot 65 (+0x208)

    void SetImmobile(bool abImmobile);
    hknpBSWorld* bhkNPCollisionObject_AccessWorld();   // bhkNPCollisionObject::AccessWorld
};

// src: PC_PDB_2019 0x141d993f0
void bhkCharacterController::SetImmobile(bool abImmobile)
{
    hknpBodyId bodyId;
    GetBodyId(bodyId);
    hknpBSWorld* pWorld = bhkNPCollisionObject_AccessWorld();
    if (bodyId.m_serialAndIndex != 0x7fffffff && pWorld)
    {
        bhkWorldLock lock(pWorld, bhkWorldLock::kWrite);
        hknpMotionPropertiesId motionPropertiesId = hknpMotionPropertiesId::KEYFRAMED;
        if (abImmobile)
        {
            hknpMotionProperties motionProperties;
            motionProperties.setPreset(hknpMotionPropertiesId::STATIC);
            motionProperties.m_isExclusive = 0;
            motionPropertiesId = pWorld->accessMotionPropertiesLibrary()->addEntry(motionProperties);
        }
        pWorld->setBodyMotionProperties(bodyId, motionPropertiesId);
    }
}
}   // namespace ns_bhkCharacterController_SetImmobile
#pragma pop_macro("VSLOT")

// @f4 0x141d99570
namespace ns_bhkCharacterController_SetBSReference {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};

class hknpThreadSafetyCheck {
public:
  void acquireReadAccess() throw();
  void releaseReadAccess() throw();
  void acquireWriteAccess() throw();
  void releaseWriteAccess() throw();
};

class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize;
    hkArray<hkUint32> m_occupancy;
    int m_numBits;
    void *m_properties;
  };
  char pad00[0x48];
  hkMap<unsigned short, PropertyBuffer *> m_propertyMap;

  template <typename T>
  __forceinline T *getProperty(hknpBodyId bodyId, unsigned short key) const {
    PropertyBuffer *buffer = m_propertyMap.getWithDefault(key, 0);
    if (buffer && (unsigned)buffer->m_numBits > bodyId.value() &&
        ((buffer->m_occupancy[(int)bodyId.value() >> 5] >>
          ((int)bodyId.value() & 0x1f)) & 1))
      return &static_cast<T *>(buffer->m_properties)[bodyId.value()];
    return 0;
  }
  template <typename T>
  void setProperty(hknpBodyId bodyId, unsigned short key, const T &value) throw();
};

class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad[0x690 - 0x10 - sizeof(hknpBodyManager)];
  mutable hknpThreadSafetyCheck m_check;

  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    __forceinline ReadAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireReadAccess(); }
    __forceinline ~ReadAccess() throw() { check.releaseReadAccess(); }
  };
  struct WriteAccess {
    hknpThreadSafetyCheck &check;
    __forceinline WriteAccess(hknpThreadSafetyCheck &c) throw() : check(c) { check.acquireWriteAccess(); }
    __forceinline ~WriteAccess() throw() { check.releaseWriteAccess(); }
  };
  template <typename T>
  __forceinline T *getBodyProperty(hknpBodyId bodyId, unsigned short key) const {
    ReadAccess access(m_check);
    return m_bodyManager.getProperty<T>(bodyId, key);
  }
  template <typename T>
  __forceinline void setBodyProperty(hknpBodyId bodyId, unsigned short key, const T &value) {
    WriteAccess access(m_check);
    m_bodyManager.setProperty<T>(bodyId, key, value);
  }
};
class hknpBSWorld : public hknpWorld {};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();

class WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;

public:
  explicit WorldLock(hknpBSWorld *w, Mode access = Write) throw()
      : world(w), mode(access) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (world) {
        if (mode == Write)
          hknpBSWorld_markForWrite(world);
      }
    } else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() throw() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class bhkWorld {
public:
  char pad00[0x60];
  hknpBSWorld *spWorldNP;
};

class bhkCharacterController {
public:
  virtual void Virtual00();
  virtual void Virtual01();
  virtual void Virtual02();
  virtual void Virtual03();
  virtual void Virtual04();
  virtual void Virtual05();
  virtual void Virtual06();
  virtual void Virtual07();
  virtual void Virtual08();
  virtual void Virtual09();
  virtual void Virtual10();
  virtual void Virtual11();
  virtual void Virtual12();
  virtual void Virtual13();
  virtual void Virtual14();
  virtual void Virtual15();
  virtual void Virtual16();
  virtual void Virtual17();
  virtual void Virtual18();
  virtual void Virtual19();
  virtual void Virtual20();
  virtual void Virtual21();
  virtual void Virtual22();
  virtual void Virtual23();
  virtual void Virtual24();
  virtual void Virtual25();
  virtual void Virtual26();
  virtual void Virtual27();
  virtual void Virtual28();
  virtual void Virtual29();
  virtual void Virtual30();
  virtual void Virtual31();
  virtual void Virtual32();
  virtual void Virtual33();
  virtual void Virtual34();
  virtual void Virtual35();
  virtual void Virtual36();
  virtual void Virtual37();
  virtual void Virtual38();
  virtual void Virtual39();
  virtual void Virtual40();
  virtual void Virtual41();
  virtual void Virtual42();
  virtual void Virtual43();
  virtual void Virtual44();
  virtual void Virtual45();
  virtual void Virtual46();
  virtual void Virtual47();
  virtual void Virtual48();
  virtual void Virtual49();
  virtual void Virtual50();
  virtual void Virtual51();
  virtual void Virtual52();
  virtual void Virtual53();
  virtual void Virtual54();
  virtual void Virtual55();
  virtual void Virtual56();
  virtual void Virtual57();
  virtual void Virtual58();
  virtual void Virtual59();
  virtual void Virtual60();
  virtual void Virtual61();
  virtual void Virtual62();
  virtual void Virtual63();
  virtual bhkWorld *GetbhkWorld() throw();
  virtual hknpBodyId GetBodyId() throw();
  void SetBSReference(unsigned int aiKey, void *apObject);
};

// src: PC_PDB_2019 0x141d99570
void bhkCharacterController::SetBSReference(unsigned int aiKey, void *apObject) {
  hknpBodyId bodyId = GetBodyId();
  hknpBSWorld *world = GetbhkWorld() ? GetbhkWorld()->spWorldNP : 0;
  WorldLock lock(world);
  if (world && bodyId.isValid()) {
    if (!world->getBodyProperty<void *>(bodyId, (unsigned short)aiKey)) {
      world = GetbhkWorld()->spWorldNP;
      world->setBodyProperty<void *>(bodyId, (unsigned short)aiKey, apObject);
    }
  }
}
}   // namespace ns_bhkCharacterController_SetBSReference

// @f4 0x141d9ab20
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkCharacterController_CheckInsideOfObject {
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
  hkVector4f m_origin, m_direction, m_invDirection;
  void setOriginDirection(const hkVector4f &start, const hkVector4f &direction,
                          const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.m_quad =
        _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), dir.m_quad), dir.m_quad);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(
        dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    m_direction = dir;
    m_invDirection = inv;
    m_origin = start;
  }
};
extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];

extern const hkVector4f xmm_3f8000003f8000003f8000003f800000;

struct TimerRecord {
  const char *name;
  unsigned ticks;
};
struct Monitor {
  void *start;
  char *end;
  void *capacity;
  char *limit;
  void timer(const char *name) {
    char *cursor = end;
    char *cap = limit;
    TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
    if (cursor < cap) {
      command->name = name;
      const unsigned ticks = static_cast<unsigned>(__rdtsc());
      command->ticks = ticks;
      end = reinterpret_cast<char *>(command + 1);
    }
  }
};

struct hknpQueryFilterData {
  hknpQueryFilterData()
      : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  void *m_userData;
};
struct hknpCollisionQuery {
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
  const void *m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpShape;
struct hknpShapeKeyPath {
  hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
  unsigned m_key;
  unsigned m_size;
};
struct hknpShapeQueryInfo {
  hknpShapeQueryInfo() : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
    m_parentShape = 0;
    m_shapeKeyMask = 0;
    m_shapeIsScaled = 0;
    m_shapeScaleMode = 0;
    m_shapeConvexRadius = 0.0f;
    m_shapeScale = xmm_3f8000003f8000003f8000003f800000;
    m_shapeScaleOffset.setZero();
  }
  hkPadSpu<const void *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const void *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
  hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult {
  struct BodyInfo {
    unsigned m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey;
    unsigned m_shapeCollisionFilterInfo;
    unsigned __int64 m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  unsigned m_hitResult;
};
class hknpCollisionQueryCollector {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &hit);
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
  hknpClosestHitCollector() {
    m_hints = 0;
    reset();
  }
  void reset() {
    m_hit.m_queryType = 0;
    m_hit.m_hitResult = 0;
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.m_position.setZero();
    m_hit.m_normal.setZero();
    m_hit.m_fraction = 3.40282e38f;
    m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_queryBodyInfo.m_shapeUserData = 0;
    m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
    m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
    m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
    m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hit.m_hitBodyInfo.m_shapeUserData = 0;
    m_hasHit = false;
  }
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
};
struct hknpRayCastQuery : hknpCollisionQuery {
  hkcdRay m_ray;
  unsigned m_flags;
  hknpRayCastQuery() : m_flags(0) {}
  void setEndPoints(const hkVector4f &start, const hkVector4f &end) {
    hkVector4f direction;
    direction.setSub(end, start);
    m_ray.setOriginDirection(start, direction,
                             hkSimdFloat32::getConstant<HK_QUADREAL_1>());
  }
};
class hknpInplaceTriangleShape {
  __declspec(align(16)) unsigned char m_buffer[240];

public:
  hknpInplaceTriangleShape(float radius);
  hkReferencedObject *getTriangle() {
    return reinterpret_cast<hkReferencedObject *>(m_buffer);
  }
};
struct hknpCollisionQueryContext {
  const hknpCollisionQueryDispatcherBase *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
  hkReferencedObject *m_queryTriangle, *m_targetTriangle;
  unsigned m_externallyAllocatedTriangles;
  ~hknpCollisionQueryContext() {
    if (!m_externallyAllocatedTriangles) {
      m_queryTriangle->removeReference();
      m_targetTriangle->removeReference();
    }
  }
  hknpCollisionQueryContext(hkReferencedObject *target)
      : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(0),
        m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
};
extern const char string_551[];
struct hknpShape {
  void **m_methods;
  char shapeData[12];
  float m_convexRadius;
  int getType() const {
    typedef int (*Fn)(const hknpShape *);
    return reinterpret_cast<Fn>(m_methods[4])(this);
  }
};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const hknpShape *m_shape;
};
class BSScrapArrayAllocator {
public:
  void *scrapHeap;
  const hknpBody **data;
  unsigned capacity;
};
struct ScrapBodyArray : BSScrapArrayAllocator {
  BSTArrayBase base;
  ScrapBodyArray(unsigned);
  ~ScrapBodyArray();
  const hknpBody *operator[](unsigned i) const { return data[i]; }
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, void *, unsigned, unsigned);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
extern const void *const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
inline ScrapBodyArray::ScrapBodyArray(unsigned capacityToReserve) {
  scrapHeap = 0;
  data = 0;
  capacity = 0;
  BSTArrayBase_ctor(&base);
  struct Allocation {
    const void *methods;
    BSScrapArrayAllocator *allocator;
  } f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
  BSTArrayBase_InitialReserve(&base, &f, capacityToReserve, sizeof(*data));
}
inline ScrapBodyArray::~ScrapBodyArray() {
  if (data) {
    BSScrapArrayAllocator_Deallocate(this);
    base.size = 0;
  }
  BSTArrayBase_dtor(&base);
}
extern void hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(hkVector4f *, const hkMatrix3f &, const hkVector4f &);
extern void hkVector4f_setTransformedInversePos_hkTransformf_hkVector4f(hkVector4f *, const hkTransformf &,
                          const hkVector4f &);
extern float fCheckDistanceSC;

class bhkCharacterController {
public:
  void **methods;
  char controllerState[0x348 - 8];
  float fActorHeight;
  char shapeState[0x360 - 0x34c];
  hknpShape *spShapes[2];
  float fRadius;
  bool CheckInsideOfObject();
  bool GetCurrentCollisionsImpl(ScrapBodyArray &cols) {
    typedef bool (*Fn)(bhkCharacterController *, ScrapBodyArray &);
    return reinterpret_cast<Fn>(methods[0x45])(this, cols);
  }
  void GetPositionImpl(hkVector4f &pos, bool center) {
    typedef void (*Fn)(bhkCharacterController *, hkVector4f &, bool);
    reinterpret_cast<Fn>(methods[0x33])(this, pos, center);
  }
  void GetTransformImpl(hkTransformf &t) {
    typedef void (*Fn)(bhkCharacterController *, hkTransformf &);
    reinterpret_cast<Fn>(methods[0x37])(this, t);
  }
};
// src: PC_PDB_2019 0x141d9ab20
bool bhkCharacterController::CheckInsideOfObject() {
  ScrapBodyArray colA(20);
  GetCurrentCollisionsImpl(colA);
  float heightAdjustment = 0.25f * fActorHeight;
  hkTransformf charTransf;
  GetTransformImpl(charTransf);
  float radius = fRadius;
  if (spShapes[0] && spShapes[0]->getType() == 3)
    radius = spShapes[0]->m_convexRadius;
  hkVector4f posOffset;
  posOffset.set(0, fCheckDistanceSC + radius, 0, 0);
  hkVector4f_setRotatedDir_hkMatrix3f_hkVector4f(&posOffset, charTransf.getRotation(), posOffset);
  hkVector4f worldStart, worldEnd;
  GetPositionImpl(worldStart, true);
  worldEnd.setAdd(worldStart, posOffset);
  bool inside = false;
  for (unsigned i = 0; i < colA.base.size && !inside; ++i) {
    if (!colA[i])
      continue;
    bool testLayer = true;
    switch (static_cast<int>(colA[i]->m_collisionFilterInfo & 0x7f)) {
    case 2:
    case 10:
      testLayer = (colA[i]->m_flags & 5) != 0;
      break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 16:
    case 17:
    case 22:
    case 23:
    case 24:
    case 29:
    case 30:
    case 32:
      testLayer = false;
      break;
    }
    if (!testLayer)
      continue;
    hkVector4f from, to;
    hkVector4f_setTransformedInversePos_hkTransformf_hkVector4f(&from, colA[i]->m_transform, worldStart);
    hkVector4f_setTransformedInversePos_hkTransformf_hkVector4f(&to, colA[i]->m_transform, worldEnd);
    hknpRayCastQuery query;
    query.setEndPoints(from, to);
    hknpClosestHitCollector collector;
    bool hit = false;
    for (unsigned j = 0; j < 3 && !hit; ++j) {
      collector.reset();
      from(2) += heightAdjustment;
      to(2) += heightAdjustment;
      query.setEndPoints(from, to);
      {
        const hknpBody *body = colA[i];
        const hknpShape *shape = body->m_shape;
        Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
        monitor->timer(string_551);
        {
          hknpInplaceTriangleShape triangle(0.0f);
          hknpCollisionQueryContext context(triangle.getTriangle());
          hknpQueryFilterData filter;
          hknpShapeQueryInfo info;
          info.m_shapeToWorld = &body->m_transform;
          collector.m_earlyOutThreshold.setMin(
              collector.m_earlyOutThreshold,
              query.m_ray.m_direction.getComponent<3>());
          typedef void (*Fn)(
              const hknpShape *, hknpCollisionQueryContext *,
              const hknpRayCastQuery &, const hknpQueryFilterData &,
              const hknpShapeQueryInfo &, hknpClosestHitCollector *);
          reinterpret_cast<Fn>(shape->m_methods[22])(shape, &context, query,
                                                     filter, info, &collector);
        }
        monitor->timer(string_92);
      }
      hit = collector.m_hasHit;
    }
    hkVector4f_setTransformedInversePos_hkTransformf_hkVector4f(&from, colA[i]->m_transform, worldEnd);
    hkVector4f_setTransformedInversePos_hkTransformf_hkVector4f(&to, colA[i]->m_transform, worldStart);
    if (!hit) {
      for (unsigned j = 0; j < 3 && !inside; ++j) {
        collector.reset();
        from(2) += heightAdjustment;
        to(2) += heightAdjustment;
        query.setEndPoints(from, to);
        {
          const hknpBody *body = colA[i];
          const hknpShape *shape = body->m_shape;
          Monitor *monitor = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
          monitor->timer(string_551);
          {
            hknpInplaceTriangleShape triangle(0.0f);
            hknpCollisionQueryContext context(triangle.getTriangle());
            hknpQueryFilterData filter;
            hknpShapeQueryInfo info;
            info.m_shapeToWorld = &body->m_transform;
            collector.m_earlyOutThreshold.setMin(
                collector.m_earlyOutThreshold,
                query.m_ray.m_direction.getComponent<3>());
            typedef void (*Fn)(
                const hknpShape *, hknpCollisionQueryContext *,
                const hknpRayCastQuery &, const hknpQueryFilterData &,
                const hknpShapeQueryInfo &, hknpClosestHitCollector *);
            reinterpret_cast<Fn>(shape->m_methods[22])(
                shape, &context, query, filter, info, &collector);
          }
          monitor->timer(string_92);
        }
        inside = collector.m_hasHit;
      }
    }
  }
  return inside;
}
}   // namespace ns_bhkCharacterController_CheckInsideOfObject
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
