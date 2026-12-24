// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <float.h>
#include "NiRefObject.h"
#include "TESForm.h"
#include "Setting.h"
#include <stdint.h>

// @f4 0x141031540
namespace ns_lambda_31e3f1b4_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_31e3f1b4_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_31e3f1b4_operator_call

// @f4 0x141031570
namespace ns_lambda_d1658369_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d1658369_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_d1658369_operator_call

// @f4 0x1410315b0
namespace ns_lambda_670f9290_operator_call {
// src: PC_PDB_2019 0x1410315b0
// <lambda_670f92901049c0ce28db5d4e4e716452>::operator()
// Game/AI/Combat/CombatGroup.cpp

class __declspec(align(16)) NiPoint3A : public NiPoint3 { public: float w; };

class Actor {
public:
    bool HasLookAtTarget() const;
    float GetAimHeading() const;
    char m_pad00[0xd0];
    NiPoint3A m_aimPoint;   // +0xd0
};

class CombatUtilities {
public:
    static NiPoint3& CalculateHeadingVector(float heading, NiPoint3& out);
};

class BSScrapArrayAllocator {};
template <class T, class Alloc> class BSTArray {
public:
    template <class U> unsigned int Add(U item);
};

extern "C" { extern float fCombatClusterHeadingLookAtTargetWeight_uValue_str; extern float real_3f800000; }

struct Ctx {
    NiPoint3* m_accum;     // +0x00
    NiPoint3* m_hevec;     // +0x08
    void*     m_arr;       // +0x10
    float*    m_floatOut;  // +0x18
};

int lambda(Ctx* ctx, const Actor* actor) {
    float scale = actor->HasLookAtTarget() ? fCombatClusterHeadingLookAtTargetWeight_uValue_str : real_3f800000;
    float heading = actor->GetAimHeading();
    NiPoint3& hp = CombatUtilities::CalculateHeadingVector(heading, *ctx->m_hevec);
    NiPoint3 scaled;
    scaled.x = scale * hp.x;
    scaled.y = scale * hp.y;
    scaled.z = scale * hp.z;
    NiPoint3* acc = ctx->m_accum;
    acc->x += scaled.x; acc->y += scaled.y; acc->z += scaled.z;
    __m128 aimv = _mm_load_ps((const float*)&actor->m_aimPoint);
    ((BSTArray<NiPoint3, BSScrapArrayAllocator>*)ctx->m_arr)->Add(*(NiPoint3A*)&aimv);
    *ctx->m_floatOut += scale;
    return 1;
}
}   // namespace ns_lambda_670f9290_operator_call

// @f4 0x141031730
namespace ns_lambda_509375cc_operator_call {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the second argument, else 0.
uint32_t lambda_509375cc_operator_call(void* owner, NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace ns_lambda_509375cc_operator_call

// @f4 0x141031750
namespace ns_lambda_509375cc_helper_func_cdecl {
class NegatedCheckSubject;
bool TESObjectREFR_IsCellAttached(NegatedCheckSubject* subject);   // the check

// src: the function's name is not known. Returns 1 when TESObjectREFR_IsCellAttached fails for the argument, else 0.
uint32_t lambda_509375cc_helper_func_cdecl(NegatedCheckSubject* subject)
{
    return TESObjectREFR_IsCellAttached(subject) ? 0 : 1;
}
}   // namespace ns_lambda_509375cc_helper_func_cdecl

// @f4 0x141031790
namespace ns_lambda_204d168a_operator_call {
struct Object {
    void* unk00;
    long refCount;
};

struct Pointer {
    Object* object;

    explicit Pointer(Object* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->refCount);
    }
};

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BigObject {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    ArrayHolder arrayHolder;
};

struct Intermediate {
    BigObject* big;
};

struct Container {
    Intermediate* intermediate;
};

int lambda_204d168a_operator_call(Container* container, Object* object)
{
    ArrayHolder* holder = &container->intermediate->big->arrayHolder;
    uint32_t capacity = holder->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&holder->allocator);
    uint32_t index = holder->base.AddUninitialized(allocator, capacity, sizeof(Pointer));
    if (index != uint32_t(-1))
        new (static_cast<Pointer*>(holder->allocator.data) + index) Pointer(object);
    return 1;
}
}   // namespace ns_lambda_204d168a_operator_call

// @f4 0x141031830
namespace ns_lambda_4fa3c3eb_operator_call {
namespace BSContainer {
enum ForEachResult {
    kForEachResult_Stop = 0,
    kForEachResult_Continue = 1
};
}

class CombatCluster {
public:
    CombatCluster* Clone() const;
};

class CombatMember {
public:
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint16_t unk0C;
    uint8_t cFlags;
    uint8_t unk0F;
    CombatCluster* pCluster;

    void SetCluster(CombatCluster* apCluster, bool abFlag);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class CombatGroupArray : public Allocator, public BSTArrayBase {
public:
    typedef T* iterator;
    typedef const T* const_iterator;

    T* QBuffer() { return static_cast<T*>(data); }
    const T* QBuffer() const { return static_cast<const T*>(data); }

    iterator begin() { return !size ? 0 : static_cast<T*>(data); }
    iterator end() { return !size ? 0 : static_cast<T*>(data) + size; }
    const_iterator begin() const { return !size ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return !size ? 0 : static_cast<const T*>(data) + size; }

    uint32_t Add(const T& arItem) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kAlloc(this);
        uint32_t uiIndex = AddUninitialized(kAlloc, capacity, sizeof(T));
        if (uiIndex != static_cast<uint32_t>(-1)) {
            T* pSlot = &QBuffer()[uiIndex];
            if (pSlot) {
                *pSlot = arItem;
            }
        }
        return uiIndex;
    }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& arFunc) {
        BSContainer::ForEachResult eResult = BSContainer::kForEachResult_Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
            eResult = arFunc(*it);
            if (eResult != BSContainer::kForEachResult_Continue) {
                break;
            }
        }
        return eResult;
    }
};

class CombatGroup {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    CombatGroupArray<CombatMember> kMembers;
    uint64_t unk38;
    CombatGroupArray<CombatCluster*> kClusters;

    template <class Func>
    BSContainer::ForEachResult ForEachCombatMemberInCluster(const CombatCluster& arCluster, const Func& arFunc) {
        return kMembers.ForEach([&](CombatMember& arMember) -> BSContainer::ForEachResult {
            if (arMember.pCluster == &arCluster) {
                return arFunc(arMember);
            }
            return BSContainer::kForEachResult_Continue;
        });
    }
};

struct lambda_80bedc4142502cd45a70591b3b570531;

BSContainer::ForEachResult lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember);

struct lambda_80bedc4142502cd45a70591b3b570531 {
    uint32_t& ruinewClusterIndex;
    CombatGroup*& rpNewGroup;
    const CombatCluster& rCluster;

    lambda_80bedc4142502cd45a70591b3b570531(uint32_t& aruinewClusterIndex, CombatGroup*& arpNewGroup, const CombatCluster& arCluster)
        : ruinewClusterIndex(aruinewClusterIndex), rpNewGroup(arpNewGroup), rCluster(arCluster) {}

    BSContainer::ForEachResult operator()(CombatMember& arMember) const {
        return lambda_80bedc41_operator_call(this, arMember);
    }
};

// Inner lambda body (0x141031910): clones the cluster on first use and assigns the member to it.
BSContainer::ForEachResult lambda_80bedc41_operator_call(const lambda_80bedc4142502cd45a70591b3b570531* apClosure, CombatMember& arMember) {
    if (apClosure->ruinewClusterIndex == static_cast<uint32_t>(-1)) {
        apClosure->ruinewClusterIndex = apClosure->rpNewGroup->kClusters.Add(apClosure->rCluster.Clone());
    }
    arMember.SetCluster(apClosure->rpNewGroup->kClusters.QBuffer()[apClosure->ruinewClusterIndex], (arMember.cFlags & 1) != 0);
    return BSContainer::kForEachResult_Continue;
}

// src: PC_PDB_2019 0x141031830
struct lambda_4fa3c3ebb54ded6793b2d8c893a22543 {
    CombatGroup*& rpNewGroup;

    BSContainer::ForEachResult operator()(const CombatCluster& arCluster) const;
};

// src: PC_PDB_2019 0x141031830
BSContainer::ForEachResult lambda_4fa3c3ebb54ded6793b2d8c893a22543::operator()(const CombatCluster& arCluster) const {
    uint32_t uinewClusterIndex = static_cast<uint32_t>(-1);
    rpNewGroup->ForEachCombatMemberInCluster(arCluster, lambda_80bedc4142502cd45a70591b3b570531(uinewClusterIndex, rpNewGroup, arCluster));
    return BSContainer::kForEachResult_Continue;
}
}   // namespace ns_lambda_4fa3c3eb_operator_call

// @f4 0x1410318d0
namespace ns_lambda_1b847252_operator_call {
void CombatGroup_CopyTarget(void* object);

// Visitor step: passes the object the entry points to on, and asks to keep going.
uint32_t lambda_1b847252_operator_call(void*** entry)
{
    CombatGroup_CopyTarget(**entry);
    return 1;
}
}   // namespace ns_lambda_1b847252_operator_call

// @f4 0x141031910
namespace ns_lambda_80bedc41_operator_call {
// What a visitor tells the iteration.  src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A group of combat members close to each other; reference counted at 0x08.  src: PC_PDB_2019 CombatCluster
class CombatCluster {
public:
    virtual ~CombatCluster();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    // src: f4decomp_symbols.json (CombatCluster::Clone)
    CombatCluster* Clone() const;

    uint32_t uiRefCount;
};

// A counted reference to a cluster.  src: PC_PDB_2019 NiPointer<CombatCluster>
class Unknown_ClusterPtr {
public:
    Unknown_ClusterPtr(CombatCluster* apObject)
    {
        m_pObject = apObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    operator CombatCluster*() const { return m_pObject; }

    CombatCluster* m_pObject;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 CombatGroup (field types)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

};

// A BSTArray<NiPointer<CombatCluster> > on the heap allocator.  src: PC_PDB_2019 CombatGroup::ClusterArray
class Unknown_ClusterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_ClusterPtr& operator[](uint32_t index) { return static_cast<Unknown_ClusterPtr*>(data)[index]; }

    uint32_t Add(CombatCluster* const& apCluster)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_ClusterPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_ClusterPtr*>(data) + index) Unknown_ClusterPtr(apCluster);
        }
        return index;
    }
};

// src: PC_PDB_2019 CombatActor
class CombatActor {
public:
    uint32_t hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
};

// src: PC_PDB_2019 CombatMember
class CombatMember : public CombatActor {
public:
    // src: f4decomp_symbols.json (CombatMember::SetCluster)
    void SetCluster(CombatCluster* apCluster, bool abFlag);

    CombatCluster* spCluster;
};

class CombatTarget;
class CombatGroupDetectionListener;

// src: PC_PDB_2019 CombatGroup
class CombatGroup {
public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget*> TargetArray;
    BSTArray<CombatMember> MemberArray;
    CombatGroupDetectionListener* spDetectionListener;
    Unknown_ClusterArray ClusterArray;
};

// A lambda of CombatGroup that puts members into a clone of a cluster, added on first use.  src: PC_PDB_2019 0x141031910
struct Unknown_Lambda {
    BSContainer::ForEachResult lambda_80bedc41_operator_call(CombatMember& arMember) const;

    uint32_t* puiClusterIndex;
    CombatGroup** ppGroup;
    const CombatCluster* pCluster;
};

BSContainer::ForEachResult Unknown_Lambda::lambda_80bedc41_operator_call(CombatMember& arMember) const
{
    uint32_t uiIndex = *puiClusterIndex;
    *puiClusterIndex = uiIndex == 0xffffffff ? (*ppGroup)->ClusterArray.Add(pCluster->Clone()) : uiIndex;
    arMember.SetCluster((*ppGroup)->ClusterArray[*puiClusterIndex], ((arMember.Flags >> 16) & 1) != 0);
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_80bedc41_operator_call

// @f4 0x141031a00
namespace ns_CalculateModifiedAttackLocation {
extern __m128 DirectX_g_XMInfinity;
extern __m128 DirectX_g_XMMask3;

struct PackedFloat4 {
  __m128 value;
  PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
  operator __m128() const { return value; }
};

template <int order> static __m128 permute(PackedFloat4 v) {
  return _mm_shuffle_ps(v, v, order);
}

struct BasisDirection {
  union {
    __m128 v;
    float xyz[4];
  };

  static BasisDirection fromXYZ(float x, float y, float z) {
    BasisDirection p;
    p.xyz[0] = x;
    p.xyz[1] = y;
    p.xyz[2] = z;
    return p;
  }
  __m128 get() const { return _mm_load_ps(xyz); }
  void put(__m128 value) { v = value; }
  BasisDirection &normalize() {
    __m128 direction = get();
    PackedFloat4 squares = _mm_mul_ps(direction, direction);
    PackedFloat4 yz = permute<0x99>(squares);
    PackedFloat4 sum = _mm_add_ss(squares, yz);
    sum = _mm_add_ss(sum, permute<0x55>(yz));
    __m128 length = _mm_sqrt_ps(permute<0>(sum));
    __m128 unit = _mm_div_ps(direction, length);
    __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
    unit = _mm_and_ps(unit, nonzero);
    v = _mm_and_ps(unit, finite);
    return *this;
  }
  BasisDirection crossFrom(const BasisDirection &other) const {
    PackedFloat4 azxy = permute<0xd2>(v);
    PackedFloat4 byzx = permute<0xc9>(other.v);
    __m128 ayzx = permute<0xd2>(azxy);
    __m128 bzxy = permute<0xc9>(byzx);
    __m128 positive = _mm_mul_ps(azxy, byzx);
    __m128 negative = _mm_mul_ps(ayzx, bzxy);
    BasisDirection result;
    result.v = _mm_and_ps(_mm_sub_ps(positive, negative), DirectX_g_XMMask3);
    return result;
  }
};

struct Location {
  float x, y, z;
  Location() {}
  Location(float x, float y, float z) : x(x), y(y), z(z) {}
  Location(const Location &p) : x(p.x), y(p.y), z(p.z) {}
  Location operator+(const Location &p) const {
    return Location(x + p.x, y + p.y, z + p.z);
  }
  BasisDirection packed() const { return BasisDirection::fromXYZ(x, y, z); }
};
extern const Location NiPoint3_UNIT_Z, NiPoint3_ZERO_2;
extern float fCombatDetectionAttackLocationConfirmedOffsetMin_uValue_str, fCombatDetectionAttackLocationConfirmedOffsetMax_uValue_str, fCombatDetectionAttackLocationVisualOffsetMin_uValue_str, fCombatDetectionAttackLocationVisualOffsetMax_uValue_str,
    fCombatDetectionAttackLocationSoundOffsetMin_uValue_str, fCombatDetectionAttackLocationSoundOffsetMax_uValue_str;
extern float BSRandom_Float(float, float);
extern unsigned BSRandom_UnsignedInt_void();
struct DetectionState {
  unsigned state[3], flags;
  bool exact() const { return ((flags >> 16) & 1) != 0; }
  bool confirmed() const { return ((flags >> 21) & 1) != 0; }
};
struct Observer {
  unsigned char referenceData[0xd0];
  Location position;
};
static float detectionOffsetRadius(const DetectionState &state, bool visual) {
  if (state.exact())
    return 0.0f;
  if (state.confirmed()) {
    if (visual)
      return BSRandom_Float(fCombatDetectionAttackLocationConfirmedOffsetMin_uValue_str, fCombatDetectionAttackLocationConfirmedOffsetMax_uValue_str);
  } else {
    if (visual)
      return BSRandom_Float(fCombatDetectionAttackLocationVisualOffsetMin_uValue_str, fCombatDetectionAttackLocationVisualOffsetMax_uValue_str);
  }
  return BSRandom_Float(fCombatDetectionAttackLocationSoundOffsetMin_uValue_str, fCombatDetectionAttackLocationSoundOffsetMax_uValue_str);
}
// src: CombatDetectionAttackLocation confirmed, visual, and sound offset
// settings
Location GetCombatDetectionAttackLocation(const Observer &observer,
                                          const DetectionState &state,
                                          const Location &location,
                                          bool visual) {
  float distance = detectionOffsetRadius(state, visual);
  Location calculated;
  bool hasOffset = false;
  if (distance > 0.0f) {
    if (BSRandom_UnsignedInt_void() >= 0x7fffffffU)
      distance = -distance;
    BasisDirection up = NiPoint3_UNIT_Z.packed();
    BasisDirection dir = BasisDirection::fromXYZ(
        location.x - observer.position.x, location.y - observer.position.y,
        location.z - observer.position.z);
    BasisDirection side = up.crossFrom(dir);
    side.normalize();
    side.put(_mm_mul_ps(side.get(), _mm_set1_ps(distance)));

    calculated = Location(side.xyz[0], side.xyz[1], side.xyz[2]);
    hasOffset = true;
  }
  return location + (hasOffset ? Location(calculated) : NiPoint3_ZERO_2);
}
}   // namespace ns_CalculateModifiedAttackLocation

// @f4 0x141031c40
namespace ns_lambda_65dba650_operator_call {
struct TESObjectREFR;

struct Radius
{
    float radius;
};

struct Array
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase entries;
};

struct Entry
{
    TESObjectREFR* refr;
    float distance;
};

struct WorldLocation
{
    uint8_t data[0x20];
};

struct Functor
{
    void* vtable;
    BSScrapArrayAllocator* allocator;
};

extern "C" unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern "C" void* TESObjectREFR_GetWorldLocation(void*, void*);
extern "C" float BGSWorldLocation_GetDistanceSquared(void*, void*);
extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase*, const Functor*, void*, uint32_t, uint32_t, uint32_t);

class Lambda
{
public:
    int lambda_65dba650_operator_call(TESObjectREFR* refr);

private:
    void* mLocation;
    Radius* mRadius;
    Array* mArray;
};

int Lambda::lambda_65dba650_operator_call(TESObjectREFR* refr)
{
    union
    {
        WorldLocation location;
        Functor functor;
    } scratch;

    void* worldResult = TESObjectREFR_GetWorldLocation(refr, &scratch.location);
    float distance = BGSWorldLocation_GetDistanceSquared(mLocation, worldResult);
    float radius = mRadius->radius;
    if (!(distance >= radius * radius))
    {
        Array* array = mArray;
        int low = 0;
        int index = -1;
        uint32_t count = array->entries.size;
        if (count == 0)
        {
            index = low;
        }
        else
        {
            int high = (int)(count - 1);
            if (high >= 0)
            {
                while (low <= high && index == -1)
                {
                    int mid = low + ((high - low) >> 1);
                    Entry* entry = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)mid << 4));
                    if (!(distance > entry->distance))
                    {
                        if (entry->distance > distance)
                            high = mid - 1;
                        else
                            index = mid;
                    }
                    else
                    {
                        low = mid + 1;
                    }
                }
            }
            if (index == -1)
            {
                index = low;
                if (index == -1)
                    return 1;
            }
        }

        uint32_t capacity = array->allocator.capacity;
        void* items = array->allocator.data;
        (&scratch.functor.vtable)[0] = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        scratch.functor.allocator = &array->allocator;
        if (BSTArrayBase_InsertUninitialized(&array->entries, &scratch.functor, items, capacity, (uint32_t)index, sizeof(Entry)))
        {
            Entry* inserted = (Entry*)((uint8_t*)array->allocator.data + ((uint64_t)(uint32_t)index << 4));
            if (inserted != 0)
            {
                inserted->distance = distance;
                inserted->refr = refr;
            }
        }
        return 1;
    }
    return 1;
}
}   // namespace ns_lambda_65dba650_operator_call

// @f4 0x141031d90
namespace ns_lambda_e6dfab52_operator_call {
struct Object
{
    void** unknown000;
    void** unknown008;
};

bool CombatUtilities_IsActorFightingTarget(void* target, void* source);

bool lambda_e6dfab52_operator_call(Object* object, void* target)
{
    if (CombatUtilities_IsActorFightingTarget(target, *object->unknown000))
        *object->unknown008 = target;
    return *object->unknown008 == 0;
}
}   // namespace ns_lambda_e6dfab52_operator_call

// @f4 0x141031e00
namespace ns_lambda_4fc54297_operator_call {
struct Object
{
    void** unknown000;
    void** unknown008;
};

bool CombatUtilities_IsActorEngagingTarget(void* target, void* source);

bool lambda_4fc54297_operator_call(Object* object, void* target)
{
    if (CombatUtilities_IsActorEngagingTarget(target, *object->unknown000))
        *object->unknown008 = target;
    return *object->unknown008 == 0;
}
}   // namespace ns_lambda_4fc54297_operator_call

// @f4 0x141031e60
namespace ns_lambda_22b9f726_operator_call {
// Tests whether the object behind the handle is ready.  src: reasoned name
extern "C" bool Actor_IsInCombatWithActor(void* object, void* arg2);

// Returns true when the readiness test fails.  src: reasoned name
int lambda_22b9f726_operator_call(void** self, void* arg2)
{
    return !Actor_IsInCombatWithActor(*self, arg2);
}
}   // namespace ns_lambda_22b9f726_operator_call

// @f4 0x141031ea0
namespace ns_lambda_5a3e80a7_operator_call {
struct Object
{
    void* unknown000;
    const float* value;
};

bool Actor_IsPointInAimCone(void* other, void* field, float value);

int lambda_5a3e80a7_operator_call(Object* object, void* other)
{
    return !Actor_IsPointInAimCone(other, object->unknown000, *object->value);
}
}   // namespace ns_lambda_5a3e80a7_operator_call

// @f4 0x141031ef0
namespace ns_lambda_1bf19838_operator_call {
extern "C" bool Actor_IsPointInViewCone(void* actor, void* position, float radius);

struct CheckContext {
    void* position;
    float* radius;
};

int lambda_1bf19838_operator_call(CheckContext* context, void* actor)
{
    return !Actor_IsPointInViewCone(actor, context->position, *context->radius);
}
}   // namespace ns_lambda_1bf19838_operator_call

// @f4 0x141031f40
namespace ns_lambda_6fa026e4_operator_call {
// Actor::IsPointInHeadingCone (Actor_IsPointInHeadingCone_NiPoint3_float)  // src: PDB 1.10.155
char Actor_IsPointInHeadingCone_NiPoint3_float(void* aActor, void* aPoint, float aAngle);

// Capture state of the CombatGroup heading-cone test lambda  // src: PDB 1.10.155
struct HeadingConeCapture
{
    void* origin;
    const float* angle;
};

// src: PDB 1.10.155 <lambda_6fa026e45f74ffd9857b89c68f14fa73>::operator()
int lambda_6fa026e4_operator_call(HeadingConeCapture* aState, void* aActor)
{
    return !Actor_IsPointInHeadingCone_NiPoint3_float(aActor, aState->origin, *aState->angle);
}
}   // namespace ns_lambda_6fa026e4_operator_call

// @f4 0x141031f70
namespace ns_lambda_1afd16f6_operator_call {
struct VisitedObject;

// Whether a visit should go on to the next item.
enum VisitControl
{
    kVisitStop = 0,
    kVisitContinue = 1
};

void Actor_NotifyCombatStateChanged(VisitedObject* object, uint32_t count);

// Visitor that applies a count of one to every object it is shown.
struct SetFlagVisitor
{
    VisitControl lambda_1afd16f6_operator_call(VisitedObject* object);
};

// Applies a count of one to the object and keeps visiting.
VisitControl SetFlagVisitor::lambda_1afd16f6_operator_call(VisitedObject* object)
{
    Actor_NotifyCombatStateChanged(object, 1);
    return kVisitContinue;
}
}   // namespace ns_lambda_1afd16f6_operator_call

// @f4 0x141031fa0
namespace ns_lambda_1afd16f6_helper_func_cdecl {
void Actor_NotifyCombatStateChanged(void*, int);

int lambda_1afd16f6_helper_func_cdecl(void* apArg1)
{
    Actor_NotifyCombatStateChanged(apArg1, 1);
    return 1;
}
}   // namespace ns_lambda_1afd16f6_helper_func_cdecl

// @f4 0x141031fd0
namespace ns_lambda_9773eb97_operator_call {
void Actor_NotifyCombatStateChanged(void*, int);

int lambda_9773eb97_operator_call(void* apArg1, void* apArg2)
{
    Actor_NotifyCombatStateChanged(apArg2, 2);
    return 1;
}
}   // namespace ns_lambda_9773eb97_operator_call

// @f4 0x141032000
namespace ns_lambda_9773eb97_helper_func_cdecl {
void Actor_NotifyCombatStateChanged(void*, int);

int lambda_9773eb97_helper_func_cdecl(void* apArg1)
{
    Actor_NotifyCombatStateChanged(apArg1, 2);
    return 1;
}
}   // namespace ns_lambda_9773eb97_helper_func_cdecl

// @f4 0x141032050
namespace ns_lambda_69579594_operator_call {
struct WorldPoint
{
    float x;
    float y;
    float z;
    const void* worldspace;
};

struct Scale3
{
    float x;
    float y;
    float z;
};

struct PointQuery
{
    const WorldPoint* origin;
    const Scale3* scale;
};

union StoredFloat
{
    uint32_t bits;
    float value;
};

struct PointCandidate
{
    uint8_t recordState[0x0c];
    uint32_t flags;
    uint64_t key;
    WorldPoint first;
    uint8_t routingState[0x48];
    WorldPoint second;
    uint8_t cachedState[0x20];
    StoredFloat firstScore;
    StoredFloat secondScore;
};

extern float fCombatSearchLocationInvestigateDistance_uValue_str;
float BGSWorldLocation_GetModifiedDistanceSquared(const WorldPoint* candidate, const WorldPoint* origin, const Scale3* scale);

uint32_t lambda_69579594_operator_call(const PointQuery* query, PointCandidate* candidate)
{
    StoredFloat firstScore;
    StoredFloat secondScore;
    firstScore.bits = candidate->firstScore.bits;
    secondScore.bits = candidate->secondScore.bits;
    const WorldPoint* closest = firstScore.value > secondScore.value ? &candidate->first : &candidate->second;
    const float radius = fCombatSearchLocationInvestigateDistance_uValue_str;
    const float distanceSquared = BGSWorldLocation_GetModifiedDistanceSquared(closest, query->origin, query->scale);
    if (!(distanceSquared >= radius * radius))
    {
        candidate->flags |= 0x400000;
    }
    return 1;
}
}   // namespace ns_lambda_69579594_operator_call

// @f4 0x1410320e0
namespace ns_lambda_abdbd35d_operator_call {
struct Arg1;
struct Object;
struct Type2_0;

struct Arg1
{
	char pad00[0x328];
	unsigned __int64 u328;
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	char pad00[0x24];
	float f24;
};

unsigned char Actor_CanMove(Arg1*);
unsigned char CombatController_CheckMovement_BGSWorldLocation_float(unsigned __int64, Type2_0*, float);

unsigned int lambda_abdbd35d_operator_call(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = Actor_CanMove(apArg1);
	if ((unsigned char)r0)
	{
	unsigned __int64 v0 = apArg1->u328;
	if (v0)
	{
	unsigned __int64 v1 = r0;
	unsigned char r1 = CombatController_CheckMovement_BGSWorldLocation_float(v0, apThis->p0, apThis->p0->f24);
	unsigned __int64 v2 = r1;
	if ((unsigned char)v2)
	{
	return 0;
	}
	}
	}
	return 1;
}
}   // namespace ns_lambda_abdbd35d_operator_call

// @f4 0x141032140
namespace ns_lambda_fb071d15_operator_call {
struct Actor
{
    char pad00[8];
    void* link;         // 0x08
    float x;            // 0x10
    float y;            // 0x14
    float z;            // 0x18
};

extern float fCombatClusterDistanceMultSharedCluster_uValue_str;
extern float fCombatClusterDistanceMultDefault_uValue_str;
extern float fCombatClusterDistanceMultDoubleCluster_uValue_str;
extern float fCombatClusterDistanceMultSingleCluster_uValue_str;

float lambda_fb071d15_operator_call(void* self, Actor* a, Actor* b)
{
    float scale;
    if (a->link == b->link)
        scale = a->link ? fCombatClusterDistanceMultSharedCluster_uValue_str : fCombatClusterDistanceMultDefault_uValue_str;
    else if (a->link && b->link)
        scale = fCombatClusterDistanceMultDoubleCluster_uValue_str;
    else
        scale = fCombatClusterDistanceMultSingleCluster_uValue_str;
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;
    return (dy * dy + dx * dx + dz * dz) * scale * scale;
}
}   // namespace ns_lambda_fb071d15_operator_call

// @f4 0x1410321d0
namespace ns_lambda_fb071d15_helper_func_cdecl {
void lambda_fb071d15_operator_call(int, void*, void*);

void lambda_fb071d15_helper_func_cdecl(void* apArg1, void* apArg2)
{
    lambda_fb071d15_operator_call(0, apArg1, apArg2);
}
}   // namespace ns_lambda_fb071d15_helper_func_cdecl

// @f4 0x1410321f0
namespace ns_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember {
// lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember: returns the address of lambda_fb071d15_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void lambda_fb071d15_helper_func_cdecl();
void* lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember(void* self) { return (void*)&lambda_fb071d15_helper_func_cdecl; }
}   // namespace ns_lambda_fb071d15_operator_cast_float_cdecl_ClusterMember_ClusterMember

// @f4 0x141032200
namespace ns_lambda_84f4f54c_operator_call {
// A plain element of the array.
struct Element {
    uint64_t unk00;
};

// An array of plain elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and keeps the storage.
    void clear()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            size = 0;
        }
    }
};

struct Entry {
    uint64_t unk00;
    uint64_t unk08;
    ElementArray items;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    float bestDistance;
};

struct EntryResetter {
    uint32_t lambda_84f4f54c_operator_call(Entry* entry);
};

// Resets an entry: empties its item array and puts its best distance back to the largest float. Always returns 1
// so the walk goes on.
uint32_t EntryResetter::lambda_84f4f54c_operator_call(Entry* entry)
{
    entry->items.clear();
    entry->bestDistance = FLT_MAX;
    return 1;
}
}   // namespace ns_lambda_84f4f54c_operator_call

// @f4 0x141032230
namespace ns_lambda_84f4f54c_helper_func_cdecl {
// src: reasoned name. Conditional counter reset, always a float reset, return 1.
struct S
{
    char pad00[0x10];     // 0
    void* field10;        // 0x10
    char pad18[8];        // 0x18
    int field20;          // 0x20
    char pad24[0x6c];     // 0x24
    volatile float field90;  // 0x90 - volatile member pins store order
};

int lambda_84f4f54c_helper_func_cdecl(S* self)
{
    if (self->field10)
        self->field20 = 0;
    self->field90 = 3.4028234663852886e38f;
    return 1;
}
}   // namespace ns_lambda_84f4f54c_helper_func_cdecl

// @f4 0x141032260
namespace ns_lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64 {
// lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64: returns the address of lambda_84f4f54c_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void lambda_84f4f54c_helper_func_cdecl();
void* lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64(void* self) { return (void*)&lambda_84f4f54c_helper_func_cdecl; }
}   // namespace ns_lambda_84f4f54c_operator_enum_BSContainer_ForEachResult_cdecl_CombatCluster_ptr64

// @f4 0x141032270
namespace ns_lambda_985c6bee_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_985c6bee_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_985c6bee_ctor

// @f4 0x141032290
namespace ns_lambda_985c6bee_operator_call {
// src: PC_PDB_2019 0x141032290

class Actor;
class CombatMember;
class BSScrapArrayAllocator;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    bool IsFleeing();
};

template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject) {
        if (m_pObject) _InterlockedIncrement(&m_pObject->m_refObject.m_refCount);
    }
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
    T* operator->() const throw() { return m_pObject; }
};

static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <unsigned B, unsigned S>
class BSUntypedPointerHandle {
public:
    unsigned int bits;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    H h;
};

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    T* spObject;
    T* pObject;
    CombatHandlePtr(T* p) throw() : spObject(p), pObject(p) {}
    CombatHandlePtr(const CombatHandlePtr& o) throw() : spObject(o.spObject), pObject(o.pObject) {}
};

class CombatMember {
public:
    BSPointerHandle<Actor> m_handle;
};

struct CombatStrengthActorData {
    char pad[0x10];
    float fStrength;
    char pad2[0x4];
};

template <class T, class Allocator>
class BSTArray {
public:
    void* pScrapHeap;
    T* data;
    uint32_t capacity;
    uint32_t size;

    template <class A1, class A2>
    unsigned int Add(A1 a1, A2 a2);
};

class CombatGroup {
public:
    char pad[0x80];
    float fMemberTotalHealth;
};

struct LambdaState {
    BSTArray<CombatStrengthActorData, BSScrapArrayAllocator>* m_pArray;
    CombatGroup* m_pGroup;
};

// src: PC_PDB_2019 0x141032290
int lambda_985c6bee_operator_call(LambdaState* aState, CombatMember* arMember)
{
    BSPointerHandle<Actor> handle = arMember->m_handle;
    NiPointer<Actor> spmember;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spmember);
    Actor* member = spmember.m_pObject;
    if (member) {
        if (!member->IsFleeing()) {
            _InterlockedIncrement(&member->m_refObject.m_refCount);
            member = spmember.m_pObject;
            unsigned int idx = aState->m_pArray->Add<CombatMember*, CombatHandlePtr<Actor> >(
                arMember, CombatHandlePtr<Actor>(member));
            aState->m_pGroup->fMemberTotalHealth += aState->m_pArray->data[idx].fStrength;
        }
        releaseActor(member);
    }
    return 1;
}
}   // namespace ns_lambda_985c6bee_operator_call

// @f4 0x141032380
namespace ns_lambda_23519efa_operator_call {
typedef uint64_t code_t(...);

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);
unsigned char Actor_IsFleeing(uint64_t);
uint32_t BSTArray_Add_CombatTarget_CombatHandlePtr_Actor(int64_t a1, uint64_t a2, int64_t* __restrict a3);

int lambda_23519efa_operator_call(int64_t* a1, int32_t* __restrict a2)
{
    uint64_t l6;
    int i2;
    unsigned char c4;
    uint32_t h10[2];
    uint32_t u5;
    uint64_t s28[2];
    int64_t s18[2];

    h10[0] = *a2;
    s28[0] = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint64_t)(h10), (uint64_t)(s28));
    l6 = s28[0];
    if (0 != s28[0]) {
        c4 = Actor_IsFleeing(s28[0]);
        if (c4 == 0) {
            _InterlockedIncrement((long*)(0x28u + l6));
            l6 = s28[0];
            s18[0] = l6;
            s18[1] = l6;
            u5 = BSTArray_Add_CombatTarget_CombatHandlePtr_Actor(*a1, (uint64_t)(a2), s18);
            *(float*)(0x8c + a1[1]) =
                *(float*)(*(int64_t*)(*a1 + 8) + 0x10 + (uint64_t)u5 * 0x18) +
                *(float*)(a1[1] + 0x8c);
        }
        int64_t* sub90 = (int64_t*)(0x20 + l6);
        i2 = _InterlockedExchangeAdd((long*)(1 + sub90), -0x1);
        if (0 == (i2 - 1U & 0x3ff)) {
            (**(code_t**)(*sub90 + 8))(sub90);
        }
    }
    return 1;
}
}   // namespace ns_lambda_23519efa_operator_call

// @f4 0x141032460
namespace ns_lambda_fdf37047_operator_call {
// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiMoveCount = (size - auiIndex - auiCount) < auiCount ? (size - auiIndex - auiCount) : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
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

    T* m_pObject;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

enum ACTOR_COMBAT_STATE
{
    ACTOR_COMBAT_STATE_NONE = 0,
    ACTOR_COMBAT_STATE_COMBAT = 1,
    ACTOR_COMBAT_STATE_SEARCHING = 2,
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    bool IsFleeing() throw();
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

// An actor looked up from its handle, kept alive while held.
class ActorPtr
{
public:
    explicit ActorPtr(BSPointerHandle<Actor> ahActor)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spActor);
        pActor = spActor;
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatMember, 24 bytes: the actor handle first, then its two strength values; field names assumed)
struct CombatMember
{
    BSPointerHandle<Actor> hActor;
    float fAttackStrength;    // 0x04
    float fDefendStrength;    // 0x08
    char cData0C[0x0c];
};

// src: PC_PDB_2019 (CombatGroup: the group's strengths at 0x84 and 0x88; field names assumed)
class CombatGroup
{
public:
    char cData00[0x84];
    float fAttackStrength;    // 0x84
    float fDefendStrength;    // 0x88
};

// The functor that adds the strength of every member that is not fleeing to the group's.
struct AddMemberStrengthFunctor
{
    BSContainer::ForEachResult lambda_fdf37047_operator_call(CombatMember& arMember) const;

    CombatGroup* pGroup;
};

// src: reasoned from the code 0x141032460
BSContainer::ForEachResult AddMemberStrengthFunctor::lambda_fdf37047_operator_call(CombatMember& arMember) const
{
    ActorPtr spmember(arMember.hActor);
    if (spmember && !spmember->IsFleeing())
    {
        pGroup->fAttackStrength += arMember.fAttackStrength;
        pGroup->fDefendStrength += arMember.fDefendStrength;
    }
    return BSContainer::Continue;
}
}   // namespace ns_lambda_fdf37047_operator_call

// @f4 0x141032520
namespace ns_lambda_3ae5a63b_operator_call {
// src: PC_PDB_2019 0x141032520

class Actor;
struct BSHandleRefObject { void** m_vtable; volatile long m_refCount; };
class Actor {
public:
    uint8_t pad0[0x20];
    BSHandleRefObject m_refObject;
    uint8_t pad1[0x60];
    float m_f0x90;
    float m_f0x94;
};
template <class T>
class __declspec(align(16)) NiPointer {
public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};
static inline void releaseActor(Actor* p) throw() {
    BSHandleRefObject* rc = &p->m_refObject;
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}
struct BSPointerHandle { unsigned int m_bits; };
extern "C" {
    bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(BSPointerHandle& aHandle, NiPointer<Actor>& aOut);
    bool Actor_IsFleeing(Actor* aThis);
}
struct LambdaState { Actor* m_pActor; };
struct CombatTarget {
    BSPointerHandle m_handle;
    float m_f0x4;
    float m_f0x8;
};

// src: PC_PDB_2019 0x141032520
int lambda_3ae5a63b_operator_call(LambdaState* aState, CombatTarget const* arCombatTarget)
{
    BSPointerHandle handle = arCombatTarget->m_handle;
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, sptarget);
    Actor* target = sptarget.m_pObject;
    if (target) {
        if (!Actor_IsFleeing(target)) {
            aState->m_pActor->m_f0x90 += arCombatTarget->m_f0x4;
            aState->m_pActor->m_f0x94 += arCombatTarget->m_f0x8;
        }
        releaseActor(target);
    }
    return 1;
}
}   // namespace ns_lambda_3ae5a63b_operator_call

// @f4 0x1410325e0
namespace ns_lambda_9bc4a40e_operator_call {
class CombatSearchLocation
{
public:
    float GetScore() const;
    bool QFlag0() const { return (ucFlags & 1) != 0; }
    char pad00[0x18];
    uint32_t uiTargetID;
    int32_t eType;
    char pad20[8];
    unsigned char ucFlags;
};

extern Setting* pCombatSearchLocationScoreArray_2[];    // pCombatSearchLocationScoreArray
extern Setting* pCombatSearchLocationPriorityScoreArray_2[4];   // pCombatSearchLocationPriorityScoreArray

inline int GetScorePriority(float afScore)
{
    for (int i = 3; i > 0; --i)
        if (afScore >= pCombatSearchLocationPriorityScoreArray_2[i]->uValue.f) return i;
    return 0;
}

struct TargetRef { uint32_t uiID; };

// The lambda's closure: one capture by reference.
struct Lambda
{
    bool lambda_9bc4a40e_operator_call(const CombatSearchLocation& arLocation) const;
    const TargetRef* const& rpTarget;
};

// src: PC_PDB_2019 0x1410325e0 (<lambda_9bc4a40ed05a0dbc34cb7b94248a7f3b>::operator())
bool Lambda::lambda_9bc4a40e_operator_call(const CombatSearchLocation& arLocation) const
{
    return arLocation.uiTargetID == rpTarget->uiID && GetScorePriority(pCombatSearchLocationScoreArray_2[arLocation.eType]->uValue.f) >= 2 && !arLocation.QFlag0() && arLocation.GetScore() > 0.0f;
}
}   // namespace ns_lambda_9bc4a40e_operator_call

// @f4 0x141032680
namespace ns_lambda_5f4fc898_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5f4fc898_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation((char*)BSTSingletonSDMBase_pinstanceS_2 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_5f4fc898_operator_call

// @f4 0x141032700
namespace ns_lambda_a5113836_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a5113836_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a5113836_operator_call

// @f4 0x1410327b0
namespace ns_lambda_85c2f696_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_85c2f696_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_85c2f696_operator_call

// @f4 0x1410327d0
namespace ns_lambda_85c2f696_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_85c2f696_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_85c2f696_helper_func_cdecl

// @f4 0x141032820
namespace ns_lambda_c48bc45f_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c48bc45f_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c48bc45f_operator_call

// @f4 0x141032870
namespace ns_lambda_c48bc45f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c48bc45f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c48bc45f_helper_func_cdecl

// @f4 0x1410328f0
namespace ns_lambda_705eaaba_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int lambda_705eaaba_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_lambda_705eaaba_operator_call

// @f4 0x141032930
namespace ns_lambda_d556d82b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_d556d82b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_d556d82b_operator_call

// @f4 0x141032960
namespace ns_lambda_71bcb00b_operator_call {
typedef uint64_t code_t(...);

struct Object;
struct Object2;

struct Object
{
    void* ctx; // +0x0
};

struct Object2
{
    void* member; // +0x0
    void* reserved; // +0x8
};

void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
int32_t lambda_670f9290_operator_call(void*, void*);

int32_t lambda_71bcb00b_operator_call(Object** a1, int32_t* a2)
{
    uint32_t handle;
    Object2 sp;
    handle = (uint32_t)*a2;
    sp.member = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &sp);
    void* smartPtr = sp.member;
    int32_t result;
    if (smartPtr != 0)
    {
        result = lambda_670f9290_operator_call(*a1, smartPtr);
        uint8_t* sub = (uint8_t*)smartPtr + 0x20;
        long oldCount = _InterlockedExchangeAdd((long*)(sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            code_t** vtable = *(code_t***)sub;
            vtable[1](sub);
        }
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace ns_lambda_71bcb00b_operator_call

// @f4 0x141032af0
namespace ns_lambda_7439c57c_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_7439c57c_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_lambda_7439c57c_operator_call

// @f4 0x141032b40
namespace ns_lambda_9fd29d7d_operator_call {
void BSTScatterTableBase_SetAtImpl_CombatGroup_2(void* apThis, void* apA, void* apB);

int lambda_9fd29d7d_operator_call(char** apThis, void* apA)
{
	BSTScatterTableBase_SetAtImpl_CombatGroup_2(*apThis + 8, apA, apA);
	return 1;
}
}   // namespace ns_lambda_9fd29d7d_operator_call

// @f4 0x141032c00
namespace ns_BSScrapArray_unsigned_int_ctor_u_int_u_int_u_int {
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int(void* apThis);

void* BSScrapArray_unsigned_int_ctor_u_int_u_int_u_int(void* apThis)
{
	BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_u_int_u_int_u_int

// @f4 0x141032c20
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int {
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// Scrap-heap array of 4-byte values.
struct ScrapValueArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapValueArray* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int(uint32_t reserveCount, uint32_t fillCount, uint32_t value);
    void BSTArray_unsigned_int_BSScrapArrayAllocator_AddN(const uint32_t& value, uint32_t count);
};

// Constructs an empty array, reserves room for reserveCount values and, if that worked, appends fillCount copies of value.
ScrapValueArray* ScrapValueArray::BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int(uint32_t reserveCount, uint32_t fillCount, uint32_t value)
{
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(this, functor, reserveCount, sizeof(uint32_t)))
        BSTArray_unsigned_int_BSScrapArrayAllocator_AddN(value, fillCount);
    return this;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_u_int_u_int_u_int

// @f4 0x141032cb0
namespace ns_BSScrapArray_float_ctor_u_int_u_int_float {
void BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int_float(void* apThis);

void* BSScrapArray_float_ctor_u_int_u_int_float(void* apThis)
{
	BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int_float(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_float_ctor_u_int_u_int_float

// @f4 0x141032cd0
namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int_float {
// A scrap-heap array of floats: the allocator followed by the element count.  src: PDB 1.10.155
struct ScrapFloatArray : BSScrapArrayAllocator
{
    BSTArrayBase base;  // 0x18
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, uint32_t reserveSize, uint32_t itemSize);
extern "C" void BSTArray_float_BSScrapArrayAllocator_AddN(ScrapFloatArray* array, const float* item, uint32_t count);

// Constructor of BSTArray<float, BSScrapArrayAllocator>  // src: PDB 1.10.155
// Reserves aiReserveSize slots, then fills aiInitialSize of them with aP0.
ScrapFloatArray* __fastcall BSTArrayScrapFloatCtor(ScrapFloatArray* self, uint32_t aiReserveSize, uint32_t aiInitialSize, float aP0)
{
    self->heap = nullptr;
    self->data = nullptr;
    self->capacity = 0;
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(self);
    if (BSTArrayBase_InitialReserve(&self->base, &functor, aiReserveSize, 4))
        BSTArray_float_BSScrapArrayAllocator_AddN(self, &aP0, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_ctor_u_int_u_int_float

// @f4 0x141032d60
namespace ns_BSTObjectArena_Add_u_int_u_int_float {
extern "C" void* BSTObjectArena_Reserve_CombatGroup(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_u_int_u_int_float(Cls* self, uint32_t a, uint32_t b, float c)
{
    void* p = BSTObjectArena_Reserve_CombatGroup(self);
    if (p != nullptr) {
        *reinterpret_cast<float*>(static_cast<uint8_t*>(p) + 8) = c;
        *reinterpret_cast<uint32_t*>(p) = a;
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(p) + 4) = b;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_u_int_u_int_float

// @f4 0x141032db0
namespace ns_BSTArray_Add_float_BGSWorldLocation {
class TESForm;
class ScrapHeap;

// src: PC_PDB_2019 0x141032db0
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 0x141032db0
class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

// src: PC_PDB_2019 0x141032db0
template <class First, class Second>
struct BSTTuple {
    BSTTuple(const First& first, const Second& second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x141032db0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class First, class Second>
    unsigned int Add(First first, Second second);
};

// src: PC_PDB_2019 0x141032db0
template <>
template <>
unsigned int BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator>::Add<float, BGSWorldLocation>(
    float first, BGSWorldLocation second)
{
    typedef BSTTuple<float, BGSWorldLocation> Entry;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(Entry));
    if (index != static_cast<unsigned int>(-1)) {
        const BGSWorldLocation location(second);
        new (static_cast<Entry*>(this->data) + index) Entry(first, location);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_float_BGSWorldLocation

// @f4 0x141032e40
namespace ns_BSTObjectArena_Add_Actor_CombatMember {
// A two-pointer entry returned by the lookup below.
struct PairEntry
{
    void* first;
    void* second;
};

// The container: an entry count sits at 0x38.
class EntryTable
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    int count;
};

void* BSTObjectArena_Reserve_CombatGroup_2(EntryTable* self, void* first, void* second);

// src: reasoned name (reserves an entry and stores the pair in it, then reports
// how many entries are left).
int BSTObjectArena_Add_Actor_CombatMember(EntryTable* self, void* first, void* second)
{
    PairEntry* entry = (PairEntry*)BSTObjectArena_Reserve_CombatGroup_2(self, first, second);
    if (entry)
    {
        entry->first = first;
        entry->second = second;
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_Actor_CombatMember

// @f4 0x141032e80
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster {
struct RefCounted {
    void* field_00;
    unsigned int refCount;
};

struct RefPointer {
    RefPointer(RefCounted* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    RefCounted* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster(RefArray* array, RefCounted* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[index]) RefPointer(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_Add_CombatCluster

// @f4 0x141032ef0
namespace ns_BSTArray_Add_CombatMember_CombatCluster_NiPoint3A {
struct NiPoint4 {
    union {
        __m128 v;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };

    NiPoint4(const NiPoint4& other) : v(other.v) {}
};

// One queued entry: two object pointers and a location.
struct LocationEntry {
    void* first;
    void* second;
    NiPoint3 location;

    LocationEntry(void* a, void* b, const NiPoint4& point) : first(a), second(b)
    {
        location.x = point.x;
        location.y = point.y;
        location.z = point.z;
    }
};

struct LocationEntryScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t Add(void* first, void* second, const NiPoint4& point);
};

// src: reasoned name (BSScrapArray emplace_back: appends one slot, builds the entry in it and returns its index)
uint32_t LocationEntryScrapArray::Add(void* first, void* second, const NiPoint4& point)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(LocationEntry));
    if (index != 0xFFFFFFFF) {
        NiPoint4 location = point;
        new (static_cast<LocationEntry*>(allocator.data) + index) LocationEntry(first, second, location);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_CombatMember_CombatCluster_NiPoint3A
