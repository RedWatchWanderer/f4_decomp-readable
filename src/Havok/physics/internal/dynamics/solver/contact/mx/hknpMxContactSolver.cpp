// Functions of Havok/physics/internal/dynamics/solver/contact/mx/hknpMxContactSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417aad20
namespace ns_hknpMxContactSolver_createInjectors {
struct AllocatorVtable {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1417aad20 {
    AllocatorVtable* vtable;
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

void hknpMxContactSolver_createInjectors(void* unused, int count, void** out)
{
    uint32_t size = (uint32_t)count * 0x8e0;
    void* block = hkContainerHeapAllocator_s_alloc.vtable->unk18(&hkContainerHeapAllocator_s_alloc, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block = (uint8_t*)block + 0x8e0;
    }
}
}   // namespace ns_hknpMxContactSolver_createInjectors

// @f4 0x1417aad90
namespace ns_hknpMxContactSolver_destroyInjectors {
struct Object_1417aad20;

struct AllocatorVtable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* context, uint32_t size);
};

struct Allocator {
    AllocatorVtable* vtable;
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

struct Object_1417aad90 {
    void* data;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

void hknpMxContactSolver_destroyInjectors(void* context, Object_1417aad90* buffer, int count)
{
    (*reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc), buffer->data, (uint32_t)(count * 0x8e0));

    uint64_t* words = (uint64_t*)buffer;
    for (int i = 0; i < count; ++i)
        words[i] = 0;
}
}   // namespace ns_hknpMxContactSolver_destroyInjectors

// @f4 0x1417aade0
namespace ns_hknpMxContactSolver_bindInjectors {
void hknpMxContactSolver_bindInjectors(uint64_t argument1,int64_t argument2,uint64_t *argument3,int argument4)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = (int64_t)argument4;
  if (0 < argument4) {
    argument2 = argument2 - (int64_t)argument3;
    do {
      value1 = *(int64_t *)(argument2 + (int64_t)argument3);
      value2 = *argument3;
      argument3 = argument3 + 1;
      *(uint64_t *)(value1 + 0x810) = value2;
      *(uint64_t *)(value1 + 0x800) = 0;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace ns_hknpMxContactSolver_bindInjectors

// @f4 0x1417aae20
namespace ns_hknpMxContactSolver_flushInjectors {
struct hknpCsContactJacInjector
{
    struct __declspec(align(16)) Entry
    {
        hkUint32 m_key;
        hkUint32 m_jacobianState[3];
    };

    void removeFrontEntries(int count)
    {
        const int size = m_numEntries;
        Entry* source = m_entries;
        int i = 0;
        for (; i < count; ++i, ++source)
            source->m_key = 0;

        Entry* destination = m_entries;
        for (; i < size; ++i, ++destination, ++source)
            *destination = *source;
        m_numEntries = size - count;
    }

    Entry m_entries[128];
    int m_jacobianWriteIndex;
    int m_numEntries;
};

class hknpMxContactSolver
{
public:
    virtual void flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1417aae20
void hknpMxContactSolver::flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors)
{
    for (hkLong i = 0; i < numInjectors; ++i) {
        hknpCsContactJacInjector& injector = *injectors[i];
        if (injector.m_numEntries != 0)
            injector.removeFrontEntries(injector.m_numEntries);
    }
}
}   // namespace ns_hknpMxContactSolver_flushInjectors

// @f4 0x1417aaed0
namespace ns_hknpMxContactSolver_initInjector {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpMxContactSolverSetup
{
    // Field names below are guesses; offsets come from the out-of-line copy of _init.
    struct BuildConfig
    {
        hkRotationf rotationA;
        hkRotationf rotationB;
        hkUint32 uiUnknown60;   // meaning unknown
        hkUint32 uiUnknown64;   // meaning unknown
        hkUint32 uiUnknown68;   // meaning unknown
        hkVector4f vectorUnknown70;   // meaning unknown
        hkVector4f vectorUnknown80;   // meaning unknown
        hkVector4f vectorUnknown90;   // meaning unknown

        __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            uiUnknown60 = 0;
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
            uiUnknown64 = 1;
            uiUnknown68 = 0;
            vectorUnknown70.setZero();
            vectorUnknown90.setZero();
            vectorUnknown80.setZero();
        }
    };
};

struct hknpCsContactJacInjector
{
};

// Injector used by the Mx solver (name guessed; 0x8e0 bytes per createInjectors).
struct hknpMxContactJacInjector : public hknpCsContactJacInjector
{
    // A real buffer: flushInjectors walks these 16-byte entries up to the count at 0x804.
    hkVector4f entries[128];
    hkUint32 uiUnknown800;   // meaning unknown
    hkInt32 iEntryCount;     // name guessed
    hkUint64 uiUnknown808;   // meaning unknown
    hkUint64 uiUnknown810;   // meaning unknown
    hkUint64 uiUnknown818;   // meaning unknown
    hkUint32 uiUnknown820;   // meaning unknown
    hkUint32 uiUnknown824;   // meaning unknown
    hkUint32 uiUnknown828;   // meaning unknown
    hkUint32 uiUnknown82C;   // meaning unknown
    hkUint64 uiUnknown830;   // meaning unknown
    hkUint64 uiUnknown838;   // meaning unknown
    hknpMxContactSolverSetup::BuildConfig config;
};

class hknpContactConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1417aaed0
void hknpMxContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                       const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    hknpMxContactJacInjector* mxInjector = static_cast<hknpMxContactJacInjector*>(injector);
    mxInjector->config._init(motionA, motionB);
    mxInjector->uiUnknown820 = 0;
}
}   // namespace ns_hknpMxContactSolver_initInjector

// @f4 0x1417ac6d0
namespace ns_hknpMxContactSolver_initConstants {
// src: PC_PDB_2019 0x1417ac6d0
// hknpMxContactSolver, virtual function slot 14 (RTTI): forwards the two
// solver constants to the shared setup helper.

class hknpMxContactSolverSetup
{
public:
    static void initConstants(float a, float b);
};

extern "C" void hknpMxContactSolver_initConstants(void* self, float a, float b)
{
    hknpMxContactSolverSetup::initConstants(a, b);
}
}   // namespace ns_hknpMxContactSolver_initConstants

// @f4 0x1417ac6f0
namespace ns_hknpMxContactSolver_hintUsingSameBodies {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacInjector
{
    uint8_t unknown000[0x800];
    uint32_t unknown800;
    uint8_t unknown804[0x4];
    uint32_t unknown808;
};

struct hknpMxContactSolver;

void hknpMxContactSolver_hintUsingSameBodies(hknpMxContactSolver* object, hknpCsContactJacInjector* injector)
{
    injector->unknown800 = injector->unknown808 + 1;
}
}   // namespace ns_hknpMxContactSolver_hintUsingSameBodies

// @f4 0x1417ac710
namespace ns_hknpMxContactSolver_resetHintUsingSameBodies {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    int m800; // +0x800
};


void hknpMxContactSolver_resetHintUsingSameBodies(void* apArg1, Object* apArg2)
{
    apArg2->m800 = 0;
}
}   // namespace ns_hknpMxContactSolver_resetHintUsingSameBodies

// @f4 0x1417ac730
namespace ns_hknpMxContactSolver_moveCrossGridRanges {
extern const uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup[];

class hknpSimulationThreadContext;

class hkBlockStreamBase {
public:
    class Range {
    public:
        __declspec(align(16)) uint8_t m_header[0x0c];
        int m_numElements;
        Range* m_next;
        uint8_t m_rest[0x38];

        bool isEmpty() const { return m_numElements == 0; }
    };

    class Reader {
    public:
        void setToRange(const Range* range);

        uint8_t m_state[0x08];
        const uint8_t* m_current;
        uint8_t m_rest[0x10];
    };

    class Writer {
    public:
        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0) {
                return m_currentBlock + 0x20 + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:

        uint8_t m_block[0x08];
        uint8_t* m_currentBlock;
        int m_currentByteLocation;
        int m_numElements;
    };
};

class hknpCsContactJacRange : public hkBlockStreamBase::Range {
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    uint8_t m_solveStateInfo[8];
};

class hknpCsContactJacGrid {
public:
    hknpCsContactJacRange* m_entries;
};

class hknpContactConstraintSolver {
public:
    virtual ~hknpContactConstraintSolver() {}
};

class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    virtual void moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                     const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                     hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                     hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid);
};

// src: PC_PDB_2019 0x1417ac730
void hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                              const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                              hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                              hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (int i = 0; i < crossGridJacobianRanges.getSize(); i++) {
        const hknpCsContactJacRange* range = crossGridJacobianRanges[i];
        if (range->isEmpty()) {
            continue;
        }

        hkBlockStreamBase::Reader jacReader;
        jacReader.setToRange(range);

        const uint8_t* jac = jacReader.m_current;
        int linkA = jac[0x18];
        int linkB = jac[0x19];

        hknpCsContactJacWriter* jacWriter = fixedWriter;
        hknpCsContactJacGrid* jacGrid = fixedGrid;
        int linkIdx;
        if (linkA == 0xff) {
            linkIdx = linkB;
        } else if (linkB == 0xff) {
            linkIdx = linkA;
        } else {
            jacWriter = movingWriter;
            jacGrid = movingGrid;
            linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[((linkB + 1) & 0xff) * 17 + ((linkA + 1) & 0xff)];
        }

        if (range->isEmpty()) {
            continue;
        }

        hknpCsContactJacRange& entry = jacGrid->m_entries[linkIdx];
        if (entry.isEmpty()) {
            entry = *range;
        } else {
            hknpCsContactJacRange* dst = static_cast<hknpCsContactJacRange*>(jacWriter->reserve(0x50));
            *dst = *range;
            if (entry.isEmpty()) {
                entry = *dst;
            } else {
                dst->m_next = entry.m_next;
                entry.m_next = dst;
            }
            jacWriter->m_currentByteLocation += 0x50;
            jacWriter->m_numElements++;
        }
    }
}
}   // namespace ns_hknpMxContactSolver_moveCrossGridRanges

// @f4 0x1417acc20
namespace ns_hknpMxContactSolver_allocateTemps {
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK
namespace hkBlockStreamBase
{
    class Block;
    struct Stream
    {
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

        void batchReserveAndAdvance(int numReservations, int numBytesPerReservation);
    };

    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
            unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };

    struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };
}

// src: PC_PDB_2019 0x1417acc20
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
};

class hknpCsContactJacRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempRange;
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};

class hknpMxContactSolver
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange,
                                          hknpCsUint8Writer** writers);
};

void hknpMxContactSolver_allocateTemps_Impl_allocateTemps(hknpCsContactJacRange*, hknpCsUint8Writer*);

// src: PC_PDB_2019 0x1417acc20
hknpCsJacRange* hknpMxContactSolver::allocateTemps(
    hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    hknpCsUint8Writer* writer = writers[0];
    const unsigned char solverId = jacRange->m_solverId;
    hknpCsContactJacRange* range = static_cast<hknpCsContactJacRange*>(jacRange);
    auto allocator = &hknpMxContactSolver_allocateTemps_Impl_allocateTemps;
    do
    {
        if (allocator)
        {
            range->m_tempRange.setStartPoint(writer);

            writer->batchReserveAndAdvance(range->m_numElements, 16);
            range->m_tempRange.setEndPoint(writer);
        }
        range = static_cast<hknpCsContactJacRange*>(range->m_next);
    } while (range && range->m_solverId == solverId);
    return range;
}

}   // namespace ns_hknpMxContactSolver_allocateTemps

// @f4 0x1417b0100
namespace ns_hknpMxContactSolver_allocateTemps_Impl_allocateTemps {
// src: PC_PDB_2019 0x1417b0100
// hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps(jacobianRange, writer)


struct Base
{
	unsigned char m_auPad00[0x08];
	int           m_i8;           // +0x08
};

struct Writer
{
	Base* m_pBase0;     // +0x00
	void*           m_pData8;     // +0x08
	int             m_i10;        // +0x10
	int             m_i14;        // +0x14
};

struct Range
{
	void*          m_pData0;      // +0x00
	unsigned short m_u8;          // +0x08
	unsigned short m_uA;          // +0x0a
	int            m_iC;          // +0x0c
};

struct C_1417b0100
{
	unsigned char   m_auPad000[0x0c];
	int             m_iC;         // +0x0c
	unsigned char   m_auPad010[0x20];
	Range m_range30;    // +0x30
};

extern "C" void hkBlockStreamBase_Writer_batchReserveAndAdvance(Writer* apWriter, int aiValue, int aiCount);
extern "C" void hkBlockStreamBase_Range_setEndPoint(Range* apRange, const Writer* apWriter);

// The range head keeps only the low words of the writer's two 32-bit counters.
void hknpMxContactSolver_allocateTemps_Impl_allocateTemps(C_1417b0100* apThis, Writer* apWriter)
{
	void* pData = apWriter->m_pData8;
	unsigned short uWord10 = (unsigned short)apWriter->m_i10;
	unsigned short uWord14 = (unsigned short)apWriter->m_i14;
	int iCount = -(apWriter->m_pBase0->m_i8 + apWriter->m_i14);

	Range& kRange = apThis->m_range30;
	kRange.m_pData0 = pData;
	kRange.m_u8 = uWord10;
	kRange.m_uA = uWord14;
	kRange.m_iC = iCount;

	hkBlockStreamBase_Writer_batchReserveAndAdvance(apWriter, apThis->m_iC, 16);

	hkBlockStreamBase_Range_setEndPoint(&apThis->m_range30, apWriter);
}
}   // namespace ns_hknpMxContactSolver_allocateTemps_Impl_allocateTemps

// @f4 0x1417b02f0
namespace ns_hknpContactSolverSetup_setRhsSubLastVelocity_4_1_hknpMxContactSolver {
// src: PC_PDB_2019 0x1417b02f0

// Q14: hknpContactSolverSetup_setRhsSubLastVelocity<4,1>; that name belongs to its twin 0x14191f8f0 (one name, one address).
void hknpContactSolverSetup_setRhsSubLastVelocity_4_1(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<4> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<4> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<4> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<4> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<4> v;
    v.setVector(vel);

    hkMxSinglef<4> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}
}   // namespace ns_hknpContactSolverSetup_setRhsSubLastVelocity_4_1_hknpMxContactSolver

// @f4 0x1417b0da0
namespace ns_hknpContactSolverFunctions_calcFrictionImpulse3_hknpMxContactSolver {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b0da0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 1>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f vel2v, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &vel2v, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        vel2v.setMul(vel2v, angularVelocityA);

        // Q14: unpack linear friction rows before body-B multiplies so MSVC keeps the 5-XMM frame and prologue schedule
        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        // Q14: explicit setMul + add temporaries prevent MSVC from hoisting lin0 ahead of body-B friction0 and swapping vel1v's final addps
        hkVector4f angularVelocityB = cp.m_angularVelocityB.getVector<0>();
        hkVector4f b0;
        b0.setMul(angularVelocityB, friction0Ang1);
        vel0v.add(b0);

        hkVector4f b1;
        b1.setMul(angularVelocityB, friction1Ang1);
        vel1v.add(b1);

        hkVector4f b2;
        b2.setMul(angularVelocityB, friction2Ang1);
        vel2v.add(b2);

        hkVector4f c;
        c.setSub(cp.m_linearVelocityA.getVector<0>(), cp.m_linearVelocityB.getVector<0>());

        hkVector4f l0;
        l0.setMul(friction0Lin, c);
        vel0v.add(l0);

        hkVector4f l1;
        l1.setMul(friction1Lin, c);
        vel1v.add(l1);

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace ns_hknpContactSolverFunctions_calcFrictionImpulse3_hknpMxContactSolver

// @f4 0x1417b0ed0
namespace ns_hknpContactSolverFunctions_applyFrictionImpulse3_hknpMxContactSolver {
// src: PDB 1.10.155 (member, the size, 0x10)
struct hknpContactSolverTemp
{
	float m_impulseApplied[4][1];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155 (members, the size, 0x70)
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	__declspec(align(16)) hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

template <int PointCount>
struct hknpMxContactJacobianBase;

// src: PDB 1.10.155 (members, the size of the 1, 1 instance, 0xb0)
template <int FirstPointCount, int SecondPointCount>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<1>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<1> m_linear0;
	hkMxVectorf<1> m_linearVelocityA;
	hkMxVectorf<1> m_angularVelocityA;
	hkMxVectorf<1> m_invInertiaA;
	hkMxVectorf<1> m_linearVelocityB;
	hkMxVectorf<1> m_angularVelocityB;
	hkMxVectorf<1> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;
};

// src: PDB 1.10.155 (the friction-impulse function template)
struct hknpContactSolverFunctions
{
	template <int FrictionIndex, class Velocities>
	static void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps);
};

// src: PDB 1.10.155 0x1417b0ed0
template <>
void hknpContactSolverFunctions::applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, VelocitiesForContactPoints<1, 1>& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps)
{
	hkVector4f lin0Lin0;
	hkVector4f lin1Lin0;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

	hkVector4f friction0Ang0;
	hkVector4f friction0Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

	hkVector4f invInertiaA;
	invInertiaA = cp.m_invInertiaA.getVector<0>();
	hkVector4f invInertiaB;
	invInertiaB = cp.m_invInertiaB.getVector<0>();
	hkVector4f linearVelocityB;
	linearVelocityB = cp.m_linearVelocityB.getVector<0>();
	hkVector4f angularVelocityA;
	angularVelocityA = cp.m_angularVelocityA.getVector<0>();
	hkVector4f linearVelocityA;
	linearVelocityA = cp.m_linearVelocityA.getVector<0>();
	hkVector4f angularVelocityB;
	angularVelocityB = cp.m_angularVelocityB.getVector<0>();

	hkSimdFloat32 imp0;
	imp0 = impulse.getComponent<0>();

	friction0Ang0.mul(invInertiaA);

	hkVector4f lin0;
	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin0Lin0);
	lin0.mul(imp0);
	linearVelocityA.add(lin0);

	friction0Ang0.mul(imp0);
	angularVelocityA.add(friction0Ang0);

	friction0Ang1.mul(invInertiaB);

	hkVector4f lin1;
	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin0Lin0);
	lin1.mul(imp0);
	linearVelocityB.sub(lin1);

	friction0Ang1.mul(imp0);
	angularVelocityB.add(friction0Ang1);

	hkVector4f friction1Ang0;
	hkVector4f friction1Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

	hkSimdFloat32 imp1;
	imp1 = impulse.getComponent<1>();

	friction1Ang0.mul(invInertiaA);

	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin1Lin0);
	lin0.mul(imp1);
	linearVelocityA.add(lin0);

	friction1Ang0.mul(imp1);
	angularVelocityA.add(friction1Ang0);

	friction1Ang1.mul(invInertiaB);

	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin1Lin0);
	lin1.mul(imp1);
	linearVelocityB.sub(lin1);

	friction1Ang1.mul(imp1);
	angularVelocityB.add(friction1Ang1);

	hkVector4f friction2Ang0;
	hkVector4f friction2Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

	hkSimdFloat32 frictionRadius;
	frictionRadius.load<1>(jac->m_frictionRadius);

	hkSimdFloat32 imp2;
	imp2 = impulse.getComponent<2>();
	imp2.mul(frictionRadius);

	friction2Ang0.mul(invInertiaA);
	friction2Ang0.mul(imp2);
	angularVelocityA.add(friction2Ang0);

	friction2Ang1.mul(invInertiaB);
	friction2Ang1.mul(imp2);
	angularVelocityB.add(friction2Ang1);

	cp.m_linearVelocityA.setVector<0>(linearVelocityA);
	cp.m_angularVelocityA.setVector<0>(angularVelocityA);
	cp.m_linearVelocityB.setVector<0>(linearVelocityB);
	cp.m_angularVelocityB.setVector<0>(angularVelocityB);
}
}   // namespace ns_hknpContactSolverFunctions_applyFrictionImpulse3_hknpMxContactSolver

// @f4 0x1417b5320
namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpMxContactSolver {
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;

class hknpCsJacRange
{
public:
    char pad00[0x10];
    hknpCsJacRange* m_next;         // 0x10
    char pad18[8];
    unsigned char m_solverId;       // 0x20
    char pad21[0x0f];
};

class hknpCsContactJacRange : public hknpCsJacRange {};

class hknpConstraintSolver
{
public:
    template <typename JacRange, typename Impl>
    static const hknpCsJacRange* iterateSolveJacobians(
        Impl impl,
        const hknpSimulationThreadContext& tl,
        const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep,
        const hknpCsJacRange* jacRange_,
        hknpSolverVelocity* solverVelA,
        hknpSolverVelocity* solverVelB,
        const hknpIdxRange& motionEntryA,
        const hknpIdxRange& motionEntryB);
};

// src: PC_PDB_2019 0x1417b5320
template <typename JacRange, typename Impl>
const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians(
    Impl impl,
    const hknpSimulationThreadContext& tl,
    const hknpSolverStepInfo& stepInfo,
    const hknpSolverStep& solverStep,
    const hknpCsJacRange* jacRange_,
    hknpSolverVelocity* solverVelA,
    hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA,
    const hknpIdxRange& motionEntryB)
{
    const JacRange* jacRange = static_cast<const JacRange*>(jacRange_);
    unsigned char solverId = jacRange->m_solverId;
    do
    {
        if (impl)
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const JacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

typedef void (*SolveFn)(const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsContactJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);

template const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, SolveFn>(
    SolveFn, const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);
}   // namespace ns_hknpConstraintSolver_iterateSolveJacobians_hknpMxContactSolver

// @f4 0x1417b5750
namespace ns_hkMxVectorUtil_rotateInverseDirection_3 {
namespace hkMxVectorUtil
{
template <int M>
void rotateInverseDirection(const hkMxVectorf<4>& rotation, const hkMxVectorf<M>& direction, hkMxVectorf<M>& result);

// src: PC_PDB_2019 0x1417b5750
template <>
void rotateInverseDirection<3>(const hkMxVectorf<4>& rotation, const hkMxVectorf<3>& direction, hkMxVectorf<3>& result)
{
    hkMatrix3f matrix;
    matrix.setCols(rotation.m_vec.v[0], rotation.m_vec.v[1], rotation.m_vec.v[2]);
    hkMatrix3f inverse;
    inverse._setTranspose(matrix);
    hkVector4f in0, in1, in2;
    direction.getVector<0>(in0);
    direction.getVector<1>(in1);
    direction.getVector<2>(in2);
    result.m_vec.v[0]._setRotatedDir(inverse, in0);
    result.m_vec.v[1]._setRotatedDir(inverse, in1);
    result.m_vec.v[2]._setRotatedDir(inverse, in2);
}
}
}   // namespace ns_hkMxVectorUtil_rotateInverseDirection_3
