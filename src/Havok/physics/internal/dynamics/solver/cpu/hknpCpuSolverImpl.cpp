// Functions of Havok/physics/internal/dynamics/solver/cpu/hknpCpuSolverImpl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>
#include "havok_base.h"
#include "shared/Vector4.h"
#include "shared/hknpDeactivationState.h"

// @f4 0x141a7b0a0
namespace ns_hkMath_quadReciprocalSquareRoot_hknpCpuSolverImpl {
// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpCpuSolverImpl(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpCpuSolverImpl

// @f4 0x141a7b480
namespace ns_hknpSubIntegrateProcess {
extern unsigned long hkMonitorStream_m_instance;
extern const char str_Et[];

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        timerAt(name, end, limit);
    }
    void timerAt(const char *name, char *cursor, char *cap)
    {
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            command->ticks = static_cast<unsigned>(__rdtsc());
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

struct BlockStream
{
    void *allocator;
    int count;
};
struct StreamWriter
{
    BlockStream *stream;
    char *block;
    int offset, count;
};
extern void *hkBlockStreamBase_Writer_allocateAndAccessNewBlock(StreamWriter *);
struct __declspec(align(16)) Range
{
    char *block;
    unsigned short offset, index;
    int count;
    Range *next;
    void begin(const StreamWriter &w)
    {
        unsigned short byteOffset = static_cast<unsigned short>(w.offset);
        unsigned short elementIndex = static_cast<unsigned short>(w.count);
        int total = -(w.stream->count + w.count);
        block = w.block;
        offset = byteOffset;
        index = elementIndex;
        count = total;
    }
};
extern void hkBlockStreamBase_Range_setEndPoint(Range *, const StreamWriter *);
struct CommandWriter
{
    char state[16];
    StreamWriter writer;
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
    int steps;
};
struct hknpIdxRange
{
    int start, count;
};
class hknpSolverStepInfo
{
  public:
    char state[0x28];
    hknpSolverInfo *info;
    char solverState[0x10];
    hknpIdxRange *cells;
    void *cellState;
    hknpMotion *motions;
    void *motionState;
    hknpSolverVelocity *velocities;
    char otherVelocities[0x20];
    hknpSolverSumVelocity *sums;
    hknpDeactivationState *deactivation;
    hknpMotionProperties *properties;
};
struct World
{
    char config[0x498];
    bool deactivationEnabled;
};
struct BitField
{
    unsigned *bits;
    int capacity, flags, bitCount;
};
class hknpSimulationThreadContext
{
  public:
    World *world;
    char state[0x238];
    BitField *deactivation;
    char solverState[0x18];
    hknpSpaceSplitterData *splitter;
    char threadState[0x138];
    CommandWriter *commands;
    Range **ranges;
    mutable Range range;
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
    tl.range.begin(tl.commands->writer);
    hknpSolverStep solverStep;
    hknpSolverStep_init(&solverStep, *solverStepInfo->info, iStep, iMicroStep);
    const hknpIdxRange &motionEntry = solverStepInfo->cells[cellIdx];
    int numSolverVel = (motionEntry.count + 3) & ~3;
    if (iStep < solverStepInfo->info->steps - 1)
    {
        monitorStream->timer("TtSubIntegrate");
        hknpSolverIntegrator_subIntegrate(tl, solverStep, solverStepInfo->velocities + motionEntry.start,
                      solverStepInfo->sums + motionEntry.start, numSolverVel, *solverStepInfo->info,
                      solverStepInfo->properties);
    }
    else
    {
        monitorStream->timer("TtSubIntegrateLast");
        if (tl.world->deactivationEnabled)
            hknpSolverIntegrator_subIntegrateLastStep(solverStep, solverStepInfo->velocities + motionEntry.start,
                          solverStepInfo->sums + motionEntry.start, numSolverVel, solverStepInfo->motions,
                          solverStepInfo->deactivation, solverStepInfo->properties, solverStepInfo, tl, tl.splitter,
                          tl.deactivation->bits, motionEntry.start, tl.deactivation->bitCount);
        else
            hknpSolverIntegrator_subIntegrateLastStep(solverStep, solverStepInfo->velocities + motionEntry.start,
                          solverStepInfo->sums + motionEntry.start, numSolverVel, solverStepInfo->motions,
                          solverStepInfo->deactivation, solverStepInfo->properties, solverStepInfo, tl, tl.splitter, 0,
                          0, 0);
    }
    Range &range = tl.range;
    hkBlockStreamBase_Range_setEndPoint(&range, &tl.commands->writer);
    StreamWriter &writer = tl.commands->writer;
    if (range.count)
    {
        Range *head = *tl.ranges + linkIndex;
        if (!head->count)
            *head = range;
        else
        {
            Range *entry = static_cast<Range *>(writer.offset + 32 <= 4064 ? writer.block + 32 + writer.offset
                                                                           : hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&writer));
            *entry = range;
            if (!head->count)
                *head = *entry;
            else
            {
                entry->next = head->next;
                head->next = entry;
            }
            writer.offset += 32;
            ++writer.count;
        }
    }
    tl.range.begin(tl.commands->writer);
    char *cursor = monitorStream->end;
    char *cap = monitorStream->limit;
    monitorStream->timerAt(str_Et, cursor, cap);
    monitorStream->timerAt(str_Et, monitorStream->end, cap);
}
}   // namespace ns_hknpSubIntegrateProcess
