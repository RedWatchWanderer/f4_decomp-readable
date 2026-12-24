// Functions of shared/havok/TEShavokUtilities in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14063d1d0
namespace ns_hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities {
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
void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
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
}   // namespace ns_hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities

// @f4 0x14063d510
namespace ns_hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities {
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

void hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped_TEShavokUtilities(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape_TEShavokUtilities(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace ns_hknpClosestPointFuncs_compoundVsCompound_TEShavokUtilities

// @f4 0x1429d9be0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TEShavokUtilities

// @f4 0x1429d9c10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TEShavokUtilities {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TEShavokUtilities(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TEShavokUtilities

// @f4 0x1429d9c20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities

// @f4 0x1429d9c30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_2

// @f4 0x1429d9c40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TEShavokUtilities_3

// @f4 0x1429d9c50
namespace ns_init_DEG_15_TEShavokUtilities {
extern float DEG_1_TEShavokUtilities;
extern float real_41700000;
extern float DEG_15_TEShavokUtilities;

void init_DEG_15_TEShavokUtilities()
{
	DEG_15_TEShavokUtilities = real_41700000 * DEG_1_TEShavokUtilities;
}
}   // namespace ns_init_DEG_15_TEShavokUtilities

// @f4 0x1429d9c70
namespace ns_init_DEG_1_TEShavokUtilities {
extern float DEG_TO_RAD_TEShavokUtilities;
extern float DEG_1_TEShavokUtilities;

void init_DEG_1_TEShavokUtilities()
{
    DEG_1_TEShavokUtilities = DEG_TO_RAD_TEShavokUtilities;
}
}   // namespace ns_init_DEG_1_TEShavokUtilities

// @f4 0x1429d9c90
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TEShavokUtilities {
extern unsigned char EmptyIdentifierSC_TEShavokUtilities[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TEShavokUtilities()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TEShavokUtilities, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TEShavokUtilities

// @f4 0x1429d9ca0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TEShavokUtilities {
extern float fHk2BSScaleSC_TEShavokUtilities;
extern float fBS2HkScaleSC_TEShavokUtilities;

float init_bhkConvert_fBS2HkScaleSC_TEShavokUtilities()
{
    fBS2HkScaleSC_TEShavokUtilities = 1.0f / fHk2BSScaleSC_TEShavokUtilities;
    return 1.0f / fHk2BSScaleSC_TEShavokUtilities;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TEShavokUtilities

// @f4 0x1429d9cc0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities {
extern float DEG_15_TEShavokUtilities;
extern float fMaxAngleToConsiderForwardC_TEShavokUtilities;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities()
{
    fMaxAngleToConsiderForwardC_TEShavokUtilities = DEG_15_TEShavokUtilities;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TEShavokUtilities

// @f4 0x1429d9ce0
namespace ns_init_Movement_Constants_fSmallAngleS_TEShavokUtilities {
extern float DEG_1_TEShavokUtilities;
extern float fSmallAngleS_TEShavokUtilities;

void init_Movement_Constants_fSmallAngleS_TEShavokUtilities()
{
    fSmallAngleS_TEShavokUtilities = DEG_1_TEShavokUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TEShavokUtilities

// @f4 0x1429d9d00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities {
extern float DEG_1_TEShavokUtilities;
extern float fSmallAngleSpeedS_TEShavokUtilities;

void init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities()
{
    fSmallAngleSpeedS_TEShavokUtilities = DEG_1_TEShavokUtilities;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TEShavokUtilities

// @f4 0x1429d9d20
namespace ns_init_bhkConvert_vBS2HkScaleSC_TEShavokUtilities {
extern float fBS2HkScaleSC_TEShavokUtilities;
extern float vBS2HkScaleSC_TEShavokUtilities;
extern float vBS2HkScaleSC_m128_f32_1_TEShavokUtilities;
extern float vBS2HkScaleSC_m128_f32_2_TEShavokUtilities;

void init_bhkConvert_vBS2HkScaleSC_TEShavokUtilities()
{
	vBS2HkScaleSC_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
	vBS2HkScaleSC_m128_f32_1_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
	vBS2HkScaleSC_m128_f32_2_TEShavokUtilities = fBS2HkScaleSC_TEShavokUtilities;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TEShavokUtilities

// @f4 0x1429d9d50
namespace ns_init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities {
extern float fHk2BSScaleSC_TEShavokUtilities;
extern float vHk2BSScaleSC_TEShavokUtilities;
extern float vHk2BSScaleSC_m128_f32_1_TEShavokUtilities;
extern float vHk2BSScaleSC_m128_f32_2_TEShavokUtilities;

void init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities()
{
	vHk2BSScaleSC_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
	vHk2BSScaleSC_m128_f32_1_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
	vHk2BSScaleSC_m128_f32_2_TEShavokUtilities = fHk2BSScaleSC_TEShavokUtilities;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TEShavokUtilities
