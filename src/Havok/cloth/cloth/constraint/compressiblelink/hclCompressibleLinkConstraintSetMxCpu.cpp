// Functions of Havok/cloth/cloth/constraint/compressiblelink/hclCompressibleLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f81780
namespace ns_hclCompressibleLinkConstraintSetMx_ctor_void {
extern void* hclCompressibleLinkConstraintSetMx_vftable[]; // the class vtable (hcl link constraint set)

void hclConstraintSet_ctor_hclConstraintSetType(void* object, int type); // base constructor

// A Havok hkArray header: data, size, capacity with the 'not owned' bit.
struct hkArray_141f81780
{
    void*    data;     // 0x00
    int32_t  size;     // 0x08
    uint32_t capacity; // 0x0c

    void InitCapacityFirst()
    {
        capacity = 0x80000000;
        data = NULL;
        size = 0;
    }

    void Init()
    {
        data = NULL;
        size = 0;
        capacity = 0x80000000;
    }
};

// src: RTTI (Havok cloth link constraint set)
struct ConstraintSet
{
    ConstraintSet* hclCompressibleLinkConstraintSetMx_ctor(); // constructor

    void**       vtable; // 0x00
    uint8_t      unk08[0x18];
    hkArray_141f81780   links;  // 0x20
    hkArray_141f81780   extra;  // 0x30
};

ConstraintSet* ConstraintSet::hclCompressibleLinkConstraintSetMx_ctor()
{
    hclConstraintSet_ctor_hclConstraintSetType(this, 0x15);
    vtable = hclCompressibleLinkConstraintSetMx_vftable;
    links.InitCapacityFirst();
    extra.Init();
    return this;
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_ctor_void

// @f4 0x141f817d0
namespace ns_hclCompressibleLinkConstraintSetMx_spuSupported {
unsigned char* hclCompressibleLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_spuSupported

// @f4 0x141f817e0
namespace ns_hclCompressibleLinkConstraintSetMx_spuElfsSupported {
class hclCompressibleLinkConstraintSetMx;

unsigned int hclCompressibleLinkConstraintSetMx_spuElfsSupported(const hclCompressibleLinkConstraintSetMx*)
{
    return 1u;
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_spuElfsSupported

// @f4 0x141f817f0
namespace ns_hclCompressibleLinkConstraintSetMx_apply {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    static hkSimdFloat32 fromFloat(float x) {
        hkSimdFloat32 r;
        r.m_real = _mm_set1_ps(x);
        return r;
    }
};

struct hkMonitorStream {
    struct TimerCommand {
        const char* m_commandAndMonitor;
        uint32_t m_time0;
        uint32_t m_pad;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositionsData;
};

class hclCompressibleLinkConstraintSetMx {
public:
    struct Batch {};

    virtual ~hclCompressibleLinkConstraintSetMx();
    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class BatchReader>
    void _solveBatches(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* particlePositions, const hkSimdFloat32& stiffness) const;
};

// src: PC_PDB_2019 0x141f817f0
void hclCompressibleLinkConstraintSetMx::apply(
    hclSimClothInstance* simClothInstance,
    hclClothInstance const* clothInstance,
    int index,
    float constraintStiffness,
    bool preserveVelocity) const
{
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositionsData;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = "TtCompressible Links MX";
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }

        _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, hkSimdFloat32::fromFloat(constraintStiffness));
        _solveSingles(positions, hkSimdFloat32::fromFloat(constraintStiffness));

        if (stream.m_end < stream.m_capacityMinus16) {
            hkMonitorStream::TimerCommand* cmd = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
            cmd->m_commandAndMonitor = string_92;
            cmd->m_time0 = static_cast<uint32_t>(__rdtsc());
            stream.m_end = reinterpret_cast<char*>(cmd + 1);
        }
    }
}
}   // namespace ns_hclCompressibleLinkConstraintSetMx_apply
