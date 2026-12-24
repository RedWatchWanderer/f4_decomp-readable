// Functions of Scaleform/kernel/SF_Timer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x142122800
namespace ns_Scaleform_Timer_GetProfileSeconds {
extern uint64_t StartTime_SF_Timer;
extern uint32_t S1_SF_Timer;
extern double real_3eb0c6f7a0b5ed8d;

uint64_t Scaleform_Timer_GetProfileTicks();

double Scaleform_Timer_GetProfileSeconds()
{
    if ((S1_SF_Timer & 1) == 0)
    {
        S1_SF_Timer |= 1;
        StartTime_SF_Timer = Scaleform_Timer_GetProfileTicks();
    }
    uint64_t elapsed = Scaleform_Timer_GetProfileTicks() - StartTime_SF_Timer;
    return (double)elapsed * real_3eb0c6f7a0b5ed8d;
}
}   // namespace ns_Scaleform_Timer_GetProfileSeconds

// @f4 0x142122850
namespace ns_Scaleform_Timer_GetProfileTicks {
struct CounterTarget;

struct TimerProvider
{
    virtual void unk00();
    virtual void unk08();
    virtual uint64_t unk10(uint64_t counter);
    virtual uint64_t unk18(uint64_t frequency);
};

extern CounterTarget* TimerOverrideInstance;
extern uint64_t perfFreq;

uint64_t Scaleform_Timer_GetProfileTicks()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    TimerProvider* provider = (*reinterpret_cast<TimerProvider**>(&TimerOverrideInstance));
    uint64_t ticks;
    if (provider != 0)
    {
        ticks = provider->unk10(counter.QuadPart);
        provider = (*reinterpret_cast<TimerProvider**>(&TimerOverrideInstance));
    }
    else
    {
        ticks = counter.QuadPart;
    }

    uint64_t frequency = perfFreq;
    if (frequency == 0)
    {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        frequency = freq.QuadPart;
        provider = (*reinterpret_cast<TimerProvider**>(&TimerOverrideInstance));
        perfFreq = frequency;
    }

    if (provider != 0)
        frequency = provider->unk18(frequency);

    return ticks * 1000000 / frequency;
}
}   // namespace ns_Scaleform_Timer_GetProfileTicks

// @f4 0x1421228e0
namespace ns_Scaleform_Timer_GetRawFrequency {
struct LARGE_INTEGER
{
    int64_t QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER* lpFrequency);

namespace Scaleform
{
class Timer
{
public:
    class TimerOverride
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual uint64_t GetRawFrequency(uint64_t frequency);
    };

    static uint64_t GetRawFrequency();
};
}

extern Scaleform::Timer::TimerOverride* TimerOverrideInstance;
extern uint64_t perfFreq;

// src: PC_PDB_2019 0x1421228e0
uint64_t Scaleform::Timer::GetRawFrequency()
{
    LARGE_INTEGER freq;
    if (!perfFreq)
    {
        QueryPerformanceFrequency(&freq);
        perfFreq = freq.QuadPart;
    }
    if (TimerOverrideInstance)
        return TimerOverrideInstance->GetRawFrequency(perfFreq);
    return perfFreq;
}
}   // namespace ns_Scaleform_Timer_GetRawFrequency

// @f4 0x142122930
namespace ns_Scaleform_Timer_GetRawTicks {
struct CounterTarget
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint64_t unk10(uint64_t counter) = 0;
};

extern CounterTarget* TimerOverrideInstance;

uint64_t Scaleform_Timer_GetRawTicks()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    CounterTarget* target = TimerOverrideInstance;
    if (target != 0)
        return target->unk10(counter.QuadPart);

    return counter.QuadPart;
}
}   // namespace ns_Scaleform_Timer_GetRawTicks

// @f4 0x142122970
namespace ns_Scaleform_Timer_GetTicks {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

namespace Scaleform
{

class Timer
{
public:
    static unsigned __int64 GetTicks();
};

// src: PC_PDB_2019 0x142122970
unsigned __int64 Timer::GetTicks()
{
    return GetTickCount64() * 1000;
}

}
}   // namespace ns_Scaleform_Timer_GetTicks

// @f4 0x142122990
namespace ns_Scaleform_Timer_GetTicksMs {
extern void (*imp_GetTickCount64)(void);

void Scaleform_Timer_GetTicksMs(void)
{
    imp_GetTickCount64();
    return;
}
}   // namespace ns_Scaleform_Timer_GetTicksMs

// @f4 0x1421229a0
namespace ns_Scaleform_Timer_GetTimerOverride {
extern void* TimerOverrideInstance;

void* Scaleform_Timer_GetTimerOverride()
{
    return TimerOverrideInstance;
}
}   // namespace ns_Scaleform_Timer_GetTimerOverride

// @f4 0x1421229b0
namespace ns_Scaleform_Timer_SetTimerOverride {
extern void* TimerOverrideInstance;

void Scaleform_Timer_SetTimerOverride(void* apArg1)
{
    TimerOverrideInstance = apArg1;
}
}   // namespace ns_Scaleform_Timer_SetTimerOverride

// @f4 0x1421229c0
namespace ns_Scaleform_Timer_TicksToSeconds {
// src: PC_PDB_2019 0x1421229c0
// Scaleform::Timer::TicksToSeconds

namespace Scaleform {

class Timer
{
public:
    static double TicksToSeconds(unsigned __int64 ticks);
};

double Timer::TicksToSeconds(unsigned __int64 ticks)
{
    return static_cast<double>(ticks) * 1.0e-6;
}

} // namespace Scaleform
}   // namespace ns_Scaleform_Timer_TicksToSeconds

// @f4 0x1421229e0
namespace ns_Scaleform_Timer_initializeTimerSystem {
// Empty stub: returns immediately without touching any state.
void Scaleform_Timer_initializeTimerSystem() {
}
}   // namespace ns_Scaleform_Timer_initializeTimerSystem

// @f4 0x1421229f0
namespace ns_Scaleform_Timer_shutdownTimerSystem {
// Empty stub: returns immediately without touching any state.
void Scaleform_Timer_shutdownTimerSystem() {
}
}   // namespace ns_Scaleform_Timer_shutdownTimerSystem
