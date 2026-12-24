// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x1410be020
namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BSTTuple<CombatMathUtilities::LineSegment,float>>: a BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>.
class BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray* BSTTupleCombatMathUtilities_LineSegmentFloatScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
    return this;
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_ctor

// @f4 0x1410be090
namespace ns_BSTArray_ctor_CombatUtilities {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
class BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray* BSTTupleBSFastNavmeshEdgeHandleFloatScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_CombatUtilities

// @f4 0x1410be100
namespace ns_BSTArray_ctor_CombatUtilities_2 {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

void BSTArrayBase_ctor(BSTArrayBase* base); // constructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// A scrap-heap array of 32-byte items.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    Array* BSTArray_ctor_CombatUtilities(uint32_t count);
};

// Constructor: an empty array, then room for count items.
Array* Array::BSTArray_ctor_CombatUtilities(uint32_t count)
{
    allocator = NULL;
    data = NULL;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 0x20);
    return this;
}
}   // namespace ns_BSTArray_ctor_CombatUtilities_2

// @f4 0x1410be2f0
namespace ns_CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor {
extern "C" void CombatPathingSearchPolicyStandard_Setup_Actor(void* self, void* arg);

struct CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint8_t unk14;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

extern "C" CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct* CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor(CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor_Struct* self, uint8_t* arg)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0x10000;
    self->unk14 = 0;
    void* pass = (arg[0x1A] == 0x41) ? arg : nullptr;
    CombatPathingSearchPolicyStandard_Setup_Actor(self, pass);
    return self;
}
}   // namespace ns_CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_ctor

// @f4 0x1410be330
namespace ns_CombatMathUtilities_HalfSpace_ctor_NiPoint3_float {
extern const NiPoint3 NiPoint3_ZERO_2;
extern unsigned int CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType;

template <class T>
class CombatFlagsT {
public:
    CombatFlagsT() : value(0) {}
    T value;
};

namespace CombatMathUtilities {
class Shape {
public:
    Shape(unsigned int type) : usID(0), ucType(static_cast<unsigned char>(type)) {}
    unsigned short usID;
    unsigned char ucType;
    CombatFlagsT<char> Flags;
};

template <class T>
class ShapeT : public Shape {
public:
    ShapeT() : Shape(CombatMathUtilities_ShapeT_CombatMathUtilities_HalfSpace_uiShapeType) {}
};

class Plane {
public:
    Plane() {
        Normal.x = NiPoint3_ZERO_2.x;
        Normal.y = NiPoint3_ZERO_2.y;
        Normal.z = NiPoint3_ZERO_2.z;
    }
    NiPoint3 Normal;
    float fPosition;
};

class HalfSpace : public ShapeT<HalfSpace> {
public:
    HalfSpace(const NiPoint3& arPoint, float afAngle);
    Plane m_Plane;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1410be330
HalfSpace::HalfSpace(const NiPoint3& arPoint, float afAngle) {
    const float x = m_Plane.Normal.x = sinf(afAngle);
    const float y = cosf(afAngle);
    m_Plane.Normal.y = y;
    // Q14: Accumulate the distance and copy the point component by component.
    float distance = x * arPoint.x;
    distance += y * arPoint.y;
    distance += m_Plane.Normal.z * arPoint.z;
    m_Plane.fPosition = distance;
    Point.x = arPoint.x;
    Point.y = arPoint.y;
    Point.z = arPoint.z;
}
}
}   // namespace ns_CombatMathUtilities_HalfSpace_ctor_NiPoint3_float

// @f4 0x1410be450
namespace ns_CombatMathUtilities_Plane_ctor_NiPoint3_float {
// src: Gamebryo (NiPoint3)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO_2;  // NiPoint3::ZERO

// src: Gamebryo (NiPlane: normal and constant, normal . p = constant)
class NiPlane
{
public:
    NiPlane() : normal(NiPoint3_ZERO_2) {}

    NiPoint3 normal;  // 00
    float constant;   // 0c
};

// Builds the vertical plane through a point whose horizontal normal points along a heading angle.
NiPlane CombatMathUtilities_Plane_ctor_NiPoint3_float(const NiPoint3& point, float heading)
{
    NiPlane plane;
    plane.normal.x = sinf(heading);
    plane.normal.y = cosf(heading);
    plane.constant = plane.normal.y * point.y + plane.normal.x * point.x + point.z * plane.normal.z;
    return plane;
}
}   // namespace ns_CombatMathUtilities_Plane_ctor_NiPoint3_float

// @f4 0x1410be4f0
namespace ns_ProjectileLOSCollector_ctor {
class hknpBSWorld;

struct hknpBodyIdDiscriminant;
struct hknpMaterialIdDiscriminant;
typedef hkHandle<unsigned int,0x7fffffff,hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short,0xffff,hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    uint32_t m_hitResult;

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline hknpClosestHitCollector() { hknpClosestHitCollector::reset(); }
    virtual void reset()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_closestHit.reset();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_closestHit;
    hkBool m_hasHit;
};

class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce);
    virtual ~ProjectileLOSCollector();
    virtual void addHit(const hknpCollisionResult& hit);

    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410be4f0
ProjectileLOSCollector::ProjectileLOSCollector(const hknpBSWorld* apWorld, float afProjectileForce)
    : fProjectileForce(afProjectileForce)
{
    pWorld=apWorld;
}
}   // namespace ns_ProjectileLOSCollector_ctor

// @f4 0x1410be5e0
namespace ns_hknpBSCustomCollisionFilter_ctor {
// src: RTTI (vtable ??_7hknpBSCustomCollisionFilter@@6B@)
class hknpBSCustomCollisionFilter
{
public:
    hknpBSCustomCollisionFilter() throw();
    virtual ~hknpBSCustomCollisionFilter() throw();

    uint32_t memSizeAndRefCount;    // 0x08
    uint32_t pad0c;
    uint8_t type;                   // 0x10
    uint8_t pad11[7];
    void* c;                        // 0x18
    uint32_t d;                     // 0x20
    uint8_t e;                      // 0x24
};

hknpBSCustomCollisionFilter::hknpBSCustomCollisionFilter() throw()
{
    memSizeAndRefCount = 0xffff0001;
    type = 4;
    c = 0;
    d = 0;
    e = 0;
}
}   // namespace ns_hknpBSCustomCollisionFilter_ctor

// @f4 0x1410be610
namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_BSFastNavmeshEdgeHandle_float_dtor

// @f4 0x1410be640
namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_CombatMathUtilities_LineSegment_float_dtor

// @f4 0x1410be670
namespace ns_BSTArray_dtor_CombatUtilities {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_CombatUtilities();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_CombatUtilities()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_CombatUtilities

// @f4 0x1410be6a0
namespace ns_BSTArray_dtor_CombatUtilities_2 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_CombatUtilities_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_CombatUtilities_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_CombatUtilities_2

// @f4 0x1410be7e0
namespace ns_CheckMagicFunctor_operator_call {
// src: PC_PDB_2019 0x1410be7e0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESForm
{
public:
    char pad00[0x1a];
    unsigned char ucFormType;   // +0x1a
};

class TESObjectWEAP : public TESForm
{
public:
    char pad1b[0x2cf - 0x1b];
    unsigned char ucWeaponType;   // +0x2cf
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    void* pInstanceData;
};

class EquippedItem
{
public:
    BGSObjectInstance Item;        // +0x00
    const void* pEquipSlot;        // +0x10
    unsigned int EquipIndex;       // +0x18
    void* spData;                  // +0x20
};

class CombatUtilities
{
public:
    static bool IsOffensiveItem(const BGSObjectInstance& arInstance);
};

template <class T>
class CombatFlagsT
{
public:
    bool IsSet(int aiBit) const { return (Flags & (1 << aiBit)) != 0; }
    void Set(int aiBit, bool abValue)
    {
        if (abValue)
            Flags |= 1 << aiBit;
        else
            Flags &= ~(1 << aiBit);
    }
    T Flags;
};

class CheckMagicFunctor
{
public:
    enum
    {
        kCheckSpell = 0,
        kCheckStaff = 1,
        kCheckGrenade = 2,
        kCheckScroll = 3,
        kFound = 31
    };

    BSContainer::ForEachResult operator()(const EquippedItem& arItem);

    CombatFlagsT<int> Flags;
};

BSContainer::ForEachResult CheckMagicFunctor::operator()(const EquippedItem& arItem)
{
    if (CombatUtilities::IsOffensiveItem(arItem.Item)) {
        TESForm* pObject = arItem.Item.pObject;
        switch (pObject->ucFormType) {
        case 0x19:
            Flags.Set(kFound, Flags.IsSet(kCheckSpell));
            break;
        case 0x7b:
            Flags.Set(kFound, Flags.IsSet(kCheckStaff));
            break;
        case 0x1a:
            Flags.Set(kFound, Flags.IsSet(kCheckScroll));
            break;
        case 0x2b:
            Flags.Set(kFound, Flags.IsSet(kCheckGrenade) && static_cast<TESObjectWEAP*>(pObject)->ucWeaponType == 8);
            break;
        }
    }
    return Flags.IsSet(kFound) ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace ns_CheckMagicFunctor_operator_call

// @f4 0x1410be8b0
namespace ns_CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_operator_call {
// Checks the arguments.  src: reasoned name
extern "C" bool CombatPathingSearchPolicyStandard_CanCrossEdge(void* a1, void* a2, void* a3);

// Reports whether the check passes and the mode is not 1 or 2.
// src: reasoned name
bool CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_operator_call(void* a1, void* a2, void* a3, int a4)
{
    if (CombatPathingSearchPolicyStandard_CanCrossEdge(a1, a2, a3) && (unsigned int)(a4 - 1) > 1)
        return true;
    return false;
}
}   // namespace ns_CombatNavmeshUtilities_CheckStraightPathLineOfSightFilter_operator_call

// @f4 0x1410be8e0
namespace ns_ProjectileLOSCollector_scalar_deleting_dtor {
extern const void* const hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI ProjectileLOSCollector; REASONED destroys the object and conditionally releases its storage.
void* DeleteProjectileLOSCollector(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkBaseObject_vftable;
    if (flags & 1) {
        const uint32_t size = 144;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_ProjectileLOSCollector_scalar_deleting_dtor

// @f4 0x1410be920
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
};

struct Elem2_8
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};

unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 0x18);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u8 = (unsigned short)apArg1->u8;
	v1->u10 = apArg1->u10;
	}
	return r0;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_CombatUtilities

// @f4 0x1410be990
namespace ns_BSTArray_AddUninitialized_CombatUtilities {
struct BSTTupleBSFastNavmeshEdgeHandleFloat;  // BSTTuple<BSFastNavmeshEdgeHandle,float>
class ScrapHeap;

// BSTArray<BSTTuple<BSFastNavmeshEdgeHandle,float>, BSScrapArrayAllocator>
struct BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleBSFastNavmeshEdgeHandleFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<BSFastNavmeshEdgeHandle,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatUtilities

// @f4 0x1410be9d0
namespace ns_BSTArray_AddUninitialized_CombatUtilities_2 {
struct BSTTupleCombatMathUtilities_LineSegmentFloat;  // BSTTuple<CombatMathUtilities::LineSegment,float>
class ScrapHeap;

// BSTArray<BSTTuple<CombatMathUtilities::LineSegment,float>, BSScrapArrayAllocator>
struct BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleCombatMathUtilities_LineSegmentFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTTuple<CombatMathUtilities::LineSegment,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_CombatUtilities_2

// @f4 0x1410bea10
namespace ns_BSTArray_Clear_CombatUtilities {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_CombatUtilities(bool enable);
};

void NiCamera::BSTArray_Clear_CombatUtilities(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatUtilities

// @f4 0x1410bea40
namespace ns_BSTArray_Clear_CombatUtilities_2 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_CombatUtilities_2(bool enable);
};

void NiCamera::BSTArray_Clear_CombatUtilities_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_CombatUtilities_2

// @f4 0x1410bead0
namespace ns_TESShout_GetHighestVariationSpell {
extern "C" {
    int32_t TESShout_GetHighestVariation(void* self);
}

struct TESShout_GetHighestVariationSpell_Struct {
    uint8_t unk00[0x70];
    void* data[0x10];
};

extern "C" void* TESShout_GetHighestVariationSpell(TESShout_GetHighestVariationSpell_Struct* self)
{
    int32_t count = TESShout_GetHighestVariation(self);
    uint64_t index = (uint64_t)count * 3;
    return self->data[index];
}
}   // namespace ns_TESShout_GetHighestVariationSpell

// @f4 0x1410beb00
namespace ns_BSTArray_InitialReserve_CombatUtilities {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatUtilities(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatUtilities(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace ns_BSTArray_InitialReserve_CombatUtilities

// @f4 0x1410beb40
namespace ns_BSTArray_InitialReserve_CombatUtilities_2 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_CombatUtilities_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_CombatUtilities_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace ns_BSTArray_InitialReserve_CombatUtilities_2

// @f4 0x1410beb80
namespace ns_BSTArray_MoveItems_CombatUtilities {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* dest, uint32_t count, uint32_t typeSize, uint32_t moveCount, uint32_t unused);
}

void BSTArray_MoveItems_CombatUtilities(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rdx_dest = *(void**)((uint8_t*)param_rcx + 0x8);
    BSTArrayBase* param_rcx_adj = (BSTArrayBase*)((uint8_t*)param_rcx + 0x18);

    BSTArrayBase_MoveItems(param_rcx_adj, param_rdx_dest, param_rdx, param_r8, param_r9, 0x20);
}
}   // namespace ns_BSTArray_MoveItems_CombatUtilities

// @f4 0x1410bec80
namespace ns_BSTArray_RemoveFast_CombatUtilities {
void BSTArray_RemoveFast_CombatUtilities(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x20);
    base->size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_CombatUtilities

// @f4 0x1410bed00
namespace ns_ProjectileLOSCollector_addHit {
// src: PC_PDB_2019, world getter signatures and 32-bit body and motion indices
struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpMotionId
{
    uint32_t m_value;
};

// src: PC_PDB_2019, collision result layout and collector symbols
struct hknpCollisionQueryType
{
    enum Enum { Unknown };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        uint32_t m_shapeKey;
        uint16_t m_materialId;
        uint32_t m_collisionFilterInfo;
        uint64_t m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();
    virtual bool hasHit() const;
    virtual void addHit(const hknpCollisionResult& hit);
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

protected:
    uint32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual void addHit(const hknpCollisionResult& hit);

protected:
    hknpCollisionResult m_hit;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpShape;

// src: reasoned from the body stride, motion index and Havok body symbols
class hknpBody
{
public:
    enum Flags { STATIC = 1, KEYFRAMED = 4 };

    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint16_t m_aabbMin[4];
    uint16_t m_aabbMax[4];
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    uint32_t m_broadPhaseId;
    uint16_t m_materialId;
    uint8_t m_qualityId;
    uint8_t m_shapeSizeDiv16;
    uint32_t m_motionToBodyRotation;
    uint64_t m_userData;
    hkVector4f m_motionToBodyTranslation;
};

// src: reasoned from the inertia and mass load, motion stride and velocity symbols
class hknpMotion
{
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    float m_massFactor;
    float m_maxLinearAcceleration;
    uint32_t m_firstAttachedBodyId;
    uint16_t m_motionPropertiesId;
    uint16_t m_solverId;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;

    __forceinline float getMass() const
    {
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        return mass.getReal();
    }
};

// src: PC_PDB_2019, threaded read and world access symbols
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: reasoned from the scoped read checks around world lookups
    class ScopedReadAccess
    {
    public:
        __forceinline explicit ScopedReadAccess(hknpThreadSafetyCheck* check) : m_check(check)
        {
            m_check->acquireReadAccess();
        }

        __forceinline ~ScopedReadAccess()
        {
            m_check->releaseReadAccess();
        }

    private:
        hknpThreadSafetyCheck* m_check;
    };
};

class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_bodies[static_cast<int>(bodyId.m_value)];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(&m_threadSafetyCheck);
        return m_motions[static_cast<int>(motionId.m_value)];
    }

private:
    std::aligned_storage<0x20 - sizeof(hkReferencedObject), 8>::type m_worldSettings;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0xe0 - 0x20 - sizeof(hkArray<hknpBody>), 8>::type m_bodyManagerState;
    hkArray<hknpMotion> m_motions;
    std::aligned_storage<0x690 - 0xe0 - sizeof(hkArray<hknpMotion>), 8>::type m_simulationState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: RTTI, game-specific Havok world
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019, ScaleGameplayImpulseForce symbol
class TESHavokUtilities
{
public:
    static float ScaleGameplayImpulseForce(float force, uint32_t filterInfo, float mass, bool applyLimit);
};

extern const float fProjectileLOSForceMult_uValue_str;

// src: PC_PDB_2019 0x1410bed00
class ProjectileLOSCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const hknpBSWorld* pWorld;
    float fProjectileForce;
};

// src: PC_PDB_2019 0x1410bed00
void ProjectileLOSCollector::addHit(const hknpCollisionResult& arHit)
{
    if (m_hit.m_fraction > arHit.m_fraction)
    {
        // src: reasoned from the collision filter layer tests
        enum CollisionLayer
        {
            LayerMask = 0x7f,
            Clutter = 4,
            Debris = 29,
            IgnoredLayer = 64
        };

        const uint32_t layer = arHit.m_hitBodyInfo.m_collisionFilterInfo & LayerMask;
        if ((layer == Clutter || layer == Debris) && !(0.0f >= fProjectileForce))
        {
            const hknpBody& body = pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
            if (!(body.m_flags & (hknpBody::STATIC | hknpBody::KEYFRAMED)))
            {
                const float mass = pWorld->getMotion(body.m_motionId).getMass();
                const float scaledForce = TESHavokUtilities::ScaleGameplayImpulseForce(
                    fProjectileForce, arHit.m_hitBodyInfo.m_collisionFilterInfo, mass, true);
                if (!(mass >= fProjectileLOSForceMult_uValue_str * scaledForce))
                    return;
            }
        }

        if (layer != IgnoredLayer)
            hknpClosestHitCollector::addHit(arHit);
    }
}
}   // namespace ns_ProjectileLOSCollector_addHit
