// Functions of Umbra/ShadowCullerExt in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <cstdint>

// @f4 0x1428a85b0
namespace ns_Umbra_ShadowCullerExt_ctor_Umbra_ShadowCullerExt {
void Umbra_ImpShadowCuller_operator_assign(char* a, char* b);

// Runs Umbra_ImpShadowCuller_operator_assign on the 16-aligned buffers.
char* Umbra_ShadowCullerExt_ctor_Umbra_ShadowCullerExt(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpShadowCuller_operator_assign(a, b);
    return first;
}
}   // namespace ns_Umbra_ShadowCullerExt_ctor_Umbra_ShadowCullerExt

// @f4 0x1428a85f0
namespace ns_Umbra_ShadowCullerExt_ctor_void {
namespace Umbra
{
class ImpShadowCullerExt;
void Umbra_ImpShadowCuller_ctor(ImpShadowCullerExt* imp);

class ImpShadowCullerExt
{
public:
    ImpShadowCullerExt()
    {
        Umbra_ImpShadowCuller_ctor(this);
    }
};

class ShadowCullerExt
{
public:
    ShadowCullerExt();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a85f0 (Umbra::ShadowCullerExt::ShadowCullerExt)
ShadowCullerExt::ShadowCullerExt()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpShadowCullerExt;
}
}
}   // namespace ns_Umbra_ShadowCullerExt_ctor_void

// @f4 0x1428a9540
namespace ns_Umbra_ShadowCullerExt_operator_assign {
void Umbra_ImpShadowCuller_operator_assign(char* a, char* b);

// Runs Umbra_ImpShadowCuller_operator_assign on the 16-aligned buffers.
char* Umbra_ShadowCullerExt_operator_assign(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpShadowCuller_operator_assign(a, b);
    return first;
}
}   // namespace ns_Umbra_ShadowCullerExt_operator_assign
