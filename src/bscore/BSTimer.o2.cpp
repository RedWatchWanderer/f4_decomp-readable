// Functions of bscore/BSTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <random>
#include <string.h>
#include "MemoryManager.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x141b13a80
namespace ns_BSTimer_Enable {
extern uint64_t BSTimer_uiFrequency;

uint64_t BSTimer_GetHighPrecisionTime();

struct BSTimer
{
    uint64_t iHighPrecisionInitTime;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t uiLastTime;
    uint64_t uiFirstTime;
    uint64_t uiDisabledLastTime;
    uint64_t uiDisabledFirstTime;
    uint32_t uiDisableCounter;
};

void BSTimer_Enable(BSTimer* scope)
{
    if (scope->uiDisableCounter != 0)
    {
        scope->uiDisableCounter--;
        if (scope->uiDisableCounter == 0)
        {
            uint64_t now = BSTimer_GetHighPrecisionTime();
            uint32_t ticks = (uint32_t)(((now - scope->iHighPrecisionInitTime) * 1000) / BSTimer_uiFrequency);
            scope->uiLastTime = (uint32_t)ticks - scope->uiDisabledLastTime;
            scope->uiFirstTime = ticks - scope->uiDisabledFirstTime;
        }
    }
}
}   // namespace ns_BSTimer_Enable

// @f4 0x141b13ad0
namespace ns_BSTimer_Disable {
extern uint64_t BSTimer_uiFrequency;
uint64_t BSTimer_GetHighPrecisionTime();

// One-shot timer snapshot: the first call samples the clock and records the
// elapsed-millisecond deltas; later calls only advance the call counter.
struct BSTimer {
    uint64_t iHighPrecisionInitTime;     // +0x00  clock reading taken at creation
    uint64_t reserved0;     // +0x08  reserved
    uint64_t reserved1;     // +0x10  reserved
    uint64_t uiLastTime;     // +0x18  earlier sample compared against currentA
    uint64_t uiFirstTime;     // +0x20  earlier sample compared against currentB
    uint64_t uiDisabledLastTime;      // +0x28  newest elapsed-millisecond sample A
    uint64_t uiDisabledFirstTime;      // +0x30  newest elapsed-millisecond sample B
    uint32_t uiDisableCounter;     // +0x38  number of calls made so far
};

void BSTimer_Disable(BSTimer* self)
{
    uint32_t count = self->uiDisableCounter;
    self->uiDisableCounter = count + 1;
    if (count == 0) {
        uint64_t now = BSTimer_GetHighPrecisionTime();
        uint64_t elapsed = (now - self->iHighPrecisionInitTime) * 1000 / BSTimer_uiFrequency;
        uint32_t ms = (uint32_t)elapsed;
        self->uiDisabledLastTime = (uint64_t)ms - self->uiLastTime;
        self->uiDisabledFirstTime = (uint64_t)ms - self->uiFirstTime;
    }
}
}   // namespace ns_BSTimer_Disable

// @f4 0x142aecdb0
extern unsigned char appTimer[];
void BSTimer_Init(void* apData, int aiValue);

void init_appTimer()
{
	BSTimer_Init(appTimer, 0);
}
