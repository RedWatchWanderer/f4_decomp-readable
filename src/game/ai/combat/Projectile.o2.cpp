// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <utility>

// @f4 0x140fd75f0
namespace ns_Projectile_Check3DLoaded {
// Reports whether the object's sound handle is still valid.  src: traced callee
extern "C" bool Projectile_GetProjectileArtReady(void* pObject);
// Reports whether the object may play its sound.  src: traced callee
extern "C" bool Projectile_GetMuzzleFlashReady(void* pObject);
// Reports whether the attached object is ready.  src: traced callee
extern "C" bool BSMagicShaderParticles_QReady(void* pObject);
// Reports whether the object may start its sound.  src: traced callee
extern "C" bool TES_IsCellLoaded(void* pManager, void* pObject, bool bFlag);
// Starts the object's sound.  src: traced callee
extern "C" void TaskQueueInterface_QueueProjectile3DLoaded(void* pManager, void* pObject);

// The sound manager.  src: data in the executable
extern "C" void* tes_2;
// The sound starter.  src: data in the executable
extern "C" void* TaskQueueInterface_pInstance;

// The object that owns the sound state.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    uint32_t m_uFlags10;        // +0x10
    uint8_t m_pad14[0xa4];
    void* m_pFieldB8;           // +0xb8
    uint8_t m_padC0[0x20];
    void* m_pFieldE0;           // +0xe0
    uint8_t m_padE8[0x110];
    void* m_pField1F8;          // +0x1f8
    uint8_t m_pad200[0x60];
    uint64_t m_uFlags260;       // +0x260
};

// Tells whether the object's sound should start now.  src: reasoned name
bool Projectile_Check3DLoaded(Object* self)
{
    uint8_t bit8 = (uint8_t)(self->m_uFlags260 >> 8) & 1;
    if (bit8 != 0)
        return true;

    uint8_t bit0b = (uint8_t)(self->m_uFlags10 >> 0xb) & 1;
    if (bit0b != 0)
        return false;

    if (self->m_pFieldE0 == NULL)
        return false;

    if (!Projectile_GetProjectileArtReady(self))
        return false;

    if (!Projectile_GetMuzzleFlashReady(self))
        return false;

    if (self->m_pField1F8 != NULL && !BSMagicShaderParticles_QReady(self->m_pField1F8))
        return false;

    if (!TES_IsCellLoaded(tes_2, self->m_pFieldB8, true))
        return false;

    uint8_t bit2a = (uint8_t)(self->m_uFlags260 >> 0x2a) & 1;
    if (bit2a != 0)
        return false;

    TaskQueueInterface_QueueProjectile3DLoaded(TaskQueueInterface_pInstance, self);
    self->m_uFlags260 |= 0x40000000000;

    return false;
}
}   // namespace ns_Projectile_Check3DLoaded

// @f4 0x140fd76b0
namespace ns_Projectile_GetProjectileArtReady {
class NiAVObject;
class QueuedFile;

class Projectile
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual NiAVObject* Vf134(bool abArg);
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;
    uint8_t pad008[0x1e0 - 8];
    QueuedFile* spProjectileDBFiles;
    uint8_t pad1e8[0x268 - 0x1e8];
    bool bArtRequested;
    bool bAnimationsLoaded;
    uint8_t pad26a[6];
protected:
    bool GetProjectileArtReady();
private:
    void RequestArt();
};

// src: PC_PDB_2019 0x140fd76b0
bool Projectile::GetProjectileArtReady()
{
    bool bReady = (!spProjectileDBFiles && bArtRequested) || Get3D();
    if (!bReady)
    {
        if (!bArtRequested)
            RequestArt();
        else if (spProjectileDBFiles && bAnimationsLoaded && Vf134(false))
            bReady = true;
    }
    return bReady;
}
}   // namespace ns_Projectile_GetProjectileArtReady

// @f4 0x140fd7750
namespace ns_Projectile_HasMuzzleFlash {
struct Name { int BSFixedString_QLength(); };
struct Data { char pad[0xc0]; unsigned int flags; char pad2[0x94]; Name name; };
struct Obj {
    char pad[0xe0]; Data* data;
    bool Projectile_HasMuzzleFlash();
};
bool Obj::Projectile_HasMuzzleFlash() {
    Data* d = data;
    return (static_cast<unsigned char>(d->flags >> 3) & 1) && d->name.BSFixedString_QLength() != 0;
}
}   // namespace ns_Projectile_HasMuzzleFlash

// @f4 0x140fd7790
namespace ns_Projectile_GetMuzzleFlashReady {
// src: PC_PDB_2019 0x140fd7790 (declaration types; members are read and written at byte offsets)

uint32_t BSFixedString_QLength(uint8_t*);
uint8_t* NiObject_Clone_void(uint8_t*);

struct Vol_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

bool Projectile_GetMuzzleFlashReady(uint8_t* self)
{
    uint8_t* v0;
    uint64_t t0;
    uint32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    int32_t r6;
    t0 = *(uint64_t*)(self + 0xe0);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc0) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
        r1 = BSFixedString_QLength((uint8_t*)(t0 + (uint64_t)0x158));
        if ((r1 != 0)) {
            if ((*(uint64_t*)(self + 0x1e8) != (uint64_t)0)) {
                if ((*(uint64_t*)(self + 0x1f0) == (uint64_t)0)) {
                    uint32_t tt = ((Vol_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x1e8)))->f & 0x70000000;
                    if (((tt - 0x30000000) & 0xefffffff) == 0) {
                        t2 = *(uint64_t*)(self + 0x1e8);
                        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
                        r4 = NiObject_Clone_void((uint8_t*)t3);
                        t5 = *(uint64_t*)(self + 0x1f0);
                        if ((t5 != (uint64_t)r4)) {
                            if (((uint64_t)r4 != (uint64_t)0)) {
                                _InterlockedIncrement((long*)(r4 + 0x8));
                                v0 = r4;
                            } else {
                                v0 = 0;
                            }
                            *(uint64_t*)(self + 0x1f0) = (uint64_t)v0;
                            if ((t5 != (uint64_t)0)) {
                                r6 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t5 + 0x8), -1);
                                if ((((uint32_t)r6 - 1) == 0)) {
                                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
                                }
                            }
                        }
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace ns_Projectile_GetMuzzleFlashReady

// @f4 0x140fd7840
namespace ns_Projectile_ShouldUseDesiredTarget {
class ArrowProjectile;

bool Projectile_ShouldUseDesiredTarget(const ArrowProjectile*)
{
    return false;
}
}   // namespace ns_Projectile_ShouldUseDesiredTarget

// @f4 0x140fd7ad0
namespace ns_Projectile_AnimationsLoadedCallback {
struct Record { unsigned char unknown[0x269]; bool enabled; };

void Projectile_AnimationsLoadedCallback(Record* self)
{
    if (self)
        self->enabled = true;
}
}   // namespace ns_Projectile_AnimationsLoadedCallback

// @f4 0x140fd7af0
namespace ns_HealthDamageFunctor_operator_call {
extern "C" {
bool EffectItem_IsHostile(const void*);
void* BSTSingletonImplicit_ActorValue_QInstance();
bool EffectSetting_CheckConditions(void*, void*, void*);
float EffectItem_GetMagnitude(const void*);
}

struct ActorValueSingleton {
    uint8_t pad0[0xd8];
    void* healthAV;
};

struct EffectSetting {
    uint8_t pad0[0x70];
    uint32_t flags70;
    uint8_t pad74[0x58];
    float weightCC;
    uint8_t padD0[8];
    void* primaryAV;
    uint8_t padE0[0x18];
    void* secondaryAV;
    bool IsDetrimental() const { return (flags70 >> 2) & 1; }
};

struct EffectItem {
    uint8_t pad0[0x10];
    EffectSetting* setting;
};

struct DamageVisitor {
    uint64_t pad0;
    float total;
    uint32_t padC;
    void* target;
    void* caster;
};

extern "C" int32_t HealthDamageFunctor_operator_call(DamageVisitor* self, EffectItem* eff) {
    if (EffectItem_IsHostile(eff)) {
        EffectSetting* es = eff->setting;
        if (es->IsDetrimental()) {
            void* av = es->primaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_ActorValue_QInstance())->healthAV == av &&
                EffectSetting_CheckConditions(eff->setting, self->caster, self->target)) {
                float cur1 = self->total;
                self->total = EffectItem_GetMagnitude(eff) + cur1;
            }
            void* av2 = eff->setting->secondaryAV;
            if (((ActorValueSingleton*)BSTSingletonImplicit_ActorValue_QInstance())->healthAV == av2 &&
                EffectSetting_CheckConditions(eff->setting, self->caster, self->target)) {
                float cur = self->total;
                EffectSetting* es2 = eff->setting;
                float weight = es2->secondaryAV ? es2->weightCC : 0.0f;
                self->total = EffectItem_GetMagnitude(eff) * weight + cur;
            }
        }
    }
    return 1;
}
}   // namespace ns_HealthDamageFunctor_operator_call

// @f4 0x140fd7c40
namespace ns_lambda_32d8f282_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_32d8f282_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_32d8f282_operator_call

// @f4 0x140fd7c70
namespace ns_lambda_2837d0a9_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_2837d0a9_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_2837d0a9_operator_call

// @f4 0x140fd7cd0
namespace ns_hknpClosestPointFuncs_convexVsConvex_Projectile {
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

// src: PC_PDB_2019 0x140fd7cd0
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
}   // namespace ns_hknpClosestPointFuncs_convexVsConvex_Projectile

// @f4 0x140fdc030
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3 {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint8_t TESForm_RTTI_Type_Descriptor[];
extern uint8_t TESEnchantableForm_RTTI_Type_Descriptor[];
extern uint64_t ExtraDataList_GetInstanceData(uint64_t);
extern uint64_t ExtraDataList_GetEnchantment(uint64_t);
extern void TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject(uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3(uint64_t, uint64_t);

void TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3(uint64_t argument1,int64_t argument2,int64_t *argument3,uint64_t *argument4)
{
  int value1;
  int64_t value2;
  int64_t value3;
  int64_t *value4;

  value2 = (int64_t)__RTDynamicCast((void *)(argument1), (int32_t)(0), (void *)(TESForm_RTTI_Type_Descriptor), (void *)(TESEnchantableForm_RTTI_Type_Descriptor), (int)(0));
  if (value2 == 0) {
    return;
  }
  if (((argument3 != (int64_t *)0x0) ||
      ((argument2 != 0 && (argument3 = (int64_t *)ExtraDataList_GetInstanceData((uint64_t)(argument2)), argument3 != (int64_t *)0x0)))
      ) && (value3 = ((Callback1R)(*(uint64_t *)(*argument3 + 0x38)))((uint64_t)(argument3)), value3 != 0)) {
    BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_00d81bc3((uint64_t)(value3), (uint64_t)(argument4));
  }
  value4 = *(int64_t **)(value2 + 8);
  if (value4 == (int64_t *)0x0) {
    if (argument2 == 0) {
      return;
    }
    value4 = (int64_t *)ExtraDataList_GetEnchantment((uint64_t)(argument2));
    if (value4 == (int64_t *)0x0) {
      return;
    }
  }
  value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x348)))((uint64_t)(value4)));
  if ((value1 == 1) && (value1 = (int32_t)(((Callback1R)(*(uint64_t *)(*value4 + 0x358))))((uint64_t)(value4)), value1 == 1)) {
    TESObjectREFR_QuickRelease_MagicItem_TESObjectREFR_TESBoundObject((uint64_t)(*(uint64_t *)*argument4), (uint64_t)(value4), (uint64_t)(*(uint64_t *)argument4[1]), (uint64_t)(0));
  }
  return;
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_00d81bc3

// @f4 0x140fdc120
namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* ExtraDataList_GetInstanceData(Owner* owner);
void* ExtraDataList_GetEnchantment(Owner* owner);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(void* target, Output* output);
void lambda_f0055337_operator_call(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = ExtraDataList_GetInstanceData(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_f0055337(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = ExtraDataList_GetEnchantment(owner);
        }
        lambda_f0055337_operator_call(output, value);
    }
}
}   // namespace ns_TESEnchantableForm_ForEachEnchantingOnForm_lambda_f0055337

// @f4 0x140fdc1d0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading

    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
        {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Table
{
    void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(void* item) throw(); // adds the item
};

struct Process
{
    uint8_t                   unk00[0x58];
    Table           table; // 0x58
    uint8_t                   unk59[0x1F];
    BSReadWriteLock lock;  // 0x78
};

// A queued request for an actor without a process.
struct Request
{
    void* source; // 0x00
    void* item;   // 0x08
};

struct Queue
{
    void TESContainer_ForEachContainerObject_lambda_b4aa06fd(Request* request); // queues the request
};

Queue* TESObjectREFR_HasContainer(); // the queue, if it exists
void*            BGSInventoryItem_GetScratchItem(); // the current source

struct Actor
{
    void TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e(void* item, bool immediateOnly);

    uint8_t            unk00[0xF8];
    Process* process; // 0xF8
};

// Adds the item to the actor's process, or queues it when the actor has none (unless only immediate adds are wanted).
void Actor::TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e(void* item, bool immediateOnly)
{
    Process* p = process;
    if (p)
    {
        ReadLocker locker(&p->lock);
        p->table.BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_e1a4d50e(item);
        return;
    }
    if (!immediateOnly)
    {
        Queue* queue = TESObjectREFR_HasContainer();
        if (queue)
        {
            Request request;
            request.source = BGSInventoryItem_GetScratchItem();
            request.item = item;
            queue->TESContainer_ForEachContainerObject_lambda_b4aa06fd(&request);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_e1a4d50e

// @f4 0x140fdc2b0
namespace ns_IsInArray_Projectile {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_Projectile(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Projectile

// @f4 0x140fdc310
namespace ns_IsInArray_Projectile_2 {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkInventoryKill_EventPtrArray& array, BSTEventSinkInventoryKill_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkInventoryKill_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Projectile_2

// @f4 0x140fdc370
namespace ns_IsInArray_Projectile_3 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTEventSink<ProjectileBeginUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkProjectileBeginUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkProjectileBeginUpdateEvent* a, const BSTEventSinkProjectileBeginUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key, BSTEventSinkProjectileBeginUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Projectile_3

// @f4 0x140fdc3d0
namespace ns_IsInArray_Projectile_4 {
struct BSTEventSinkProjectileBeginUpdateEvent;  // BSTEventSink<ProjectileBeginUpdateEvent>

// BSTArray<BSTEventSink<ProjectileBeginUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkProjectileBeginUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkProjectileBeginUpdateEventPtrArray& array, BSTEventSinkProjectileBeginUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkProjectileBeginUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_Projectile_4

// @f4 0x140fdc430
namespace ns_IsInArray_Projectile_5 {
// Private type for IsInArray_Projectile_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_Projectile_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_Projectile_5

// @f4 0x140fdc490
namespace ns_IsInArray_Projectile_6 {
struct SceneObject;

struct ObjectArray
{
    SceneObject** objects;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

bool IsInArray_Projectile_3(const ObjectArray* array, SceneObject* const& object)
{
    const uint32_t count = array->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
            break;
        if (array->objects[index] == object)
            found = index;
    }
    return found != uint32_t(-1);
}
}   // namespace ns_IsInArray_Projectile_6

// @f4 0x140fdc4f0
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSExplosion {
// src: RTTI
class BGSExplosion : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSExplosion; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSExplosion(Reader* reader, BGSExplosion** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSExplosion

// @f4 0x140fdc550
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMaterialType {
// src: RTTI
class BGSMaterialType : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSMaterialType; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSMaterialType(Reader* reader, BGSMaterialType** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSMaterialType*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSMaterialType

// @f4 0x140fdc5b0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe {
struct Node;
struct Leaf;

class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual Node* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual Leaf* unk40();
};

struct Node {
    uint8_t field00[0x128];
    Object** children;
    uint16_t capacity;
    uint16_t count;
};

struct Visitor {
    uint8_t* flag;
};

int BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(Object* object, Visitor* visitor)
{
    int result = 0;
    if (object)
    {
        if (object->unk40() != 0)
        {
            *visitor->flag = 1;
            result = 1;
        }
        else
        {
            Node* node = object->unk20();
            if (node != 0)
            {
                uint32_t count = node->count;
                uint32_t index = 0;
                while (index < count)
                {
                    if (result == 1)
                        break;
                    Object* child = node->children[index];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe(child, visitor);
                    ++index;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_e365d7fe

// @f4 0x140fdc670
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_198dabe5_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_198dabe5_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_198dabe5

// @f4 0x140fdc750
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_3951ba7e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_3951ba7e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_3951ba7e

// @f4 0x140fdc830
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_515f4878 {
struct Target { uint8_t pad00[0x28]; void* match; uint8_t pad30[0x24]; uint16_t cur; uint16_t found; };

struct NiNode;
struct ColObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();

};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    ColObj* colObj;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    Target* tgt;
    uint32_t operator()(ColObj* c) const {
        if (c == tgt->match) {
            tgt->found = tgt->cur;
        }
        ++tgt->cur;
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140fdc830
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject* child = node->children[i];
                res = Traverse(child, fn);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_515f4878

// @f4 0x140fdc900
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a {
// BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a: walks a scene graph depth first. Each node is handed to lambda_cbc23d4a_operator_call with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t lambda_cbc23d4a_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = lambda_cbc23d4a_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_cbc23d4a

// @f4 0x140fdc9c0
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Projectile {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_Projectile(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_Projectile(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Projectile(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Projectile

// @f4 0x140fdcb40
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcb60
namespace ns_BSTArray_ctor_Projectile {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Projectile(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Projectile

// @f4 0x140fdcb80
namespace ns_BSTArray_ctor_Projectile_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_Projectile_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_Projectile_2

// @f4 0x140fdcba0
namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Projectile_ImpactData_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcbc0
namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Projectile_WobbleControl_BSTArrayHeapAllocator_ctor

// @f4 0x140fdcc80
namespace ns_BSTEventSource_InventoryKill_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCC80 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCC80();
};

// Starts unlocked with empty lists.
LockedLists140FDCC80::LockedLists140FDCC80() : flag(false)
{
}
}   // namespace ns_BSTEventSource_InventoryKill_Event_ctor

// @f4 0x140fdccf0
namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140FDCCF0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140FDCCF0();
};

// Starts unlocked with empty lists.
LockedLists140FDCCF0::LockedLists140FDCCF0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_ProjectileBeginUpdateEvent_ctor

// @f4 0x140fdcee0
namespace ns_hknpShapeCastQuery_ctor_hknpBody_hkVector4f {
struct hknpShape;

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

class hknpBody
{
public:
    hkTransformf m_transform;               // 00
    uint32_t m_flags;                       // 40
    uint32_t m_collisionFilterInfo;         // 44
    const hknpShape* m_shape;               // 48
    uint64_t m_aabbLow;                     // 50 (hkAabb16, first half)
    uint64_t m_aabbHigh;                    // 58 (hkAabb16, second half)
    uint32_t m_id;                          // 60
    uint32_t m_nextAttachedBodyId;          // 64
    uint32_t m_motionId;                    // 68
    uint32_t m_broadPhaseId;                // 6c
    uint16_t m_materialId;                  // 70
    uint8_t m_qualityId;                    // 72
    uint8_t m_timAngle;                     // 73
    uint16_t m_maxTimDistance;              // 74
    uint16_t m_maxContactDistance;          // 76
    uint32_t m_indexIntoActiveListOrDeactivatedIslandId; // 78
    uint16_t m_radiusOfComCenteredBoundingSphere; // 7c
    uint8_t m_spuFlags;                     // 7e
    uint8_t m_shapeSizeDiv16;               // 7f
    uint64_t m_motionToBodyRotation;        // 80
    uint64_t m_userData;                    // 88
};

class hknpCollisionQuery
{
public:
    hknpCollisionQuery()
    {
        uiUnknown00 = 0;
        m_materialId = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
        ucUnknown18 = 0;
    }

    uint64_t uiUnknown00;                   // meaning unknown
    uint16_t m_materialId;                  // 08 (guess: filter data, copied from hknpBody)
    uint32_t m_collisionFilterInfo;         // 0c (guess: filter data, copied from hknpBody)
    uint64_t m_userData;                    // 10 (guess: filter data, copied from hknpBody)
    uint8_t ucUnknown18;                    // meaning unknown
    const hknpShape* m_shape;               // 20
    uint64_t uiUnknown28;                   // meaning unknown
};

class hknpShapeCastQuery : public hknpCollisionQuery
{
public:
    hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end);

    hkcdRay m_ray;                          // 30
    float m_accuracy;                       // 60
    float m_startTolerance;                 // 64
    float m_hitTolerance;                   // 68
    const hknpBody* m_body;                 // 70
};

// src: PC_PDB_2019 0x140fdcee0
hknpShapeCastQuery::hknpShapeCastQuery(const hknpBody& body, const hkVector4f& end)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
    m_shape = body.m_shape;
    m_body = &body;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;

    hkVector4f direction;
    direction.setSub(end, body.m_transform.getTranslation());
    direction.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    direction.zeroIfTrue(direction.equalZero());
    hkVector4f inverse;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
    inverse.setInt24W(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    m_ray.m_direction = direction;
    m_ray.m_invDirection = inverse;
    m_ray.m_origin = body.m_transform.getTranslation();
}
}   // namespace ns_hknpShapeCastQuery_ctor_hknpBody_hkVector4f

// @f4 0x140fdcfd0
namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkInventoryKill_Event;  // BSTEventSink<InventoryKill::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<InventoryKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkInventoryKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkInventoryKill_EventPtrArray::BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_InventoryKill_Event_BSTArrayHeapAllocator_dtor
