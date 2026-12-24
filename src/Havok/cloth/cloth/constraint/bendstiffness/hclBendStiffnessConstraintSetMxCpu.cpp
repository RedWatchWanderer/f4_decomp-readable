// Functions of Havok/cloth/cloth/constraint/bendstiffness/hclBendStiffnessConstraintSetMxCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141f7b890
namespace ns_hclBendStiffnessConstraintSetMx_ctor_void {
// hclBendStiffnessConstraintSetMx::`vftable'  // src: PDB 1.10.155
extern const unsigned char hclBendStiffnessConstraintSetMx_vftable[];

// hclConstraintSet::hclConstraintSet  // src: PDB 1.10.155
void hclConstraintSet_ctor_hclConstraintSetType(void* apThis, unsigned int auiType);

struct Batch;
struct Single;

// src: PDB 1.10.155
template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void Init()
    {
        m_capacityAndFlags = (int)0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

// src: PDB 1.10.155
struct hkBool
{
    char m_bool;
};

// src: PDB 1.10.155
struct hclBendStiffnessConstraintSetMx
{
    const void* __vftable;                        // 0x00
    unsigned char _pad0[0x20 - 0x08];             // 0x08
    hkArray<Batch> m_batches;                     // 0x20
    hkArray<Single> m_singles;                    // 0x30
    hkBool m_useRestPoseConfig;                   // 0x40
};

// hclBendStiffnessConstraintSetMx::hclBendStiffnessConstraintSetMx  // src: PDB 1.10.155
hclBendStiffnessConstraintSetMx* hclBendStiffnessConstraintSetMx_ctor(hclBendStiffnessConstraintSetMx* apThis)
{
    hclConstraintSet_ctor_hclConstraintSetType(apThis, 0x10);
    apThis->__vftable = hclBendStiffnessConstraintSetMx_vftable;
    apThis->m_batches.Init();
    apThis->m_singles.Init();
    return apThis;
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_ctor_void

// @f4 0x141f7b8e0
namespace ns_hclBendStiffnessConstraintSetMx_spuSupported {
unsigned char* hclBendStiffnessConstraintSetMx_spuSupported(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_spuSupported

// @f4 0x141f7b8f0
namespace ns_hclBendStiffnessConstraintSetMx_spuElfsSupported {
class hclBendStiffnessConstraintSetMx;

unsigned int hclBendStiffnessConstraintSetMx_spuElfsSupported(const hclBendStiffnessConstraintSetMx*)
{
    return 0x1u;
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_spuElfsSupported

// @f4 0x141f7b900
namespace ns_hclBendStiffnessConstraintSetMx_apply {
extern unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hclClothInstance;
class hclSimClothInstance {
public:
    hkVector4f* getPositions() { return m_positions; }

private:
    unsigned char m_instanceState[0x18];
    hkVector4f* m_positions;
};

template <class Batch> struct hclMxBatchReaderCpu;

class hclBendStiffnessConstraintSetMx {
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int step,
                       float stiffness, bool finalStep) const;

private:
    struct Batch;
    template <class Reader> void _solveBatches(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    template <class Reader> void _solveBatchesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& stiffness) const;
    void _solveSinglesRestPoseConfig(hkVector4f* positions, const hkSimdFloat32& stiffness) const;

    unsigned char m_batchState[0x38];
    bool m_useRestPoseConfig;
};

// src: PC_PDB_2019 0x141f7b900
void hclBendStiffnessConstraintSetMx::apply(hclSimClothInstance* simCloth, const hclClothInstance*, int,
                                           float stiffness, bool) const
{
    if (!(stiffness > 0.0f)) {
        return;
    }

    hkVector4f* positions = simCloth->getPositions();
    hkMonitorStream& monitor = hkMonitorStream::getInstance();
    monitor.addTimerCommand("TtBend Stiffness MX");

    typedef hclMxBatchReaderCpu<Batch> BatchReader;
    if (!m_useRestPoseConfig) {
        _solveBatches<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSingles(positions, hkSimdFloat32(stiffness));
    } else {
        _solveBatchesRestPoseConfig<BatchReader>(positions, hkSimdFloat32(stiffness));
        _solveSinglesRestPoseConfig(positions, hkSimdFloat32(stiffness));
    }

    monitor.addTimerCommand("Et");
}
}   // namespace ns_hclBendStiffnessConstraintSetMx_apply
