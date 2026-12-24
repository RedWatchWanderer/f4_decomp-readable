// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSPointerHandle.h"
#include "NiTransform.h"
#include "BSHandleRefObject.h"
#include "NiMatrix3.h"
#include <math.h>
#include <emmintrin.h>

// @f4 0x140fc80e0
namespace ns_lambda_3917b636_operator_call_Projectile {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_Projectile(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_Projectile

// @f4 0x140fc8130
namespace ns_lambda_4b841932_operator_call_Projectile {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_Projectile(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_Projectile

// @f4 0x140fc81b0
namespace ns_InventoryKill_RegisterSink {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_InventoryKill_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_RegisterSink(Object* object)
{
    BSTEventSource_InventoryKill_Event_RegisterSink(InventoryKill_QEventSource(object), object);
}
}   // namespace ns_InventoryKill_RegisterSink

// @f4 0x140fc81e0
namespace ns_InventoryKill_UnregisterSink {
struct Object;
struct Owner;
Owner* InventoryKill_QEventSource(Object* object);
void BSTEventSource_InventoryKill_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void InventoryKill_UnregisterSink(Object* object)
{
    BSTEventSource_InventoryKill_Event_UnregisterSink(InventoryKill_QEventSource(object), object);
}
}   // namespace ns_InventoryKill_UnregisterSink

// @f4 0x140fc8210
namespace ns_Projectile_ImpactCreation_ctor {
// Minimal stand-ins for engine types not yet modelled in the shared headers.
// src: Havok Content Tools 2012.1.0
struct hkVector4f {
    __m128 v;
};

struct hknpBodyId {
    unsigned int m_id;
};

struct hknpCollisionResult {
    hkVector4f m_position;                       // 0x00
    hkVector4f m_normal;                         // 0x10
    float m_fraction;                            // 0x20
    unsigned char m_pad0[4];                     // 0x24
    struct BodyInfo {
        hknpBodyId m_bodyId;                     // 0x00
        unsigned short m_triggerBodyIndex;       // 0x04
        unsigned short m_pad0;                   // 0x06
        unsigned int m_shapeKey;                 // 0x08
        unsigned int m_collisionFilter;          // 0x0c
        unsigned int m_pad1[2];                  // 0x10
    };
    BodyInfo m_queryBodyInfo;                    // 0x28
    BodyInfo m_hitBodyInfo;                      // 0x40
    int m_queryType;                             // 0x58
    unsigned int m_hitResult;                    // 0x5c
};

struct hknpRayCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpShapeCastQueryResult {
    hknpCollisionResult m_result;
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();                    // 0x1414b2500
    void releaseReadAccess();                    // 0x1414b2640
    unsigned char m_pad[8];
};

struct hknpBodyTagEntry {
    unsigned char m_pad[0x10];
    bool m_isTrigger;
    unsigned char m_pad2[80 - 0x11];
};

struct hknpDispatchTable {
    unsigned char m_pad[0x28];
    hknpBodyTagEntry* m_bodyTags;                // 0x28
};

struct hknpWorld {
    unsigned char m_pad0[0x5c8];
    hknpDispatchTable* m_dispatchTable;          // 0x5c8
    unsigned char m_pad1[0x690 - 0x5d0];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

class bhkWorld {
public:
    unsigned char m_pad0[0x60];
    hknpWorld* m_pWorld;                         // 0x60
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();                   // 0x1403b49a0
};

class TESObjectREFR {
public:
    unsigned char m_pad0[0xb8];
    TESObjectCELL* pParentCell;                  // 0xb8
};

namespace bhkUtilFunctions {
bool IsRaycastResultBackfaceHit(hknpRayCastQueryResult const& aResult, bhkWorld const& aWorld);    // 0x141d8d220
bool IsShapecastResultBackfaceHit(hknpShapeCastQueryResult const& aResult, bhkWorld const& aWorld); // 0x141d8d5e0
}

extern __m128 vHk2BSScaleSC_Projectile;                     // __m128 vHk2BSScaleSC

struct NiPoint3A {
    __m128 v;
};

namespace Projectile {
struct ImpactCreation {
    NiPoint3A ContactPoint;                      // 0x00
    NiPoint3A ContactNormal;                     // 0x10
    TESObjectREFR* pCollidee;                    // 0x20
    unsigned int CollisionFilter;                // 0x28
    hknpBodyId CollisionBodyId;                  // 0x2c
    unsigned int iCollisionShapeKey;             // 0x30
    volatile bool bSpellCast;                    // 0x34
    bool bBackface;                              // 0x35
    unsigned char bTrigger;                      // 0x36

    ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast);
};
} // namespace Projectile

// src: PC_PDB_2019 0x140fc8210
Projectile::ImpactCreation::ImpactCreation(TESObjectREFR* apCollidee, hknpCollisionResult const& arResult, bool abSpellCast)
{
    int bTriggerHit = 0;
    bhkWorld* pWorld;

    pCollidee = apCollidee;
    CollisionFilter = 0;
    bSpellCast = abSpellCast;
    ContactPoint.v = _mm_mul_ps(arResult.m_position.v, vHk2BSScaleSC_Projectile);
    ContactNormal.v = arResult.m_normal.v;

    if (apCollidee != nullptr && apCollidee->pParentCell != nullptr) {
        pWorld = apCollidee->pParentCell->GetHavokWorld();
        if (pWorld != nullptr) {
            hknpWorld* pInternalWorld = pWorld->m_pWorld;
            if (pInternalWorld != nullptr) {
                hknpThreadSafetyCheck& check = pInternalWorld->m_threadSafetyCheck;
                check.acquireReadAccess();
                hknpDispatchTable* pTable = pInternalWorld->m_dispatchTable;
                check.releaseReadAccess();
                unsigned short bodyIndex = arResult.m_hitBodyInfo.m_triggerBodyIndex;
                if (pTable->m_bodyTags[bodyIndex].m_isTrigger)
                    bTriggerHit = 1;
            }
        }
    } else {
        pWorld = nullptr;
    }

    bTrigger = bTriggerHit;

    if (pWorld != nullptr) {
        if (arResult.m_queryType == 1)
            bBackface = bhkUtilFunctions::IsRaycastResultBackfaceHit(
                reinterpret_cast<hknpRayCastQueryResult const&>(arResult), *pWorld);
        else if (arResult.m_queryType == 2)
            bBackface = bhkUtilFunctions::IsShapecastResultBackfaceHit(
                reinterpret_cast<hknpShapeCastQueryResult const&>(arResult), *pWorld);
    }

    CollisionFilter = arResult.m_hitBodyInfo.m_collisionFilter;
    iCollisionShapeKey = arResult.m_hitBodyInfo.m_shapeKey;
    CollisionBodyId = arResult.m_hitBodyInfo.m_bodyId;
}
}   // namespace ns_Projectile_ImpactCreation_ctor

// @f4 0x140fc8320
namespace ns_Projectile_ImpactData_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bhkCollisionQuery_CancelQuery(uint64_t);

struct ObservedLayout1 {
    uint8_t unknown0[40];
    uint64_t field28;
    uint8_t unknown30[16];
    uint64_t field40;
};

void Projectile_ImpactData_dtor(const ObservedLayout1* typed1)
{
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    if (!(value171 == 0xffffffffffffffffULL)) {
        bhkCollisionQuery_CancelQuery((reinterpret_cast<uintptr_t>(typed1) + 0x18));
    }
    const uint64_t value281 = typed1->field40;
    if (!(value281 == 0)) {
        const uint32_t atomicValue371 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value281)->value));
        if (!(atomicValue371 != 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(value281);
            reinterpret_cast<DispatchInterface_2e*>(value281)->Invoke();
        }
    }
    const uint64_t value491 = typed1->field28;
    if (!(value491 == 0)) {
        const uint32_t atomicValue581 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value491)->value));
        if (!(atomicValue581 != 0)) {
            const uint64_t value641 = *reinterpret_cast<const uint64_t*>(value491);
            reinterpret_cast<DispatchInterface_43*>(value491)->Invoke();
        }
    }
}
}   // namespace ns_Projectile_ImpactData_dtor

// @f4 0x140fc8680
namespace ns_Projectile_ImpactData_LoadGame {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ImpactData;

struct ImpactData
{
    void LoadGame(void* apLoadGameBuffer);
    uint8_t pad0[0xc];
    unsigned char mc; // +0xc
    uint8_t padd[0x13];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* m30; // +0x30
    unsigned char m38; // +0x38
    uint8_t pad39[0x3];
    unsigned char m3c; // +0x3c
    uint8_t pad3d[0xb];
    unsigned char m48; // +0x48
    uint8_t pad49[0x3];
    unsigned char m4c; // +0x4c
    uint8_t pad4d[0x3];
    unsigned char m50; // +0x50
    uint8_t pad51[0x3];
    unsigned char m54; // +0x54
    uint8_t pad55[0x1];
    unsigned char m56; // +0x56
    uint8_t pad57[0x1];
    unsigned char m58; // +0x58
    unsigned char m59; // +0x59
    unsigned char m5a; // +0x5a
    unsigned char m5b; // +0x5b
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSMaterialType_RTTI_Type_Descriptor[];
void* BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(void*, void*);
void* TESForm_GetFormByNumericID(int);
void* BGSLoadGameBuffer_LoadFormID(void*, void*);
void* BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);
void* RTDynamicCast(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x140fc8680
void ImpactData::LoadGame(void* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, this, 4 + 8, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->mc, 4 + 8, 4);
    void* result4;
    {
        int tmp;
        tmp = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &tmp);
        result4 = TESForm_GetFormByNumericID(tmp);
    }
    void* result5 = RTDynamicCast(result4, 0, TESForm_RTTI_Type_Descriptor, BGSMaterialType_RTTI_Type_Descriptor, 0);
    this->m30 = result5;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m38, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m58, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m54, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m56, 2, 2);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &this->m20);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m3c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m48, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m59, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m4c, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5a, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m5b, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &this->m50, 4, 4);
}
}   // namespace ns_Projectile_ImpactData_LoadGame

// @f4 0x140fc8b50
namespace ns_Projectile_WobbleControl_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct TESObjectREFR;

// Handle naming a reference; created through the handle table.
struct ReferenceHandle
{
    uint32_t value;

    ReferenceHandle() {}
    explicit ReferenceHandle(TESObjectREFR* reference);
};

void BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(ReferenceHandle* handle, TESObjectREFR* reference);

// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}
};

// One tracked point: an id and a position.
struct TrackedPoint
{
    uint32_t id;
    Point3 position;  // 0x04

    void Set(uint32_t newId, float x, float y, float z)
    {
        id = newId;
        position.x = x;
        position.y = y;
        position.z = z;
    }

    TrackedPoint& operator=(const TrackedPoint& other)
    {
        Set(other.id, other.position.x, other.position.y, other.position.z);
        return *this;
    }
};

// The reference's tracked points.
struct TrackedPoints
{
    uint8_t pad00[0x30];
    TrackedPoint points[3];  // 0x30
};

// Placed reference; slot 140 returns its tracked points, and the handle count sits at 0x28.
struct TESObjectREFR
{
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual TrackedPoints* GetTrackedPoints();  // slot 140

    uint8_t pad08[0x20];
    uint32_t handleRefCount;  // 0x28
};

// Creates a handle for the reference; a reference no handle points at gets the invalid handle.
inline ReferenceHandle::ReferenceHandle(TESObjectREFR* reference)
{
    if (reference && (reference->handleRefCount & 0x3ff) == 0)
        value = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Projectile_HandleManager_CreateHandle(this, reference);
}

class TrackedPointsCache
{
public:
    TrackedPoint points[3];
    ReferenceHandle reference;  // 0x30
    uint32_t pad34;

    TrackedPointsCache* Projectile_WobbleControl_ctor(TESObjectREFR* source);
};

// Constructor: records a handle to the source and copies its tracked points.
TrackedPointsCache* TrackedPointsCache::Projectile_WobbleControl_ctor(TESObjectREFR* source)
{
    reference.value = 0;
    pad34 = 0;
    reference = ReferenceHandle(source);
    TrackedPoints* tracked = source->GetTrackedPoints();
    if (tracked)
    {
        for (int i = 0; i < 3; ++i)
            points[i] = tracked->points[i];
    }
    return this;
}
}   // namespace ns_Projectile_WobbleControl_ctor

// @f4 0x140fc8c20
namespace ns_Projectile_WobbleControl_Update {
extern void DirectX_XMScalarSinCos(float *sine, float *cosine, float radians);
extern const __m128 DirectX_g_XMIdentityR0, DirectX_g_XMNegateY;
extern const __m128 DirectX_g_XMIdentityR3;
struct RotationMatrix {
    __m128 x, y, z, w;
    static RotationMatrix aroundX(float angle) {
        RotationMatrix matrix;
        float sinAngle, cosAngle;
        DirectX_XMScalarSinCos(&sinAngle, &cosAngle, angle);
        __m128 c = _mm_set_ss(cosAngle), s = _mm_set_ss(sinAngle);
        __m128 yAxis = _mm_shuffle_ps(c, s, 0xc3);
        matrix.x = DirectX_g_XMIdentityR0;
        matrix.y = yAxis;
        matrix.z = _mm_mul_ps(_mm_shuffle_ps(yAxis, yAxis, 0xd8), DirectX_g_XMNegateY);
        matrix.w = DirectX_g_XMIdentityR3;
        return matrix;
    }
};

struct PackedRow {
    __m128 lanes;
    PackedRow() {}
    PackedRow(__m128 v) : lanes(v) {}
    PackedRow operator*(PackedRow v) const { return _mm_mul_ps(lanes, v.lanes); }
    PackedRow operator+(PackedRow rhs) const { return _mm_add_ps(lanes, rhs.lanes); }
    template <int N> PackedRow splat() const { return _mm_shuffle_ps(lanes, lanes, _MM_SHUFFLE(N, N, N, N)); }
};

struct PackedBasis {
    PackedRow x, y, z;
    void set(const RotationMatrix &basis) {
        _mm_store_ps(x.lanes.m128_f32, basis.x);
        _mm_store_ps(y.lanes.m128_f32, basis.y);
        _mm_store_ps(z.lanes.m128_f32, basis.z);
    }
    NiMatrix3 operator*(const NiMatrix3 &base) const {
        NiMatrix3 result;
        PackedRow basex = _mm_load_ps(base.m_pEntry[0].m_pt);
        PackedRow basey = _mm_load_ps(base.m_pEntry[1].m_pt);
        PackedRow basez = _mm_load_ps(base.m_pEntry[2].m_pt);
        PackedRow xx = basex * x.splat<0>();
        _mm_store_ps(result.m_pEntry[0].m_pt, (basey * x.splat<1>() + xx + basez * x.splat<2>()).lanes);
        PackedRow yx = basex * y.splat<0>();
        _mm_store_ps(result.m_pEntry[1].m_pt, (basey * y.splat<1>() + yx + basez * y.splat<2>()).lanes);
        PackedRow zx = basex * z.splat<0>();
        _mm_store_ps(result.m_pEntry[2].m_pt, (zx + basey * z.splat<1>() + basez * z.splat<2>()).lanes);
        return result;
    }
};

static inline void StoreRow(NiPoint4 &dest, const NiPoint4 &row) {
    dest.v.x = row.v.x;
    dest.v.y = row.v.y;
    dest.v.z = row.v.z;
    dest.v.w = row.v.w;
}

static inline void StoreRotation(NiMatrix3 &rotation, const NiMatrix3 &basis) {
    for (int i = 0; i < 3; ++i)
        StoreRow(rotation.m_pEntry[i], basis.m_pEntry[i]);
}

struct ProjectileNode {
    char sceneState[0x30];
    NiTransform m_kLocal;
};
class Projectile;
// The scene node getter is virtual slot 140.
struct ProjectileMethods {
    void *referenceMethods[140];
    ProjectileNode *(*Get3D)(Projectile *);
};
class Projectile {
  public:
    ProjectileMethods *methods;
    char formData[0x18];
    BSHandleRefObject references;
    char projectileState[0x1e8];
    float fPower;
    class WobbleControl;
};
extern float appTimer_fDelta;
typedef BSPointerHandle<Projectile, BSUntypedPointerHandle<21, 5>> ProjectileHandle;
template <class T> class NiPointer {
  public:
    T *m_pObject;
};
// The resolver writes one pointer. Update releases the acquired reference at the common exit.
extern bool BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(ProjectileHandle &, NiPointer<Projectile> &);
class Projectile::WobbleControl {
  public:
    bool Update();
    NiMatrix3 OriginalRotation;
    ProjectileHandle hProjectile;
    float fElapsedTime;
    bool CalcWobble(float afPower, float &arfWobbleOut) const;
};

// src: PC_PDB_2019 0x140fc8c20
bool Projectile::WobbleControl::Update() {
    NiPointer<Projectile> spprojectile = {0};
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_MagicCaster(hProjectile, spprojectile);
    bool rotated = false;
    if (spprojectile.m_pObject) {
        Projectile *target = spprojectile.m_pObject;
        fElapsedTime += appTimer_fDelta;
        ProjectileMethods *methods = target->methods;
        float fwobbleX = 0;
        ProjectileNode *node = methods->Get3D(target);
        if (node) {
            if (CalcWobble(target->fPower, fwobbleX)) {
                rotated = true;
                PackedBasis rot;
                rot.set(RotationMatrix::aroundX(-fwobbleX));
                StoreRotation(node->m_kLocal.m_Rotate, rot * OriginalRotation);
            } else {
                rotated = false;
            }
        } else {
            rotated = false;
        }
        target->references.DecRefCount();
    }
    return rotated;
}
}   // namespace ns_Projectile_WobbleControl_Update

// @f4 0x140fc8ed0
namespace ns_Projectile_WobbleControl_CalcWobble {
extern const float fArrowWobbleDuration_uValue_str;
extern const float fArrowWobbleCurve_uValue_str;
extern const float fArrowWobbleAmplitude_uValue_str;
extern const float fArrowWobblePeriod_uValue_str;
extern const float TWOPI_Projectile;   // 2*pi

class Projectile;
struct NiMatrix3 { float entry[3][4]; };
class Projectile {
public:
    class WobbleControl {
    public:
        bool CalcWobble(float afPower, float& arfWobbleOut) const;
        NiMatrix3 OriginalRotation;   // 00
        uint32_t hProjectile;         // 30
        float fElapsedTime;           // 34
        uint64_t unk38;
    };
};

// src: PC_PDB_2019 0x140fc8ed0
bool Projectile::WobbleControl::CalcWobble(float afPower, float& arfWobbleOut) const {
    float fT;
    if (afPower > 0.0f)
        fT = fElapsedTime / (fArrowWobbleDuration_uValue_str * afPower);
    else
        fT = 1.0f;
    float fAmp = (1.0f - fT) / (fArrowWobbleCurve_uValue_str + fT) * (fArrowWobbleAmplitude_uValue_str * afPower) * fArrowWobbleCurve_uValue_str;
    bool bWobble = fAmp > 0.0f;
    arfWobbleOut = bWobble ? sinf(fElapsedTime / fArrowWobblePeriod_uValue_str * TWOPI_Projectile) * fAmp : 0.0f;
    return bWobble;
}
}   // namespace ns_Projectile_WobbleControl_CalcWobble

// @f4 0x140fd8730
namespace ns_hknpClosestPointFuncs_externMeshVsShape_Projectile {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context
{
    Context(const Context& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape* shape,
                         unsigned int key, ChildShape* child, void** queryData);
};

struct Walker
{
    void* dispatcher;                       // 0x00
    ChildListener* listener;      // 0x08
    ChildShape* childShape;       // 0x10
};

struct ChildData
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds
{
    ChildData lower;
    ChildData upper;
};

void hknpTriangleShape_setVertices(ChildShape* child, ChildData* data, ChildData* out0,
                   ChildData* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker* walker, Query* query, Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape_Projectile(Walker* walker, const Query* query, const Context* context,
                   const Filter* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape* shape = (Shape*)query->shape;
    ChildCollection* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData data;
        children->GetChild(i, &data);
        ChildShape* child = walker->childShape;
        ChildBounds bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace ns_hknpClosestPointFuncs_externMeshVsShape_Projectile

// @f4 0x140fd8970
namespace ns_hknpClosestPointFuncs_compoundVsShape_Projectile {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 g_vectorfConstants_3_m128_f32_0;   // (1, 1, 1, 1)
extern const hkVector4 g_vectorfConstants_35_m128_f32_0;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape_Projectile(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, g_vectorfConstants_3_m128_f32_0.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_Projectile

// @f4 0x140fd8cb0
namespace ns_hknpClosestPointFuncs_compoundVsCompound_Projectile {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_Projectile(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_Projectile(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_Projectile(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_Projectile

// @f4 0x142ab61c0
namespace ns_init_Movement_Constants_fSmallAngleS_Projectile {
extern float DEG_1_Projectile;
extern float fSmallAngleS_Projectile;

void init_Movement_Constants_fSmallAngleS_Projectile()
{
    fSmallAngleS_Projectile = DEG_1_Projectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_Projectile

// @f4 0x142ab61e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Projectile {
extern float DEG_1_Projectile;
extern float fSmallAngleSpeedS_Projectile;

void init_Movement_Constants_fSmallAngleSpeedS_Projectile()
{
    fSmallAngleSpeedS_Projectile = DEG_1_Projectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_Projectile

// @f4 0x142ab6200
namespace ns_init_bhkConvert_vBS2HkScaleSC_Projectile {
extern float fBS2HkScaleSC_Projectile;
extern float vBS2HkScaleSC_Projectile;
extern float vBS2HkScaleSC_m128_f32_1_Projectile;
extern float vBS2HkScaleSC_m128_f32_2_Projectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_Projectile()
{
    vBS2HkScaleSC_Projectile = fBS2HkScaleSC_Projectile;
    vBS2HkScaleSC_m128_f32_1_Projectile = fBS2HkScaleSC_Projectile;
    vBS2HkScaleSC_m128_f32_2_Projectile = fBS2HkScaleSC_Projectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_Projectile

// @f4 0x142ab6230
namespace ns_init_bhkConvert_vHk2BSScaleSC_Projectile {
extern const float fHk2BSScaleSC_Projectile;
extern float vHk2BSScaleSC_Projectile[3];

// Fills a static three-float vector with the same value in every component.
void init_bhkConvert_vHk2BSScaleSC_Projectile()
{
    vHk2BSScaleSC_Projectile[0] = fHk2BSScaleSC_Projectile;
    vHk2BSScaleSC_Projectile[1] = fHk2BSScaleSC_Projectile;
    vHk2BSScaleSC_Projectile[2] = fHk2BSScaleSC_Projectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_Projectile
