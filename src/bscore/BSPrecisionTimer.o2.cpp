// Functions of bscore/BSPrecisionTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aecdc0
namespace ns_init_PrecisionTimerInitializer {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern float real_3f800000;
extern float real_3a83126f;
extern float BSPrecisionTimer_fFrequencyMS;
extern float BSPrecisionTimer_fFrequencyMSRecip;

void init_PrecisionTimerInitializer()
{
    LARGE_INTEGER frequency;
    QueryPerformanceFrequency(&frequency);
    float ticks = (float)frequency.QuadPart * real_3a83126f;
    float value = real_3f800000 / ticks;
    BSPrecisionTimer_fFrequencyMS = ticks;
    BSPrecisionTimer_fFrequencyMSRecip = value;
}
}   // namespace ns_init_PrecisionTimerInitializer
