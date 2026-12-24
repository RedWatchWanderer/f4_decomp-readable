// Functions of Scaleform/kernel/heappt/HeapPT_Starter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstring>

// @f4 0x14241d520
namespace ns_Scaleform_HeapPT_Starter_ctor {
void Scaleform_HeapPT_Granulator_ctor(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64);

unsigned __int64 Scaleform_HeapPT_Starter_ctor(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_HeapPT_Granulator_ctor(auiArg0, auiArg1, 0x100, auiArg2, auiArg3);
	return auiArg0;
}
}   // namespace ns_Scaleform_HeapPT_Starter_ctor

// @f4 0x14241d550
namespace ns_Scaleform_HeapPT_Starter_Alloc {
void Scaleform_HeapPT_Granulator_Alloc();

void Scaleform_HeapPT_Starter_Alloc(void)
{
    Scaleform_HeapPT_Granulator_Alloc();
    return;
}
}   // namespace ns_Scaleform_HeapPT_Starter_Alloc

// @f4 0x14241d560
namespace ns_Scaleform_HeapPT_Starter_Free {
void Scaleform_HeapPT_Granulator_Free();

void Scaleform_HeapPT_Starter_Free(void)
{
    Scaleform_HeapPT_Granulator_Free();
    return;
}
}   // namespace ns_Scaleform_HeapPT_Starter_Free

// @f4 0x14241d570
namespace ns_Scaleform_HeapPT_Starter_VisitMem {
uint64_t Scaleform_HeapPT_Granulator_VisitMem(uint64_t, uint64_t, uint32_t, uint32_t);

uint64_t Scaleform_HeapPT_Starter_VisitMem(uint64_t arg1, uint64_t arg2)
{
    return Scaleform_HeapPT_Granulator_VisitMem(arg1, arg2, static_cast<uint32_t>(static_cast<uint64_t>(3) - 0x1), 3);
}
}   // namespace ns_Scaleform_HeapPT_Starter_VisitMem

// @f4 0x14241d580
namespace ns_Scaleform_HeapPT_Starter_VisitSegments {
void* Scaleform_HeapPT_Granulator_VisitSegments_Scaleform_Heap_SegVisitor_u_int_u_int(void* a, void* b, uint32_t c, uint32_t d);

// Reasoned: Scaleform_HeapPT_Granulator_VisitSegments_Scaleform_Heap_SegVisitor_u_int_u_int with its fixed arguments (2, 0x82).
void* Scaleform_HeapPT_Starter_VisitSegments(void* a, void* b)
{
    return Scaleform_HeapPT_Granulator_VisitSegments_Scaleform_Heap_SegVisitor_u_int_u_int(a, b, 2, 0x82);
}
}   // namespace ns_Scaleform_HeapPT_Starter_VisitSegments
