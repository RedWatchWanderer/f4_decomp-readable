// Functions of Havok/cloth/cloth/constraint/bendlink/hclBendLinkConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f79c30
namespace ns_hclBendLinkConstraintSetMx_ctor_void {
template <class T>
struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

class __declspec(novtable) hclConstraintSet {
public:
    __forceinline explicit hclConstraintSet(uint32_t type) {
        hclConstraintSet_ctor_hclConstraintSetType(type);
    }
    virtual ~hclConstraintSet();

    void hclConstraintSet_ctor_hclConstraintSetType(uint32_t type);

    uint8_t unk08[0x18];
};

class hclBendLinkConstraintSetMx : public hclConstraintSet {
public:
    __forceinline hclBendLinkConstraintSetMx() : hclConstraintSet(0xe) {}
    virtual ~hclBendLinkConstraintSetMx();

    hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx_ctor();

    hkArray<void*> batches;
    hkArray<void*> singles;
};

// Constructs the constraint set in place.
hclBendLinkConstraintSetMx* hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx_ctor() {
    this->hclBendLinkConstraintSetMx::hclBendLinkConstraintSetMx();
    return this;
}
}   // namespace ns_hclBendLinkConstraintSetMx_ctor_void

// @f4 0x141f79c80
namespace ns_hclBendLinkConstraintSetMx_spuSupported {
unsigned char* hclBendLinkConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBendLinkConstraintSetMx_spuSupported

// @f4 0x141f79c90
namespace ns_hclBendLinkConstraintSetMx_spuElfsSupported {
class hclBendLinkConstraintSetMx;

unsigned int hclBendLinkConstraintSetMx_spuElfsSupported(const hclBendLinkConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace ns_hclBendLinkConstraintSetMx_spuElfsSupported

// @f4 0x141f79ca0
namespace ns_hclBendLinkConstraintSetMx_apply {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
    extern unsigned long hkMonitorStream_m_instance;
    extern const char string_92[];
}

struct hkMonitorStream {
    struct Command {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;

    static hkMonitorStream& getInstance() {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    bool memoryAvailable() const {
        return m_end < m_capacityMinus16;
    }

    void timerBegin(const char* name) {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    void timerEnd() {
        if (memoryAvailable()) {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = string_92;
            h->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }
};

template <class T>
struct hclMxBatchReaderCpu {};

class hclClothInstance;

class hclSimClothInstance {
public:
    uint8_t pad00[0x18];
    hkVector4f* m_particlePositions;
};

class hclBendLinkConstraintSetMx {
public:
    struct Batch {};
    struct Single {};

    virtual void apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const;

private:
    template <class T>
    void _solveBatches(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
    void _solveSingles(hkVector4f* positions, hkSimdFloat32 const& stiffness) const;
};

// src: PC_PDB_2019 0x141f79ca0
void hclBendLinkConstraintSetMx::apply(hclSimClothInstance* simClothInstance, hclClothInstance const* clothInstance, int index, float constraintStiffness, bool preserveVelocity) const {
    (void)clothInstance;
    (void)index;
    (void)preserveVelocity;

    if (constraintStiffness > 0.0f) {
        hkVector4f* positions = simClothInstance->m_particlePositions;
        hkMonitorStream& stream = hkMonitorStream::getInstance();
        stream.timerBegin("TtBend Links MX");

        __m128 s = _mm_set1_ps(constraintStiffness);
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveBatches<hclMxBatchReaderCpu<Batch> >(positions, stiffness);
        }
        {
            hkSimdFloat32 stiffness;
            stiffness.m_real = s;
            _solveSingles(positions, stiffness);
        }

        stream.timerEnd();
    }
}
}   // namespace ns_hclBendLinkConstraintSetMx_apply
