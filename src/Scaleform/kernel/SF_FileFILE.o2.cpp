// Functions of Scaleform/kernel/SF_FileFILE in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14241bfc0
namespace ns_Scaleform_FILEFile_ctor_iobuf_char_int {
// rewrite: vol (insights L0646)

// src: PC_PDB_2019 0x14241bfc0 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_RefCountImplCore_vftable[];
extern uint8_t Scaleform_FILEFile_vftable[];
uint8_t* Scaleform_String_ctor_void(uint8_t*);
void Scaleform_String_operator_assign_char(uint8_t*, uint8_t*);

struct Vol_0_uint32_t
{
    uint32_t volatile f;
};

uint64_t Scaleform_FILEFile_ctor(uint64_t a0, uint64_t a1, uint64_t a2, uint32_t a3)
{
    uint32_t v0;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)Scaleform_RefCountImplCore_vftable;
    ((Vol_0_uint32_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x8))->f = 1;
    *(uint64_t*)((uint8_t*)(uint8_t*)(a0 + (uint64_t)0x10) - 0x10) = (uint64_t)Scaleform_FILEFile_vftable;
    Scaleform_String_ctor_void((uint8_t*)(a0 + (uint64_t)0x10));
    Scaleform_String_operator_assign_char((uint8_t*)(a0 + (uint64_t)0x10), (uint8_t*)a2);
    *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x18) = (uint8_t)0x1;
    *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 3;
    if ((a3 != 0)) {
        *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x28) = 0x1003;
        v0 = a3;
    } else {
        v0 = 0;
    }
    *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x20) = a1;
    *(uint32_t*)((uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) + 4) = (uint32_t)0x0; *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c) = (uint32_t)0x0;
    return a0;
}
}   // namespace ns_Scaleform_FILEFile_ctor_iobuf_char_int
