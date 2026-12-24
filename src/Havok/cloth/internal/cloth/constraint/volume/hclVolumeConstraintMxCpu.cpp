// Functions of Havok/cloth/internal/cloth/constraint/volume/hclVolumeConstraintMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f91200
namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_transformPositionH {
struct Mat4 {
    __m128 rows[4];
};

// Multiplies four 3D row vectors by an affine 3x4 transform matrix.
// src: reasoned name
void MulTransform(const Mat4* lhs, const Mat4* rhs, Mat4* out) {
    __m128 c0 = lhs->rows[0];
    __m128 c1 = lhs->rows[1];
    __m128 c2 = lhs->rows[2];
    __m128 c3 = lhs->rows[3];
    __m128 r0 = rhs->rows[0];
    __m128 r1 = rhs->rows[1];
    __m128 r2 = rhs->rows[2];
    __m128 r3 = rhs->rows[3];

    out->rows[0] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r0, r0, 0xaa), c2));
    out->rows[1] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r1, r1, 0xaa), c2));
    out->rows[2] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r2, r2, 0xaa), c2));
    out->rows[3] = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x00), c0), c3), _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0x55), c1)), _mm_mul_ps(_mm_shuffle_ps(r3, r3, 0xaa), c2));
}
}   // namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_transformPositionH

// @f4 0x141f91310
namespace ns_hclVolumeConstraintMx_ctor_void {
extern void hclConstraintSet_ctor_hclConstraintSetType(void*, int);

struct hkArrayBase {
    void* data;
    int size;
    unsigned int cap;
    hkArrayBase() : data(0), size(0), cap(0x80000000u) {}
};

class __declspec(novtable) hclVolumeConstraint {
public:
    hclVolumeConstraint() { hclConstraintSet_ctor_hclConstraintSetType(this, 0x11); }
    virtual void vfn0() {}
    char unk8[0x18];
};

class hclVolumeConstraintMx : public hclVolumeConstraint {
public:
    hclVolumeConstraintMx(int);
    virtual void vfn0();
    hkArrayBase a20;
    hkArrayBase a30;
    hkArrayBase a40;
    hkArrayBase a50;
};

hclVolumeConstraintMx::hclVolumeConstraintMx(int) {}
}   // namespace ns_hclVolumeConstraintMx_ctor_void

// @f4 0x141f91380
namespace ns_hclVolumeConstraintMx_createInstanceData {
extern "C" void* imp_TlsGetValue;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" uint8_t hclVolumeConstraintMxInstanceData_vftable;
extern "C" __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" __m128 g_vectorfConstants_31_m128_f32_0;

extern "C" void* hclVolumeConstraintMx_createInstanceData()
{
    void* tls = reinterpret_cast<void*(*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    void* mgr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    void** vtbl = *reinterpret_cast<void***>(mgr);
    void* rax = reinterpret_cast<void*(*)(void*, uint32_t)>(vtbl[1])(mgr, 0x80);
    if (rax != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax) + 8) = 0xffff0001U;
        *reinterpret_cast<void**>(rax) = &hclVolumeConstraintMxInstanceData_vftable;
    }
    __m128 x0 = g_vectorfConstants_29_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x10) = x0;
    __m128 x1 = g_vectorfConstants_30_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x20) = x1;
    __m128 x2 = g_vectorfConstants_31_m128_f32_0;
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x30) = x2;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x40) = zero;
    __m128 x3 = g_vectorfConstants_29_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x50) = x3;
    __m128 x4 = g_vectorfConstants_30_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x60) = x4;
    __m128 x5 = g_vectorfConstants_31_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(rax) + 0x70) = x5;
    return rax;
}
}   // namespace ns_hclVolumeConstraintMx_createInstanceData

// @f4 0x141f91410
namespace ns_hclVolumeConstraintMx_spuSupported {
// A one-byte result returned through memory.
struct Result
{
    Result(uint8_t value) : value(value) {}

    uint8_t value;
};

struct Object
{
    Result hclVolumeConstraintMx_spuSupported();
};

// Always returns 1.
Result Object::hclVolumeConstraintMx_spuSupported()
{
    return Result(1);
}
}   // namespace ns_hclVolumeConstraintMx_spuSupported

// @f4 0x141f91420
namespace ns_hclVolumeConstraintMx_spuElfsSupported {
class hclVolumeConstraintMx;

unsigned int hclVolumeConstraintMx_spuElfsSupported(const hclVolumeConstraintMx*)
{
    return 0x1u;
}
}   // namespace ns_hclVolumeConstraintMx_spuElfsSupported

// @f4 0x141f91430
namespace ns_hclVolumeConstraintMx_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    operator bool() const { return m_bool != 0; }

    char m_bool;
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    void timerBegin(const char* name)
    {
        TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        m_end = reinterpret_cast<char*>(h + 1);
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkVector4f
{
public:
    void setZero() { m_quad = _mm_setzero_ps(); }

    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    static hkSimdFloat32 fromFloat(float f)
    {
        hkSimdFloat32 s;
        s.m_real = _mm_set1_ps(f);
        return s;
    }

    __m128 m_real;
};

class hkMatrix3f
{
public:
    void setZero()
    {
        m_col0.setZero();
        m_col1.setZero();
        m_col2.setZero();
    }

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;
};

template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hclConstraintInstanceData
{
public:
    char pad00[0x10];
    hkTransformf m_frame;      // 10
    hkMatrix3f m_rotation;     // 50
};

struct hclConstraintInstanceEntry
{
    int m_index;
    hclConstraintInstanceData* m_data;
};

class hclSimClothInstance
{
public:
    char pad00[0x18];
    hkVector4f* m_particlePositions;  // 18
    char pad20[0xB0 - 0x20];
    hkArray<hclConstraintInstanceEntry> m_constraintData;  // B0
};

class hclClothInstance;

template <class T>
struct hclMxBatchReaderCpu
{
};

class hclVolumeConstraintMx
{
public:
    struct FrameBatchData;
    struct ApplyBatchData;
    struct FrameSingleData;
    struct ApplySingleData;

    virtual void apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int constraintIndex, float strength,
                       bool forceAll) const;

protected:
    template <class READER>
    void _calculateBatchesFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    void _calculateSinglesFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    template <class READER>
    void _calculateBatchesOptimalRigidTransform(const hkTransformf& frame, hkMatrix3f& optimal, const hkVector4f* positions) const;
    void _calculateSinglesOptimalRigidTransform(const hkTransformf& frame, hkMatrix3f& optimal, const hkVector4f* positions) const;
    void _extractFrameRotation(hkTransformf& frame, hkMatrix3f& optimal, hkMatrix3f& rotation) const;
    template <class READER>
    void _applyBatchesForces(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& strength) const;
    void _applySinglesForces(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& strength) const;

public:
    char pad08[0x20 - 0x08];
    hkArray<FrameBatchData> m_frameBatchDatas;    // 20
    hkArray<FrameSingleData> m_frameSingleDatas;  // 30
    hkArray<ApplyBatchData> m_applyBatchDatas;    // 40
    hkArray<ApplySingleData> m_applySingleDatas;  // 50
};

// src: PC_PDB_2019 0x141f91430
void hclVolumeConstraintMx::apply(hclSimClothInstance* simClothInstance, const hclClothInstance* clothInstance, int constraintIndex,
                                  float strength, bool forceAll) const
{
    if (strength > 0.0f) {
        hclConstraintInstanceData* instanceData = 0;
        for (int i = 0; i < simClothInstance->m_constraintData.getSize(); i++) {
            if (simClothInstance->m_constraintData.m_data[i].m_index == constraintIndex) {
                instanceData = simClothInstance->m_constraintData.m_data[i].m_data;
                break;
            }
        }
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& mStream = hkMonitorStream::getInstance();
        if (mStream.memoryAvailable()) {
            mStream.timerBegin("TtVolume Constraints MX");
        }

        const hkBool doFrameSingles = m_frameSingleDatas.getSize() > 0;
        const hkBool doFrameBatches = m_frameBatchDatas.getSize() > 0;
        const hkBool doApplySingles = m_applySingleDatas.getSize() > 0;
        const hkBool doApplyBatches = m_applyBatchDatas.getSize() > 0;

        instanceData->m_frame.m_translation.setZero();
        if (doFrameBatches) {
            _calculateBatchesFramePosition<hclMxBatchReaderCpu<FrameBatchData> >(instanceData->m_frame, positions);
        }
        if (doFrameSingles) {
            _calculateSinglesFramePosition(instanceData->m_frame, positions);
        }
        hkMatrix3f optimal;
        optimal.setZero();
        if (doFrameBatches) {
            _calculateBatchesOptimalRigidTransform<hclMxBatchReaderCpu<FrameBatchData> >(instanceData->m_frame, optimal, positions);
        }
        if (doFrameSingles) {
            _calculateSinglesOptimalRigidTransform(instanceData->m_frame, optimal, positions);
        }
        _extractFrameRotation(instanceData->m_frame, optimal, instanceData->m_rotation);
        if (doApplyBatches) {
            _applyBatchesForces<hclMxBatchReaderCpu<ApplyBatchData> >(instanceData->m_frame, positions, hkSimdFloat32::fromFloat(strength));
        }
        if (doApplySingles) {
            _applySinglesForces(instanceData->m_frame, positions, hkSimdFloat32::fromFloat(strength));
        }
        if (mStream.memoryAvailable()) {
            mStream.timerBegin("Et");
        }
    }
}
}   // namespace ns_hclVolumeConstraintMx_apply

// @f4 0x141f91670
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hclVolumeConstraintMx_extractFrameRotation {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#undef g_vectorfConstants
#undef hkSse_floatThree
#undef hkSse_floatHalf

extern const hkFloat32 real_34000000;

class hclVolumeConstraintMx
{
protected:
    void _extractFrameRotation(hkTransformf& frame, hkMatrix3f& deformation, hkMatrix3f& eigenvectors) const;
};

// src: PC_PDB_2019 0x141f91670
void hclVolumeConstraintMx::_extractFrameRotation(hkTransformf& frame, hkMatrix3f& deformation,
                                                 hkMatrix3f& eigenvectors) const
{
    const hkVector4f regularization = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    hkMatrix3f deformationTranspose = deformation;
    deformationTranspose.transpose();

    hkMatrix3f gram;
    gram.setMul(deformationTranspose, deformation);

    hkVector4f eigenvalues;
    gram.diagonalizeSymmetricWarmStart(eigenvectors, eigenvalues, 20, real_34000000);
    eigenvalues.setAbs(eigenvalues);

    hkVector4f singularValues;
    singularValues.setSqrt(eigenvalues);
    singularValues.add(regularization);

    hkVector4f diagonalX = singularValues;
    hkVector4f diagonalY = singularValues;
    hkVector4f diagonalZ = singularValues;
    diagonalX.mul(hkVector4f::getConstant<HK_QUADREAL_1000>());
    diagonalY.mul(hkVector4f::getConstant<HK_QUADREAL_0100>());
    diagonalZ.mul(hkVector4f::getConstant<HK_QUADREAL_0010>());

    hkMatrix3f diagonal;
    diagonal.setCols(diagonalX, diagonalY, diagonalZ);

    hkMatrix3f eigenvectorsTranspose = eigenvectors;
    eigenvectorsTranspose.transpose();

    hkMatrix3f stretch;
    stretch.setMul(diagonal, eigenvectorsTranspose);
    stretch.setMul(eigenvectors, stretch);
    stretch.invertSymmetric();

    hkRotationf rotation;
    rotation.setMul(deformation, stretch);
    frame.setRotation(rotation);
}
}   // namespace ns_hclVolumeConstraintMx_extractFrameRotation
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141f91830
namespace ns_hclVolumeConstraintMx_applyBatchesForces {
class hclConstraintSet : public hkReferencedObject {
public:
  hkStringPtr m_name;
  unsigned m_type;
};
template <typename T> struct hclMxBatchReaderCpu {
  const T *m_currentBatch;
  explicit hclMxBatchReaderCpu(const T *data) : m_currentBatch(data) {}
  const T &next() {
    hkMath::forcePrefetch<sizeof(T)>(m_currentBatch + 1);
    return *m_currentBatch++;
  }
};
class hclVolumeConstraintMx : public hclConstraintSet {
public:
  struct FrameBatchData;
  struct FrameSingleData;
  struct ApplyBatchData {
    hkVector4f m_frameVector[16];
    hkUint16 m_particleIndex[16];
    float m_stiffness[16];
  };
  hkArray<FrameBatchData> m_frameBatchDatas;
  hkArray<FrameSingleData> m_frameSingleDatas;
  hkArray<ApplyBatchData> m_applyBatchDatas;

protected:
  template <class Reader>
  void _applyBatchesForces(const hkTransformf &, hkVector4f *, const hkSimdFloat32 &) const;
};

// src: PC_PDB_2019 0x141f91830
template <>
void hclVolumeConstraintMx::_applyBatchesForces<
    hclMxBatchReaderCpu<hclVolumeConstraintMx::ApplyBatchData>>(
    const hkTransformf &instanceTransform, hkVector4f *positionsInOut,
    const hkSimdFloat32 &constraintStiffness) const {
  hclMxBatchReaderCpu<ApplyBatchData> reader(m_applyBatchDatas.begin());
  int count = m_applyBatchDatas.getSize();
  for (int block = 0; block != count; ++block) {
    const ApplyBatchData &batch = reader.next();
    const float *stiffness = batch.m_stiffness;
    const hkVector4f *frames = batch.m_frameVector;
    for (unsigned group = 0; group < 4; ++group, stiffness += 4, frames += 4) {
      hkMxVectorf<4> positions, frame, target, result;
      positions.gather<16>(positionsInOut, &batch.m_particleIndex[group * 4]);
      frame.load<4>(reinterpret_cast<const float *>(frames));
      hkVector4f strength;
      strength.load<4>(stiffness);
      strength.mul(constraintStiffness);
      hkMxVectorUtil::transformPosition(reinterpret_cast<const hkMxTransformf &>(instanceTransform),
                                        frame, target);
      hkMxRealf<4> weights;
      weights.setBroadcast(strength);
      target.sub(positions);
      target.mul(weights);
      result.setAdd(positions, target);
      result.scatter<sizeof(hkVector4f)>(positionsInOut, &batch.m_particleIndex[group * 4]);
    }
  }
}
}   // namespace ns_hclVolumeConstraintMx_applyBatchesForces
