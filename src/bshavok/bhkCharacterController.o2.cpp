// Functions of bshavok/bhkCharacterController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141d96060
namespace ns_hknpBSMoveLimitModifier_getEnabledFunctions {
class hknpBSMoveLimitModifier {
public:
    virtual int getEnabledFunctions();
};

// src: PC_PDB_2019 0x141d96060
int hknpBSMoveLimitModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_hknpBSMoveLimitModifier_getEnabledFunctions

// @f4 0x141d96070
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpBSMoveLimitModifier_manifoldProcessCallback {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_KEYFRAMED = 4, MOVE_LIMIT = 0x08000000 };

    hkTransformf m_transform;
    hkUint32 m_flags;
};

class hknpMotion {
public:
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

struct hknpCdBody {
    const hknpBody* m_body;
    const class hknpShape* m_shape;
    const hknpMotion* m_motion;
};

struct hknpManifold {
    unsigned char contactData[0xe0];
    hkVector4f m_inverseMassFactors[2];
};

class hknpSimulationThreadContext;
class hknpModifierSharedData;

class hknpBSMoveLimitModifier {
public:
    virtual void manifoldProcessCallback(const hknpSimulationThreadContext& threadContext,
                                         const hknpModifierSharedData& sharedData, const hknpCdBody& bodyA,
                                         const hknpCdBody& bodyB, hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x141d96070
void hknpBSMoveLimitModifier::manifoldProcessCallback(const hknpSimulationThreadContext&,
                                                     const hknpModifierSharedData&, const hknpCdBody& bodyA,
                                                     const hknpCdBody& bodyB, hknpManifold* __restrict manifold)
{
    const hknpBody* const body1 = bodyA.m_body;
    const bool limitedA = body1 && (body1->m_flags & hknpBody::MOVE_LIMIT);
    const hknpBody* const body2 = bodyB.m_body;
    const bool limitedB = body2 && (body2->m_flags & hknpBody::MOVE_LIMIT);
    if (limitedA == limitedB) {
        return;
    }

    const float minimumMass = 95.0f;
    const unsigned int nonDynamic = hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED;
    if (limitedA && body2 && !(body2->m_flags & nonDynamic) && bodyB.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[1].setZero();
    } else if (limitedB && body1 && !(body1->m_flags & nonDynamic) && bodyA.m_motion->getMass() > minimumMass) {
        manifold->m_inverseMassFactors[0].setZero();
    }
}
}   // namespace ns_hknpBSMoveLimitModifier_manifoldProcessCallback
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d9b5c0
namespace ns_bhkCharacterController_ClearHurtfulHits {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern uint32_t MemoryManager_Instance_uiinitFence;

extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, uint32_t* state) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    int refCount;   // 0x08
};

struct DamageImpactData
{
    char pad00[0x30];
    NiRefObject* spBody;    // 0x30
};

struct DamageImpactEntry
{
    void* key;                  // 0x00
    DamageImpactData* value;    // 0x08
    DamageImpactEntry* next;    // 0x10
};

struct DamageImpactMap
{
    char pad00[0xc];
    uint32_t capacity;          // 0x0c
    uint32_t freeCount;         // 0x10
    uint32_t freeIdx;           // 0x14
    char pad18[0x10];
    DamageImpactEntry* entries; // 0x28
};

class bhkCharacterController
{
public:
    void ClearHurtfulHits() throw();

    char pad00[0x3e8];
    DamageImpactMap DamageImpacts;
};

// src: PC_PDB_2019 0x141d9b5c0
void bhkCharacterController::ClearHurtfulHits() throw()
{
    ScopedMemoryContext scope(0x35);
    DamageImpactMap& map = DamageImpacts;
    if (map.entries)
    {
        uint32_t n = map.capacity;
        if (n)
        {
            DamageImpactEntry* e = map.entries;
            do
            {
                n--;
                if (e->next)
                {
                    DamageImpactData* d = e->value;
                    if (d)
                    {
                        NiRefObject* body = d->spBody;
                        if (body && AtomicDecrement((long*)&body->refCount) == 0)
                            body->DeleteThis();
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Instance_cbuffer.Deallocate(d, true);
                    }
                    e->next = 0;
                }
                e++;
            } while (n);
        }
    }
    else
        map.capacity = 0;
    map.freeCount = map.capacity;
    map.freeIdx = map.capacity;
}
}   // namespace ns_bhkCharacterController_ClearHurtfulHits

// @f4 0x141d9b6c0
namespace ns_bhkCharacterController_SetNoSim {
struct Listener {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Changed();
};

// Sets or clears flag 0x20000 of the object's flags (+0x300) and tells its listener (+0x268).
void bhkCharacterController_SetNoSim(char* object, bool enable)
{
    if (enable) {
        *reinterpret_cast<uint32_t*>(object + 0x300) |= 0x20000;
        (*reinterpret_cast<Listener**>(object + 0x268))->Changed();
    } else {
        *reinterpret_cast<uint32_t*>(object + 0x300) &= ~0x20000u;
        (*reinterpret_cast<Listener**>(object + 0x268))->Changed();
    }
}
}   // namespace ns_bhkCharacterController_SetNoSim

// @f4 0x141d9b700
namespace ns_bhkCharacterController_FindBSReference {
// Havok 2014.1 types, as far as this function needs them.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hkBitFieldStorage
{
    hkArray<hkUint32> m_words;
    int m_numBits;
};

struct hkBitField
{
    hkBitFieldStorage m_storage;

    __forceinline int getSize() const { return m_storage.m_numBits; }
    __forceinline int get(int index) const { return (m_storage.m_words[index >> 5] >> (index & 0x1f)) & 1; }
};

class hknpBodyManager
{
public:
    // One property's values for all bodies, with a bit per body that has one.
    struct PropertyBuffer
    {
        int m_propertySize;
        int m_capacity;
        hkBitField m_occupancy;
        void** m_properties;
    };

    char pad[0x58];
    hkMapBase<hkUint16, PropertyBuffer*> m_propertyMap; // 0x58, by property key

    // The address of a body's value for a property, or null when the body has none.
    __forceinline void* const* getProperty(hknpBodyId id, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (!buffer)
            return 0;
        if ((unsigned int)buffer->m_occupancy.getSize() <= id.value() || !buffer->m_occupancy.get(id.value()))
            return 0;
        return &buffer->m_properties[id.value()];
    }
};

class hknpBSWorld
{
public:
    hknpBodyManager m_bodyManager; // 0x000
    char pad[0x690 - sizeof(hknpBodyManager)];
    hknpThreadSafetyCheck m_threadSafetyCheck; // 0x690

    const hknpBodyManager& getBodyManager() const { return m_bodyManager; }

    __forceinline void* const* getBodyProperty(hknpBodyId id, unsigned short key) const
    {
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).acquireReadAccess();
        void* const* p = getBodyManager().getProperty(id, key);
        const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck).releaseReadAccess();
        return p;
    }
};

class bhkCharacterController
{
public:
    static void* FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId);
};

// The game object stored on a physics body under a property key, or null.
// src: PC_PDB_2019 0x141d9b700
void* bhkCharacterController::FindBSReference(unsigned int aiKey, const hknpBSWorld* apWorld, const hknpBodyId& arBodyId)
{
    const hknpBodyId id = arBodyId;
    if (id.isValid())
    {
        void* const* pProperty = apWorld->getBodyProperty(id, (unsigned short)aiKey);
        if (pProperty)
            return *pProperty;
    }
    return 0;
}
}   // namespace ns_bhkCharacterController_FindBSReference

// @f4 0x141d9b7c0
#pragma push_macro("hkSse_floatTwo")
namespace ns_bhkCharacterController_IsHurtfulBody {
#define hkSse_floatTwo hkMath_hkSse_floatTwo

extern float bhkCharacterController_fMinHurtfulMass; // Minimum mass for a dynamic body to hurt a character.

class hknpBody {
public:
    enum Flags { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };
    char transform[0x40];
    unsigned int flags;
    unsigned int collisionFilterInfo;
};

class hknpMotion {
public:
    char centerOfMassAndOrientation[0x20];
    hkHalf inverseInertiaAndMass[4];

    float getMass() const
    {
        hkVector4f inverse;
        inverse.load<4>(inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverse.getComponent<3>());
        return mass.getReal();
    }
};

class bhkCharacterController {
public:
    static bool IsHurtfulBody(const hknpBody& body, const hknpMotion& motion);
};

// src: PC_PDB_2019 0x141d9b7c0
bool bhkCharacterController::IsHurtfulBody(const hknpBody& body, const hknpMotion& motion)
{
    enum { LayerMask = 0x7F, ProjectileLayer = 6 };
    return (body.flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC)) &&
           (((body.flags & hknpBody::IS_DYNAMIC) && !(body.flags & hknpBody::IS_KEYFRAMED) &&
             motion.getMass() >= bhkCharacterController_fMinHurtfulMass) ||
            (body.collisionFilterInfo & LayerMask) == ProjectileLayer);
}
}   // namespace ns_bhkCharacterController_IsHurtfulBody
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141d9b830
namespace ns_bhkCharacterController_CheckLayerForGoodPos {
// Tells whether a kind (1 to 39) is enabled by a set of four switches; kinds outside that range are always enabled.

// Four on/off switches.
struct Unknown_Flags {
    bool unk0;
    bool unk1;
    bool unk2;
    bool unk3;
};

bool bhkCharacterController_CheckLayerForGoodPos(int kind, const Unknown_Flags* flags)
{
    bool enabled = true;
    switch (kind) {
    case 4:
    case 5:
    case 6:
    case 7:
    case 10:
    case 11:
    case 15:
    case 18:
    case 19:
    case 20:
    case 21:
    case 25:
    case 29:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
        enabled = false;
        break;
    case 12:
    case 14:
    case 16:
    case 22:
    case 23:
    case 24:
        enabled = flags->unk0;
        break;
    case 8:
    case 30:
    case 32:
    case 33:
        enabled = flags->unk1;
        break;
    case 17:
        enabled = flags->unk2;
        break;
    case 1:
    case 2:
    case 3:
    case 9:
    case 13:
    case 26:
    case 27:
    case 28:
    case 31:
        enabled = flags->unk3;
        break;
    }
    return enabled;
}
}   // namespace ns_bhkCharacterController_CheckLayerForGoodPos

// @f4 0x141d9dcd0
namespace ns_bhkCharacterController_IsShapeConsideredPenetrating {
// src: PC_PDB_2019 0x141d9dcd0 (symbol map: bhkCharacterController::IsShapeConsideredPenetrating,
//      bhkUtilFunctions::GetMaterialForShape and GetMaterialIsStairs)

class hknpBSWorld;
class hknpShape;

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int shapeKey);
    bool GetMaterialIsStairs(unsigned int material);
}

class bhkCharacterController
{
protected:
    static bool IsShapeConsideredPenetrating(const hknpBSWorld* world, const hknpShape* shape, bool penetrating,
                                             bool alwaysPenetrating, unsigned int shapeKey);
};

bool bhkCharacterController::IsShapeConsideredPenetrating(const hknpBSWorld* world, const hknpShape* shape,
                                                          bool penetrating, bool alwaysPenetrating,
                                                          unsigned int shapeKey)
{
    bool result;
    if (!penetrating && alwaysPenetrating)
    {
        result = true;
    }
    else
    {
        result = penetrating;
        if (result && shape && world)
        {
            result = !bhkUtilFunctions::GetMaterialIsStairs(bhkUtilFunctions::GetMaterialForShape(shape, shapeKey));
        }
    }
    return result;
}
}   // namespace ns_bhkCharacterController_IsShapeConsideredPenetrating

// @f4 0x141d9dd30
namespace ns_bhkCharacterController_CheckLayerPenetration {
bool bhkCharacterController_CheckLayerPenetration(int type)
{
    if (type == 4 || type == 5 || type == 6 || type == 7 ||
        type == 10 || type == 11 || type == 12 ||
        type == 16 || type == 17 ||
        type == 22 || type == 23 || type == 24 || type == 29)
    {
        return false;
    }
    return true;
}
}   // namespace ns_bhkCharacterController_CheckLayerPenetration

// @f4 0x141d9dda0
namespace ns_notImplementedClosestPoints_bhkCharacterController {
// Does nothing (an empty override or callback).
void notImplementedClosestPoints_bhkCharacterController()
{
}
}   // namespace ns_notImplementedClosestPoints_bhkCharacterController

// @f4 0x141d9ddb0
namespace ns_nopClosestPoints_bhkCharacterController {
// Does nothing (an empty override or callback).
void nopClosestPoints_bhkCharacterController()
{
}
}   // namespace ns_nopClosestPoints_bhkCharacterController

// @f4 0x141d9ddc0
namespace ns_notImplementedShapeCast_bhkCharacterController {
// Does nothing (an empty override or callback).
void notImplementedShapeCast_bhkCharacterController()
{
}
}   // namespace ns_notImplementedShapeCast_bhkCharacterController

// @f4 0x141d9ddd0
namespace ns_nopShapeCast_bhkCharacterController {
// Does nothing (an empty override or callback).
void nopShapeCast_bhkCharacterController()
{
}
}   // namespace ns_nopShapeCast_bhkCharacterController

// @f4 0x141d9dde0
namespace ns_hknpClosestPointFuncs_convexVsConvex_bhkCharacterController {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_38_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_3_m128_f32_0;
extern "C" const hkVector4f g_vectorfConstants_33_m128_f32_0;
extern "C" const float real_3fb33333;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141d9dde0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_38_m128_f32_0);
        hkVector4f hi; hi.setXYZ_W(g_vectorfConstants_3_m128_f32_0, g_vectorfConstants_33_m128_f32_0);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = real_3fb33333;
        input.m_coreCollisionTolerance.m_real = g_vectorfConstants_33_m128_f32_0.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_bhkCharacterController
