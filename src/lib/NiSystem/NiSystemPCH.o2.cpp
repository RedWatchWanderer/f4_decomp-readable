// Functions of lib/NiSystem/NiSystemPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee010
namespace ns_init_DEG_75_NiSystemPCH {
extern float DEG_1_NiSystemPCH;
extern float DEG_75_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_75_NiSystemPCH()
{
    DEG_75_NiSystemPCH = DEG_1_NiSystemPCH * 75.0f;
}
}   // namespace ns_init_DEG_75_NiSystemPCH

// @f4 0x142aee030
namespace ns_init_DEG_90_NiSystemPCH {
extern float DEG_1_NiSystemPCH;
extern float DEG_90_NiSystemPCH;

// Derives one global setting from another at startup.
void init_DEG_90_NiSystemPCH()
{
    DEG_90_NiSystemPCH = DEG_1_NiSystemPCH * 90.0f;
}
}   // namespace ns_init_DEG_90_NiSystemPCH
