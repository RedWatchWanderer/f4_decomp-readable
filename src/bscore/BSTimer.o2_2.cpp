// Functions of bscore/BSTimer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aecdb0
namespace ns_init_appTimer {
extern unsigned char appTimer_2[];
void BSTimer_Init(void* apData, int aiValue);

void init_appTimer()
{
	BSTimer_Init(appTimer_2, 0);
}
}   // namespace ns_init_appTimer
