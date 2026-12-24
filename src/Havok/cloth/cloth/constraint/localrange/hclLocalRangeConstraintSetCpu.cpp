// Functions of Havok/cloth/cloth/constraint/localrange/hclLocalRangeConstraintSetCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141f85330
namespace ns_hclLocalRangeConstraintSet_ctor_void {
extern void* hclLocalRangeConstraintSet_vftable[]; // ??_7hclLocalRangeConstraintSet@@6B@

void hclConstraintSet_ctor_hclConstraintSetType(void* object, int type); // base constructor

#pragma pack(push, 4)
// src: RTTI (Havok cloth hclLocalRangeConstraintSet)
struct hclLocalRangeConstraintSet_141f85330
{
    hclLocalRangeConstraintSet_141f85330* hclLocalRangeConstraintSet_ctor(); // constructor

    void**   vtable;   // 0x00
    uint8_t  unk08[0x18];
    struct Settings
    {
        void Init()
        {
            flags = 0x80000000;
            unk00 = NULL;
            unk08 = 0;
        }

        void*    unk00; // 0x20
        uint32_t unk08; // 0x28
        uint32_t flags; // 0x2c
        uint8_t  unk10[4];
        float    scale; // 0x34
        float    unk18; // 0x38
    } settings;
};
#pragma pack(pop)

hclLocalRangeConstraintSet_141f85330* hclLocalRangeConstraintSet_141f85330::hclLocalRangeConstraintSet_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, 5);
    vtable = hclLocalRangeConstraintSet_vftable;
    settings.Init();
    settings.scale = 1.0f;
    settings.unk18 = 0.0f;
    return this;
}
}   // namespace ns_hclLocalRangeConstraintSet_ctor_void

// @f4 0x141f85380
namespace ns_hclLocalRangeConstraintSet_dtor {
// src: Havok SDK (hkMemoryAllocator virtual order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;     // hkContainerHeapAllocator::s_alloc

struct Range
{
    char data[0x10];
};

// src: Havok SDK (hkArray layout and flags)
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

class hclConstraintSet_dtor_
{
public:
    virtual ~hclConstraintSet_dtor_() throw();
    char pad08[0x20 - 8];
};

class hclLocalRangeConstraintSet : public hclConstraintSet_dtor_
{
public:
    virtual ~hclLocalRangeConstraintSet() throw();

    hkArray<Range> ranges;    // 0x20
};

hclLocalRangeConstraintSet::~hclLocalRangeConstraintSet() throw()
{
    ranges.clearAndDeallocate();
}
}   // namespace ns_hclLocalRangeConstraintSet_dtor

// @f4 0x141f853f0
namespace ns_hclLocalRangeConstraintSet_spuSupported {
unsigned char* hclLocalRangeConstraintSet_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclLocalRangeConstraintSet_spuSupported

// @f4 0x141f85400
namespace ns_hclLocalRangeConstraintSet_getBufferUsage {
struct hclBufferUsage {enum Component {Position=0,Normal=1};};
class hclBufferUsageTracker {public:void flagVertexRead(unsigned int,unsigned int,hclBufferUsage::Component);};
enum hclConstraintSetType {UnknownConstraintSet=0};
class hclConstraintSet:public hkReferencedObject {
public:hkStringPtr m_name;hkEnum<hclConstraintSetType,unsigned int> m_type;
};
class hclLocalRangeConstraintSet:public hclConstraintSet {
public:
    struct LocalConstraint {unsigned short m_particleIndex,m_referenceVertex;float m_maximumDistance,m_maxNormalDistance,m_minNormalDistance;};
    hkArray<LocalConstraint,hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    virtual void getBufferUsage(hclBufferUsageTracker& tracker)const;
};
// src: PC_PDB_2019 0x141f85400
void hclLocalRangeConstraintSet::getBufferUsage(hclBufferUsageTracker& tracker)const {
    for(int i=0;i<m_localConstraints.getSize();++i) {
        const LocalConstraint& constraint=m_localConstraints[i];
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Position);
        tracker.flagVertexRead(m_referenceMeshBufferIdx,constraint.m_referenceVertex,hclBufferUsage::Normal);
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_getBufferUsage

// @f4 0x141f85490
namespace ns_hclLocalRangeConstraintSet_spuElfsSupported {
class hclLocalRangeConstraintSet;

unsigned int hclLocalRangeConstraintSet_spuElfsSupported(const hclLocalRangeConstraintSet*)
{
    return 0x1u;
}
}   // namespace ns_hclLocalRangeConstraintSet_spuElfsSupported

// @f4 0x141f854a0
namespace ns_hclLocalRangeConstraintSet_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long slot);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_2382[];

class hclSimClothInstance;
class hclClothInstance;
struct hclBuffer;

struct hkMonitorStreamEntry {
    const char* m_commandAndMonitor;
    unsigned int m_time;
};

struct hkMonitorStream {
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

struct hclVectorBuffer {
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned int m_flags;
};

struct hclTriangleBuffer {
    const void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned char m_use16BitsIndices;
    char m_pad[2];
};

struct hclBuffer {
    char m_pad0[0x10];
    hclVectorBuffer m_positions;
    hclTriangleBuffer m_triangles;
    hclVectorBuffer m_normals;
    char m_pad1[0xB0];
    unsigned int m_currentShadowIndex;
};

struct hclVector4fArray {
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hclBufferArray {
    hclBuffer** m_data;
    int m_size;
    int m_capacityAndFlags;
    hclBuffer* operator[](int index) const { return m_data[index]; }
};

class hclSimClothInstance {
public:
    char m_pad0[0x18];
    hclVector4fArray m_particlePositions;
    hclVector4fArray m_particlePositionsPrevious;
};

class hclClothInstance {
public:
    char m_pad0[0x30];
    hclBufferArray m_buffers;
};

void hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_2(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_3(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_4(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_2(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_3(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_4(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_5(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_6(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_7(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);
void hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_8(const void* self, hkVector4f* positions, hkVector4f* previous, hclBuffer* buffer, int shape, hkVector4f stiffness);

class hclConstraintSet {
public:
    struct EmptyFunctor {};
    struct PreserveVelocityFunctor {};
    char m_pad[0x18];
    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
};

class hclLocalRangeConstraintSet : public hclConstraintSet {
public:
    enum ShapeType { SHAPE_SPHERE, SHAPE_CAPSULE };
    struct LocalConstraint {};
    hkArray<LocalConstraint, hkContainerHeapAllocator> m_localConstraints;
    unsigned int m_referenceMeshBufferIdx;
    float m_stiffness;
    ShapeType m_shapeType;
    hkBool m_applyNormalComponent;

    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;
};

__forceinline hkVector4f makeStiffnessVector(float value)
{
    hkVector4f result;
    result.setAll(value);
    return result;
}

// src: PC_PDB_2019 0x141f854a0
void hclLocalRangeConstraintSet::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const
{
    (void)index;
    if (constraintStiffness > 0.0f) {
        hclBuffer* buffer = clothInstance->m_buffers[(int)clothInstance->m_buffers[(int)m_referenceMeshBufferIdx]->m_currentShadowIndex];
        hkVector4f* positions = simClothInstance->m_particlePositions.m_data;
        hkVector4f* previous = simClothInstance->m_particlePositionsPrevious.m_data;
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = string_2382;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
        bool positionsUseSimd = (buffer->m_positions.m_flags & 1) != 0;
        bool hasNormals = m_applyNormalComponent && buffer->m_normals.m_bufferStart != nullptr;
        bool normalsUseSimd = hasNormals && (buffer->m_normals.m_flags & 1) != 0;
        if (hasNormals) {
            if (positionsUseSimd) {
                if (normalsUseSimd) {
                    if (preserveVelocity) {
                        hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_6(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    } else {
                        hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_5(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                    }
                } else if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_8(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_7(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (normalsUseSimd) {
                if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_4(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_3(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu_2(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            } else {
                hclLocalRangeConstraintSet_applyCpu_PN_hclLocalRangeConstraintSetCpu(this, positions, previous, buffer, (int)m_shapeType, makeStiffnessVector(constraintStiffness));
            }
        } else {
            if (positionsUseSimd) {
                if (preserveVelocity) {
                    hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_4(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                } else {
                    hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_3(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
                }
            } else if (preserveVelocity) {
                hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu_2(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            } else {
                hclLocalRangeConstraintSet_applyCpu_P_hclLocalRangeConstraintSetCpu(this, positions, previous, buffer, makeStiffnessVector(constraintStiffness));
            }
        }
        if (stream->m_end < stream->m_capacityMinus16) {
            hkMonitorStreamEntry* entry = (hkMonitorStreamEntry*)stream->m_end;
            entry->m_commandAndMonitor = string_92;
            entry->m_time = (unsigned int)__rdtsc();
            stream->m_end = (char*)(entry + 1);
        }
    }
}
}   // namespace ns_hclLocalRangeConstraintSet_apply

// @f4 0x141f86080
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_3 {
// Local-range cylinder constraint kernel: projects a cloth particle back onto the
// surface of a cylinder centred at a reference mesh vertex along its world-space normal,
// clamping radial distance (scaled by constraintStiffness) and axial bounds while
// preserving the particle's pre-correction velocity.

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkFloat32 m_maximumDistance;    // 0x04
        hkFloat32 m_maxNormalDistance;  // 0x08
        hkFloat32 m_minNormalDistance;  // 0x0C
    };
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*, const hclLocalRangeConstraintSet::LocalConstraint&,
                                  const hclBuffer&, unsigned short, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86080
template<>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    unsigned short indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;

    // Q14: the first distance is read with load<1>, not setFromFloat: both are movss + shufps,
    // but setFromFloat here makes the compiler drop the rbx home-slot save (push rbx instead).
    hkSimdFloat32 maximumDistance;
    maximumDistance.load<1>(&localConstraint.m_maximumDistance);

    // SIMD-accessor position fetch (64-bit stride offset, aligned hkVector4f) and
    // float-accessor normal fetch (32-bit stride offset, unaligned 4-float load).
    const hkVector4f referencePosition = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_positions.m_bufferStart + static_cast<hkUlong>(referenceVertex) * referenceBuffer.m_positions.m_stride);
    hkVector4f referenceNormal;
    referenceNormal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_normals.m_bufferStart + referenceVertex * referenceBuffer.m_normals.m_stride));

    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    // Q14: the particle index is read after the reference vertex transform, not before: read
    // earlier, the compiler keeps the reference buffer in r9 and saves only rbx (push rbx),
    // whereas the game stores rbx in its home slot and pushes rdi for the particle positions.
    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, center);

    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePositionsPrev[particleIndex]);

    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, axis);

    hkVector4f displacement;
    displacement.setSub(position, center);
    const hkSimdFloat32 axialDistance = displacement.dot<3>(axis);

    hkVector4f projection;
    projection.setAddMul(center, axis, axialDistance);

    hkVector4f radialDirection;
    radialDirection.setSub(position, projection);
    radialDirection.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radialDirection.fastNormalizeWithLength3();

    hkSimdFloat32 upperError = maxNormalDistance - axialDistance;
    upperError.setMin(upperError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f upperCorrection;
    upperCorrection.setMul(upperError, axis);

    hkSimdFloat32 lowerError = axialDistance - minNormalDistance;
    lowerError.setMin(lowerError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f lowerCorrection;
    lowerCorrection.setMul(lowerError, axis);

    hkSimdFloat32 radialError = (maximumDistance - radialDistance) * constraintStiffness;
    radialError.setMin(radialError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f result;
    result.setMul(radialError, radialDirection);
    result.add(position);
    result.sub(lowerCorrection);
    result.add(upperCorrection);

    particlePositions[particleIndex] = result;
    result.sub(velocity);
    particlePositionsPrev[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_3

// @f4 0x141f86460
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_4 {
struct hclBufferRange
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

struct hclBuffer
{
    void* m_vtable;
    unsigned long long m_unk08;
    hclBufferRange m_positions;
    hclBufferRange m_normals;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    hkTransformf m_worldFromMesh;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclConstraintSet
{
    struct EmptyFunctor {};
};

struct NoOffsetCalc {};

struct hclFloatVectorAccessor
{
    const hkUint8* m_data;
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + i * r.m_stride) {}
    __forceinline hkVector4f get() const
    {
        hkVector4f v;
        v.m_quad = _mm_loadu_ps((const float*)m_data);
        return v;
    }
};

struct hclSimdVectorAccessor
{
    const hkVector4f* m_data;
    __forceinline hclSimdVectorAccessor(const hclBufferRange& r, hkUint64 i)
        : m_data((const hkVector4f*)((const hkUint8*)r.m_bufferStart + r.m_stride * i)) {}
    __forceinline hkVector4f get() const
    {
        return *m_data;
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86460
template <>
void _executeLocalRangePNCylinder<hclSimdVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclSimdVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclFloatVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkVector4f localPosition = positionAccessor.get();
    hkVector4f localNormal = normalAccessor.get();

    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f referencePosition;
    {
        hkVector4f b0; b0.setBroadcast<0>(localPosition);
        hkVector4f b1; b1.setBroadcast<1>(localPosition);
        hkVector4f b2; b2.setBroadcast<2>(localPosition);
        referencePosition.setAddMul(referenceBuffer.m_worldFromMesh.getTranslation(), rotation.getColumn<0>(), b0);
        referencePosition.addMul(rotation.getColumn<1>(), b1);
        referencePosition.addMul(rotation.getColumn<2>(), b2);
    }
    const int particleIndex = localConstraint.m_particleIndex;
    const hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    hkVector4f projected; projected.setAddMul(referencePosition, referenceNormal, normalDistance);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_4

// @f4 0x141f86830
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_5 {
// Local-range cylinder constraint kernel: projects a cloth particle back onto the
// surface of a cylinder centred at a reference mesh vertex along its world-space normal,
// clamping radial distance (scaled by constraintStiffness) and axial bounds while
// preserving the particle's pre-correction velocity.

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

struct hclFloatVectorAccessor;
struct hclSimdVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class PreserveVelocityFunctor;
};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // 0x00
        hkUint16 m_referenceVertex;     // 0x02
        hkFloat32 m_maximumDistance;    // 0x04
        hkFloat32 m_maxNormalDistance;  // 0x08
        hkFloat32 m_minNormalDistance;  // 0x0C
    };
};

template<class PositionAccessor, class NormalAccessor, class OffsetCalc, class VelocityFunctor>
void _executeLocalRangePNCylinder(hkVector4f*, hkVector4f*, const hclLocalRangeConstraintSet::LocalConstraint&,
                                  const hclBuffer&, unsigned short, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f86830
template<>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    unsigned short /*indexOffset*/, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    hkSimdFloat32 maximumDistance;
    maximumDistance.setFromFloat(localConstraint.m_maximumDistance);

    // Float-accessor position load (32-bit stride offset, unaligned load) and
    // SIMD-accessor normal load (64-bit stride offset, aligned hkVector4f).
    hkVector4f referencePosition;
    referencePosition.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkFloat32*>(
        referenceBuffer.m_positions.m_bufferStart + referenceVertex * referenceBuffer.m_positions.m_stride));
    const hkVector4f referenceNormal = *reinterpret_cast<const hkVector4f*>(
        referenceBuffer.m_normals.m_bufferStart + static_cast<hkUlong>(referenceVertex) * referenceBuffer.m_normals.m_stride);

    // Q14: load<1> after the reference vertex fetches keeps referencePosition in xmm1
    // and m_worldFromMesh col1 in xmm2 while preserving the rbx/r10/r11 GPR layout.
    hkSimdFloat32 maxNormalDistance;
    maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);
    hkSimdFloat32 minNormalDistance;
    minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f center;
    referenceBuffer.m_worldFromMesh.transformPosition(referencePosition, center);

    // Q14: particleIndex is read after the reference vertex transform so the index stays in
    // rcx with particlePositions saved in rbx.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePositionsPrev[particleIndex]);

    hkVector4f axis;
    referenceBuffer.m_worldFromMesh.transformDirection(referenceNormal, axis);

    hkVector4f displacement;
    displacement.setSub(position, center);
    const hkSimdFloat32 axialDistance = displacement.dot<3>(axis);

    // Q14: direct _mm_add_ps/_mm_mul_ps puts axialDistance first in the multiply so the
    // copy into xmm0 takes axialDistance (xmm4) rather than axis (xmm8).
    hkVector4f projection;
    projection.m_quad = _mm_add_ps(_mm_mul_ps(axialDistance.m_real, axis.m_quad), center.m_quad);

    hkVector4f radialDirection;
    radialDirection.setSub(position, projection);
    radialDirection.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radialDirection.fastNormalizeWithLength3();

    hkSimdFloat32 upperError = maxNormalDistance - axialDistance;
    upperError.setMin(upperError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f upperCorrection;
    upperCorrection.setMul(upperError, axis);

    hkSimdFloat32 lowerError = axialDistance - minNormalDistance;
    lowerError.setMin(lowerError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f lowerCorrection;
    lowerCorrection.setMul(lowerError, axis);

    hkSimdFloat32 radialError = (maximumDistance - radialDistance) * constraintStiffness;
    radialError.setMin(radialError, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkVector4f result;
    result.setMul(radialError, radialDirection);
    result.add(position);
    result.sub(lowerCorrection);
    result.add(upperCorrection);

    particlePositions[particleIndex] = result;
    result.sub(velocity);
    particlePositionsPrev[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_5

// @f4 0x141f86c00
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_6 {
struct hclBufferRange
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

struct hclBuffer
{
    void* m_vtable;
    unsigned long long m_unk08;
    hclBufferRange m_positions;
    hclBufferRange m_normals;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    hkTransformf m_worldFromMesh;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclConstraintSet
{
    struct EmptyFunctor {};
};

struct NoOffsetCalc {};

struct hclFloatVectorAccessor
{
    const hkUint8* m_data;
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + r.m_stride * i) {}
    __forceinline hkVector4f get() const
    {
        hkVector4f v;
        v.m_quad = _mm_loadu_ps((const float*)m_data);
        return v;
    }
};

struct hclSimdVectorAccessor
{
    const hkVector4f* m_data;
    __forceinline hclSimdVectorAccessor(const hclBufferRange& r, hkUint64 i)
        : m_data((const hkVector4f*)((const hkUint8*)r.m_bufferStart + r.m_stride * i)) {}
    __forceinline void get(hkVector4f& v) const
    {
        v.m_quad = m_data->m_quad;
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f86c00
template <>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const hkUint16 referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclFloatVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclSimdVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);
    hkVector4f localPosition = positionAccessor.get();
    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkVector4f localNormal; normalAccessor.get(localNormal);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f referencePosition;
    {
        hkVector4f b0; b0.setBroadcast<0>(localPosition);
        hkVector4f b1; b1.setBroadcast<1>(localPosition);
        hkVector4f b2; b2.setBroadcast<2>(localPosition);
        referencePosition.setAddMul(referenceBuffer.m_worldFromMesh.getTranslation(), rotation.getColumn<0>(), b0);
        referencePosition.addMul(rotation.getColumn<1>(), b1);
        referencePosition.addMul(rotation.getColumn<2>(), b2);
    }
    const int particleIndex = localConstraint.m_particleIndex;
    hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    // Q14: the original multiplies the broadcast distance into the normal and adds the position in one step
    hkVector4f projected; projected.m_quad = _mm_add_ps(_mm_mul_ps(normalDistance.m_real, referenceNormal.m_quad), referencePosition.m_quad);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialLengthSquared = radial.lengthSquared3();
    const hkSimdFloat32 radialInvLength = radialLengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    radial.mul(radialInvLength);
    const hkSimdFloat32 radialDistance = radialLengthSquared * radialInvLength;

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_6

// @f4 0x141f873a0
namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_8 {
struct hclBufferRange
{
    void* m_bufferStart;
    unsigned int m_numElements;
    unsigned char m_stride;
    unsigned long long m_unk10;
    unsigned long long m_unk18;
    unsigned long long m_unk20;
};

struct hclBuffer
{
    void* m_vtable;
    unsigned long long m_unk08;
    hclBufferRange m_positions;
    hclBufferRange m_normals;
    void* m_unk60;
    void* m_unk68;
    void* m_unk70;
    void* m_unk78;
    hkTransformf m_worldFromMesh;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

struct hclConstraintSet
{
    struct EmptyFunctor {};
};

struct NoOffsetCalc {};

struct hclFloatVectorAccessor
{
    const hkUint8* m_data;
    __forceinline hclFloatVectorAccessor(const hclBufferRange& r, int i) : m_data((const hkUint8*)r.m_bufferStart + r.m_stride * i) {}
    __forceinline void get(hkVector4f& v) const
    {
        v.m_quad = _mm_loadu_ps((const float*)m_data);
    }
};

template <typename PositionAccessor, typename NormalAccessor, typename OffsetCalc, typename ConstraintFunctor>
void _executeLocalRangePNCylinder(hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f873a0
template <>
void _executeLocalRangePNCylinder<hclFloatVectorAccessor, hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePositionsPrev,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint, const hclBuffer& referenceBuffer,
    hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    const int referenceVertex = localConstraint.m_referenceVertex;
    const hkMatrix3f& rotation = referenceBuffer.m_worldFromMesh.getRotation();

    hclFloatVectorAccessor positionAccessor(referenceBuffer.m_positions, referenceVertex);
    hclFloatVectorAccessor normalAccessor(referenceBuffer.m_normals, referenceVertex);

    hkVector4f localPosition; positionAccessor.get(localPosition);

    hkSimdFloat32 maximumDistance; maximumDistance.load<1>(&localConstraint.m_maximumDistance);
    hkSimdFloat32 maxNormalDistance; maxNormalDistance.load<1>(&localConstraint.m_maxNormalDistance);

    hkVector4f localNormal; normalAccessor.get(localNormal);

    hkSimdFloat32 minNormalDistance; minNormalDistance.load<1>(&localConstraint.m_minNormalDistance);

    hkVector4f referencePosition;
    {
        hkVector4f b0; b0.setBroadcast<0>(localPosition);
        hkVector4f b1; b1.setBroadcast<1>(localPosition);
        hkVector4f b2; b2.setBroadcast<2>(localPosition);
        referencePosition.setAddMul(referenceBuffer.m_worldFromMesh.getTranslation(), rotation.getColumn<0>(), b0);
        referencePosition.addMul(rotation.getColumn<1>(), b1);
        referencePosition.addMul(rotation.getColumn<2>(), b2);
    }
    const int particleIndex = localConstraint.m_particleIndex;
    const hkVector4f particle = particlePositions[particleIndex];
    hkVector4f referenceNormal; referenceNormal._setRotatedDir(rotation, localNormal);

    hkVector4f delta; delta.setSub(particle, referencePosition);
    const hkSimdFloat32 normalDistance = delta.dot<3>(referenceNormal);

    hkVector4f projected; projected.setAddMul(referencePosition, referenceNormal, normalDistance);
    hkVector4f radial; radial.setSub(particle, projected);
    radial.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 radialDistance = radial.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 radialError; radialError.setMin((maximumDistance - radialDistance) * constraintStiffness, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 minError; minError.setMin(normalDistance - minNormalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 maxError; maxError.setMin(maxNormalDistance - normalDistance, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result; result.setAddMul(particle, radial, radialError);
    result.subMul(referenceNormal, minError);
    result.addMul(referenceNormal, maxError);
    particlePositions[particleIndex] = result;
}
}   // namespace ns_executeLocalRangePNCylinder_hclLocalRangeConstraintSetCpu_8

// @f4 0x141f87570
namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).

struct NoOffsetCalc {};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation preserves the particle's velocity across the constraint
    // correction (velocity = position - prevPosition before, prevPosition = position - velocity after).
    struct PreserveVelocityFunctor {};
}

// The accessor names how the reference vertices are read (aligned hkVector4f per vertex).
struct hclSimdVectorAccessor {};

struct hclVectorBuffer
{
    const hkUint8* m_bufferStart;       // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkUint32 m_flags;                   // 0x10
};

struct hclTriangleBuffer
{
    const void* m_bufferStart;          // 0x00
    hkUint32 m_numElements;             // 0x08
    hkUint8 m_stride;                   // 0x0C
    hkBool m_use16BitsIndices;          // 0x0D
};

// A cloth buffer: reference vertices at m_positions (+0x10), m_worldFromMesh (+0x80) places them in world space.
class hclBuffer : public hkReferencedObject
{
public:
    hclVectorBuffer m_positions;        // 0x10
    hclTriangleBuffer m_triangles;      // 0x28
    hclVectorBuffer m_normals;          // 0x38
    hclVectorBuffer m_tangents;         // 0x50
    hclVectorBuffer m_biTangents;       // 0x68
    hkMatrix4f m_worldFromMesh;         // 0x80
    hkMatrix4f m_meshFromWorld;         // 0xC0
    hkUint32 m_currentShadowIndex;      // 0x100
};

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87570
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint16 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_positions.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_positions.m_bufferStart);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the stores reuse; this puts the index in rcx with the positions
    // pointer copied to r11, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    hkVector4f position = particlePositions[particleIndex];
    hkVector4f velocity;
    velocity.setSub(position, particlePrevPositions[particleIndex]);

    hkVector4f refPos; referenceBuffer.m_worldFromMesh.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    direction.mul(invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu

// @f4 0x141f87660
namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_2 {
// The local range constraint keeps one cloth particle inside a sphere around a vertex of the
// reference buffer (mesh space vertex, placed in world space by the buffer's transform).

struct NoOffsetCalc {};

class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;       // particle the constraint acts on
        hkUint16 m_referenceVertex;     // vertex of the reference buffer the sphere is centred on
        hkReal m_maximumDistance;       // radius of the sphere
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation adds nothing: the particle is moved, its previous position is left alone.
    // The type is only the tag of the instantiation.
    struct EmptyFunctor {};
}

// The accessor names how the particle positions are read (one hkVector4f per particle).
struct hclSimdVectorAccessor {};

// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
class hclBuffer
{
public:
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;
};

template <typename taVectorAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87660
template <>
void _executeLocalRangeP<hclSimdVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, hkUint32 indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    const hkUlong referenceVertex = localConstraint.m_referenceVertex;
    const hkUlong refOffset = referenceVertex * referenceBuffer.m_stride;
    const hkVector4f refVertex = *reinterpret_cast<const hkVector4f*>(refOffset + referenceBuffer.m_data);

    // Q14: the particle index and its position are read after the reference vertex statement and the index is
    // kept in a 32 bit local that the store reuses; this is what puts the index in rcx with the positions
    // pointer copied to r10, as in the game's code.
    const hkUint32 particleIndex = localConstraint.m_particleIndex;
    const hkVector4f position = particlePositions[particleIndex];

    hkVector4f refPos; referenceBuffer.m_transform.transformPosition(refVertex, refPos);

    // Direction from the reference position to the particle, epsilon so that it is never zero; its approximate
    // length and unit vector (12 bit reciprocal square root, zero when the squared length is not positive).
    hkVector4f direction;
    direction.setSub(position, refPos);
    direction.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength =
        lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkVector4f unitDirection;
    unitDirection.setMul(direction, invLength);

    // Pull the particle back by the amount it is outside the sphere, scaled by the stiffness; never a push.
    hkSimdFloat32 correction = (maxDistance - length) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(correction, unitDirection);
}
}   // namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_2

// @f4 0x141f87730
namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_3 {
// The two constants of the local range constraint: HK_QUADREAL_EPS (added to the direction before it is
// normalised) and HK_QUADREAL_0 (the correction is never a push).
extern "C" const hkQuadReal g_vectorfConstants_35_m128_f32_0;
extern "C" const hkQuadReal g_vectorfConstants_2_m128_f32_0;

struct NoOffsetCalc
{
    hkUint16 m_offset;
};

struct hclLocalRangeConstraintSet
{
    struct LocalConstraint
    {
        hkUint16 m_particleIndex;
        hkUint16 m_referenceVertex;
        hkReal m_maximumDistance;
        hkReal m_maxNormalDistance;
        hkReal m_minNormalDistance;
    };
};

namespace hclConstraintSet
{
    // The functor of this instantiation keeps the particle's velocity when the constraint moves it:
    // velocity = position - prevPosition before the correction, prevPosition = position - velocity after it.
    // The bytes show that work written out in the body of _executeLocalRangeP, so the type is only the tag.
    struct PreserveVelocityFunctor {};
}

// The accessor names how the reference buffer is read (float vertices, one hkVector4f per vertex); the read
// itself is hclBuffer::getPosition below.
struct hclFloatVectorAccessor {};

// A cloth buffer: reference vertices at m_data, m_stride bytes apart, in mesh space; m_transform places them in world space.
struct hclBuffer
{
    void* m_owner;
    void* m_buffer;
    const hkUint8* m_data;
    hkUint32 m_numElements;
    hkUint8 m_stride;
    hkVector4f m_reserved[6];
    hkMatrix4f m_transform;

    // Q14: the reference vertex is read through an inlined member taking the vertex pointer; the pointer itself
    // is formed by the caller (see _executeLocalRangeP), which is what fixes the register of the loaded vertex.
    __forceinline void getPosition(const hkFloat32* referenceVertex, hkVector4f& referencePosition) const
    {
        hkVector4f vertex; vertex.load<4, HK_IO_NATIVE_ALIGNED>(referenceVertex);
        m_transform.transformPosition(vertex, referencePosition);
    }
};

// Q14: the particle's position and its velocity are fetched by two plain inline helpers that the compiler
// inlines late (argument 1 is the particle index, the buffers follow); this is what puts the index in rcx
// and the positions pointer in r11, as in the game's code. They are declared before their use.
inline void fetchLocalRange(hkUint32 particleIndex, hkVector4f* particlePositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                            const hclBuffer& referenceBuffer, hkVector4f* particlePrevPositions, hkVector4f& position)
{
    position = particlePositions[particleIndex];
}

inline void fetchVelocity(int particleIndex, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                          const hclBuffer& referenceBuffer, hkVector4f* particlePositions, const hkVector4f& position, hkVector4f& velocity)
{
    velocity.setSub(position, particlePrevPositions[particleIndex]);
}

template <typename taBufferAccessor, typename taOffsetCalc, typename taApplyFunc>
void _executeLocalRangeP(hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
                         const hclBuffer& referenceBuffer, const taOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness);

// src: PC_PDB_2019 0x141f87730
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::PreserveVelocityFunctor>(
    hkVector4f* particlePositions, hkVector4f* particlePrevPositions, const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& indexOffset, const hkSimdFloat32& constraintStiffness)
{
    hkSimdFloat32 maxDistance; maxDistance.setFromFloat(localConstraint.m_maximumDistance);
    hkUint16 referenceIndex = localConstraint.m_referenceVertex;
    const hkFloat32* referenceVertex = reinterpret_cast<const hkFloat32*>(referenceBuffer.m_data + referenceIndex * referenceBuffer.m_stride);
    const hkUlong particleIndex = localConstraint.m_particleIndex;
    hkVector4f position; hkVector4f velocity;
    fetchLocalRange(localConstraint.m_particleIndex, particlePositions, localConstraint, referenceBuffer, particlePrevPositions, position);
    fetchVelocity(localConstraint.m_particleIndex, particlePrevPositions, localConstraint, referenceBuffer, particlePositions, position, velocity);
    hkVector4f referencePosition; referenceBuffer.getPosition(referenceVertex, referencePosition);
    hkVector4f direction; direction.setSub(position, referencePosition);
    direction.add(hkVector4f::getConstant(HK_QUADREAL_EPS));
    const hkSimdFloat32 lengthSquared = direction.lengthSquared<3>();
    const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
    direction.mul(invLength);
    const hkSimdFloat32 length = invLength * lengthSquared;
    hkSimdFloat32 correction = maxDistance - length;
    correction = correction * constraintStiffness;
    correction.m_real = _mm_min_ps(correction.m_real, g_vectorfConstants_2_m128_f32_0);
    position.addMul(correction, direction);
    particlePositions[particleIndex] = position;
    particlePrevPositions[particleIndex].setSub(position, velocity);
}
}   // namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_3

// @f4 0x141f87820
namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_4 {
// src: PC_PDB_2019
struct hclFloatVectorAccessor;
struct NoOffsetCalc;

class hclConstraintSet
{
public:
    class EmptyFunctor;
};

// src: PC_PDB_2019 for the type, reasoned names for its members.
class hclLocalRangeConstraintSet
{
public:
    struct LocalConstraint
    {
        uint16_t m_particleIndex;
        uint16_t m_referenceVertexIndex;
        float m_maxDistance;
    };
};

// src: RTTI for the type, inferred layout and reasoned names for accessed members.
class hclBuffer : public hkReferencedObject
{
public:
    const char* m_positionData;
    uint32_t m_unknown18;
    uint8_t m_positionStride;
    uint64_t m_unknown20;
    uint64_t m_unknown28;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    hkMatrix4f m_transform;
};

template <class VectorAccessor, class IndexOffset, class VelocityFunctor>
void _executeLocalRangeP(hkVector4f*, hkVector4f*,
                         const hclLocalRangeConstraintSet::LocalConstraint&,
                         const hclBuffer&, const IndexOffset&, const hkSimdFloat32&);

// src: PC_PDB_2019 0x141f87820
template <>
void _executeLocalRangeP<hclFloatVectorAccessor, NoOffsetCalc, hclConstraintSet::EmptyFunctor>(
    hkVector4f* particlePositions, hkVector4f* /*particlePrevPositions*/,
    const hclLocalRangeConstraintSet::LocalConstraint& localConstraint,
    const hclBuffer& referenceBuffer, const NoOffsetCalc& /*indexOffset*/,
    const hkSimdFloat32& constraintStiffness)
{
    const int referenceByteOffset = localConstraint.m_referenceVertexIndex * referenceBuffer.m_positionStride;
    const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(localConstraint.m_maxDistance);
    hkVector4f referencePosition;
    referencePosition.load<4, HK_IO_NATIVE_ALIGNED>(
        reinterpret_cast<const float*>(referenceBuffer.m_positionData + referenceByteOffset));
    referenceBuffer.m_transform.transformPosition(referencePosition, referencePosition);

    const int particleIndex = localConstraint.m_particleIndex;
    hkVector4f separation;
    separation.setSub(particlePositions[particleIndex], referencePosition);
    separation.add(hkVector4f::getConstant<HK_QUADREAL_EPS>());
    const hkSimdFloat32 distance = separation.normalizeWithLength<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

    hkSimdFloat32 correction = (maxDistance - distance) * constraintStiffness;
    correction.setMin(correction, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    particlePositions[particleIndex].addMul(separation, correction);
}
}   // namespace ns_executeLocalRangeP_hclLocalRangeConstraintSetCpu_4
