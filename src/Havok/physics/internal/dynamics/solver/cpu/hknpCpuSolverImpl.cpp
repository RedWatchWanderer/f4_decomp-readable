// Functions of Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/Vector4.h"
#include "shared/hknpDeactivationState.h"

// @f4 0x141a7b0a0  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:104
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpCpuSolverImpl(const Vector4* r)
{
    const __m128 e = _mm_rsqrt_ps(r->value);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r->value, e), e);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), ree);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), e));
}

// @f4 0x141a7b480  Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl.cpp:98
extern unsigned long hkMonitorStream_m_instance;

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *m_start;
    char *m_end;
    void *m_capacity;
    char *m_capacityMinus16;
    void timer(const char *name)
    {
        timerAt(name, m_end, m_capacityMinus16);
    }
    void timerAt(const char *name, char *cursor, char *cap)
    {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

struct Stream
{
    void *m_allocator;
    int m_numTotalElements;
};
struct StreamWriter
{
    Stream *m_blockStream;
    char *m_currentBlock;
    int m_currentByteLocation, m_currentBlockNumElems;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(StreamWriter *);
struct __declspec(align(16)) LinkedRange
{
    char *m_startBlock;
    unsigned short m_startByteLocation, m_startBlockNumElements;
    int m_numElements;
    LinkedRange *m_next;
    void setStartPoint(const StreamWriter &w)
    {
        unsigned short byteOffset = static_cast<unsigned short>(w.m_currentByteLocation);
        unsigned short elementIndex = static_cast<unsigned short>(w.m_currentBlockNumElems);
        int total = -(w.m_blockStream->m_numTotalElements + w.m_currentBlockNumElems);
        m_startBlock = w.m_currentBlock;
        m_startByteLocation = byteOffset;
        m_startBlockNumElements = elementIndex;
        m_numElements = total;
    }
};
extern void hkBlockStreamBase_Range_setEndPoint(LinkedRange *, const StreamWriter *);
struct hkBlockStreamCommandWriter
{
    char state[16];
    StreamWriter m_writer;
};
class hknpSolverVelocity
{
    char data[32];
};
class hknpSolverSumVelocity
{
    char data[32];
};
class hknpMotion;
class hknpMotionProperties;
struct hknpSpaceSplitterData;
struct hknpSolverStep
{
#ifdef __clang__
    // init writes a SIMD vector at offset 0x10.
    alignas(16)
#endif
    char data[48];
};
struct hknpSolverInfo
{
    char config[0xb4];
    int m_numSteps;
};
struct hknpIdxRange
{
    int m_start, m_numElements;
};
class hknpBody;
class hknpBodyQuality;
class hknpSolverStepInfo
{
  public:
    char state[0x28];
    hknpSolverInfo *m_solverInfo;
    char solverState[0x10];
    hknpIdxRange *m_motionGridEntriesStart;
    hknpBody* m_bodies;
    hknpMotion *m_motions;
    hknpBodyQuality* m_qualities;
    hknpSolverVelocity *m_solverVelocities;
    char otherVelocities[0x20];
    hknpSolverSumVelocity *m_solverSumVelocities;
    hknpDeactivationState *m_deactivationStates;
    hknpMotionProperties *m_motionProperties;
};
struct hknpWorld
{
    char config[0x498];
    bool m_deactivationEnabled;
};
struct hknpDeactivationThreadData
{
    unsigned *m_solverVelOkToDeactivate_m_storage_m_words_m_data;
    int m_solverVelOkToDeactivate_m_storage_m_words_m_size, m_solverVelOkToDeactivate_m_storage_m_words_m_capacityAndFlags, m_solverVelOkToDeactivate_m_storage_m_numBits;
};
class hknpSimulationThreadContext
{
  public:
    hknpWorld *m_world;
    char state[0x238];
    hknpDeactivationThreadData *m_deactivationData;
    char solverState[0x18];
    hknpSpaceSplitterData *m_spaceSplitterData;
    char threadState[0x138];
    hkBlockStreamCommandWriter *m_commandWriter;
    LinkedRange **m_commandGrid;
    mutable LinkedRange m_currentGridEntryRange;
};
extern void hknpSolverStep_init(hknpSolverStep *, const hknpSolverInfo &, int, int);
extern void hknpSolverIntegrator_subIntegrate(const hknpSimulationThreadContext &, const hknpSolverStep &, hknpSolverVelocity *__restrict,
                          hknpSolverSumVelocity *__restrict, int, const hknpSolverInfo &,
                          const hknpMotionProperties *__restrict);
extern void hknpSolverIntegrator_subIntegrateLastStep(const hknpSolverStep &, hknpSolverVelocity *, hknpSolverSumVelocity *, int, hknpMotion *,
                          hknpDeactivationState *, const hknpMotionProperties *__restrict, hknpSolverStepInfo *,
                          const hknpSimulationThreadContext &, hknpSpaceSplitterData *, unsigned *, int, int);

struct hknpSpaceSplitter
{
    static int getLinkIdxUnchecked(short a, short b)
    {
        short major = static_cast<short>(a >= b ? a : b);
        short minor = static_cast<short>(a >= b ? b : a);
        return (static_cast<short>(major + 1) * static_cast<short>(major) >> 1) + minor;
    }
};

// src: PC_PDB_2019 0x141a7b480
void hknpSubIntegrateProcess(const hknpSimulationThreadContext &tl, int iStep, int iMicroStep, int threadIdx,
                             unsigned char cellIdx, hknpSolverStepInfo *solverStepInfo)
{
    Monitor *monitorStream = static_cast<Monitor *>(TlsGetValue(hkMonitorStream_m_instance));
    monitorStream->timer("TtSubIntegrate");
    int linkIndex = hknpSpaceSplitter::getLinkIdxUnchecked(cellIdx, cellIdx);
    tl.m_currentGridEntryRange.setStartPoint(tl.m_commandWriter->m_writer);
    hknpSolverStep solverStep;
    hknpSolverStep_init(&solverStep, *solverStepInfo->m_solverInfo, iStep, iMicroStep);
    const hknpIdxRange &motionEntry = solverStepInfo->m_motionGridEntriesStart[cellIdx];
    int numSolverVel = (motionEntry.m_numElements + 3) & ~3;
    if (iStep < solverStepInfo->m_solverInfo->m_numSteps - 1)
    {
        monitorStream->timer("TtSubIntegrate");
        hknpSolverIntegrator_subIntegrate(tl, solverStep, solverStepInfo->m_solverVelocities + motionEntry.m_start,
                      solverStepInfo->m_solverSumVelocities + motionEntry.m_start, numSolverVel, *solverStepInfo->m_solverInfo,
                      solverStepInfo->m_motionProperties);
    }
    else
    {
        monitorStream->timer("TtSubIntegrateLast");
        if (tl.m_world->m_deactivationEnabled)
            hknpSolverIntegrator_subIntegrateLastStep(solverStep, solverStepInfo->m_solverVelocities + motionEntry.m_start,
                          solverStepInfo->m_solverSumVelocities + motionEntry.m_start, numSolverVel, solverStepInfo->m_motions,
                          solverStepInfo->m_deactivationStates, solverStepInfo->m_motionProperties, solverStepInfo, tl, tl.m_spaceSplitterData,
                          tl.m_deactivationData->m_solverVelOkToDeactivate_m_storage_m_words_m_data, motionEntry.m_start, tl.m_deactivationData->m_solverVelOkToDeactivate_m_storage_m_numBits);
        else
            hknpSolverIntegrator_subIntegrateLastStep(solverStep, solverStepInfo->m_solverVelocities + motionEntry.m_start,
                          solverStepInfo->m_solverSumVelocities + motionEntry.m_start, numSolverVel, solverStepInfo->m_motions,
                          solverStepInfo->m_deactivationStates, solverStepInfo->m_motionProperties, solverStepInfo, tl, tl.m_spaceSplitterData, 0,
                          0, 0);
    }
    LinkedRange &range = tl.m_currentGridEntryRange;
    hkBlockStreamBase_Range_setEndPoint(&range, &tl.m_commandWriter->m_writer);
    StreamWriter &writer = tl.m_commandWriter->m_writer;
    if (range.m_numElements)
    {
        LinkedRange *head = *tl.m_commandGrid + linkIndex;
        if (!head->m_numElements)
            *head = range;
        else
        {
            LinkedRange *entry = static_cast<LinkedRange *>(writer.m_currentByteLocation + 32 <= 4064 ? writer.m_currentBlock + 32 + writer.m_currentByteLocation
                                                                           : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer));
            *entry = range;
            if (!head->m_numElements)
                *head = *entry;
            else
            {
                entry->m_next = head->m_next;
                head->m_next = entry;
            }
            writer.m_currentByteLocation += 32;
            ++writer.m_currentBlockNumElems;
        }
    }
    tl.m_currentGridEntryRange.setStartPoint(tl.m_commandWriter->m_writer);
    char *h = monitorStream->m_end;
    char *cap = monitorStream->m_capacityMinus16;
    monitorStream->timerAt("Et", h, cap);
    monitorStream->timerAt("Et", monitorStream->m_end, cap);
}
