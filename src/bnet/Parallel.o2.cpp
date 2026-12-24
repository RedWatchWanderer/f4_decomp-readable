// Functions of bnet/Parallel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <utility>
#include <windows.h>
#include <winhttp.h>
#include <memory>

// @f4 0x142620320
namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError {
// src: PDB 1.10.155
// bnet::ta::Sequence<bnet::ta::NonThreadSafe, bnet::ta::ErrorPropagation>::OnError(Job*, ErrorPropagation)
//
// Reads the job's 64-bit state word twice under a full barrier: the first read decides whether the
// error has to be reported at all, the second hands the observed value to the sequence's error handler.
// Reproducing the two hand-written barrier loops (an interlocked OR with an empty mask) is what keeps
// the compare-exchange shape and the handler call's vtable slot.

namespace bnet
{
namespace ta
{

struct NonThreadSafe { };
struct ErrorPropagation { };

class Job
{
public:
    long long pad0;
    volatile __int64 state;     // 0x08
};

class Sequence
{
public:
    virtual void OnJobStarted();
    virtual void OnJobFinished();
    virtual void OnJobCancelled();
    virtual void OnJobSucceeded();
    virtual void OnErrorReported(__int64 state);
};

} // namespace ta
} // namespace bnet

void bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError(bnet::ta::Sequence* self, bnet::ta::Job* job, bnet::ta::ErrorPropagation propagation)
{
    const __int64 state = _InterlockedOr64(&job->state, 0);
    if (state != 0)
    {
        const __int64 flags = _InterlockedOr64(&job->state, 0);
        self->OnErrorReported(flags);
    }
}
}   // namespace ns_bnet_Parallel_bnet_ta_NonThreadSafe_bnet_ta_ErrorPropagation_OnError
