// Functions of Havok/cloth/cloth/operator/convert/hclOutputConvertOperatorCpu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x141ec0f70
namespace ns_hclOutputConvertOperator_ctor_void {
// src: PC_PDB_2019 0x141ec0f70 (declaration types; members are read and written at byte offsets)

extern uint8_t hclOperator_vftable[];
extern uint8_t hclOutputConvertOperator_vftable[];
extern uint8_t string_2321[];
uint8_t* hkStringPtr_operator_assign_char(uint8_t*, uint8_t*);
void hkStringPtr_ctor_char(uint8_t*, uint8_t*);

uint64_t hclOutputConvertOperator_ctor(uint8_t* a0)
{
    *(uint32_t*)(a0 + 0x8) = 0xffff0001u;
    *(uint64_t*)(a0) = (uint64_t)hclOperator_vftable;
    hkStringPtr_ctor_char((a0 + 0x10), 0);
    *(uint32_t*)(a0 + 0x18) = 0xf;
    ((uint64_t*)(a0))[0] = (uint64_t)hclOutputConvertOperator_vftable;
    *(uint32_t*)((uint8_t*)(a0 + 0x20) + 4) = (uint32_t)0x0; *(uint32_t*)(a0 + 0x20) = (uint32_t)0x0;
    hkStringPtr_operator_assign_char((a0 + 0x10), string_2321);
    return (uint64_t)a0;
}
}   // namespace ns_hclOutputConvertOperator_ctor_void

// @f4 0x141ec0fe0
namespace ns_hclOutputConvertOperator_dtor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* hclOperator_vftable[];
void hkStringPtr_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void hclOutputConvertOperator_dtor(Object* apThis)
{
	apThis->pVtable = hclOperator_vftable;
	hkStringPtr_dtor(&apThis->k10);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_hclOutputConvertOperator_dtor
