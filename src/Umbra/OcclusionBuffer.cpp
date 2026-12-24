// Functions of Umbra/OcclusionBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <math.h>
#include <string.h>
#include <atomic>
#include <emmintrin.h>
#include <algorithm>

// @f4 0x1428a7f80
namespace ns_Umbra_OcclusionBuffer_ctor_Umbra_OcclusionBuffer {
void Umbra_ImpOcclusionBuffer_operator_assign(char* a, char* b);

// Runs Umbra_ImpOcclusionBuffer_operator_assign on the 16-aligned buffers.
char* Umbra_OcclusionBuffer_ctor_Umbra_OcclusionBuffer(char* first, char* second)
{
    char* b;
    if (!second) {
        b = 0;
    } else {
        b = reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(second) + 0xF) & ~static_cast<uintptr_t>(0xF));
    }
    char* a = first ? reinterpret_cast<char*>((reinterpret_cast<uintptr_t>(first) + 0xF) & ~static_cast<uintptr_t>(0xF)) : 0;
    Umbra_ImpOcclusionBuffer_operator_assign(a, b);
    return first;
}
}   // namespace ns_Umbra_OcclusionBuffer_ctor_Umbra_OcclusionBuffer

// @f4 0x1428a7fc0
namespace ns_Umbra_OcclusionBuffer_ctor_void {
namespace Umbra
{
class ImpOcclusionBuffer;
void Umbra_ImpOcclusionBuffer_ctor(ImpOcclusionBuffer* imp);

class ImpOcclusionBuffer
{
public:
    ImpOcclusionBuffer()
    {
        Umbra_ImpOcclusionBuffer_ctor(this);
    }
};

class OcclusionBuffer
{
public:
    OcclusionBuffer();

private:
    unsigned char m_mem[0x1d0];
};

// src: PDB 1.10.155 0x1428a7fc0 (Umbra::OcclusionBuffer::OcclusionBuffer)
OcclusionBuffer::OcclusionBuffer()
{
    void* mem = this ? (void*)(((uintptr_t)this + 15) & ~(uintptr_t)15) : 0;
    new (mem) ImpOcclusionBuffer;
}
}
}   // namespace ns_Umbra_OcclusionBuffer_ctor_void

// @f4 0x1428abff0
namespace ns_Umbra_OcclusionBuffer_combine {
namespace Umbra
{
class ImpOcclusionBuffer;
void Umbra_ImpOcclusionBuffer_combine(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);
ImpOcclusionBuffer& Umbra_ImpOcclusionBuffer_operator_assign(ImpOcclusionBuffer* self, const ImpOcclusionBuffer& other);

class ImpOcclusionBuffer
{
public:
    void combine(const ImpOcclusionBuffer& other)
    {
        if (!other.m_valid)
            return;
        if (!m_valid)
            Umbra_ImpOcclusionBuffer_operator_assign(this, other);
        else
            Umbra_ImpOcclusionBuffer_combine(this, other);
    }

private:
    unsigned char m_data[0x598];
    bool m_valid;
};

class OcclusionBuffer
{
public:
    void combine(const OcclusionBuffer& other);

private:
    ImpOcclusionBuffer* getImp() const
    {
        return !this ? 0 : (ImpOcclusionBuffer*)(((uintptr_t)this + 15) & ~(uintptr_t)15);
    }

    unsigned char m_mem[0x5b0];
};

// src: PDB 1.10.155 0x1428abff0 (Umbra::OcclusionBuffer::combine)
void OcclusionBuffer::combine(const OcclusionBuffer& other)
{
    ImpOcclusionBuffer* imp = getImp();
    imp->combine(*other.getImp());
}
}
}   // namespace ns_Umbra_OcclusionBuffer_combine

// @f4 0x1428aefb0
namespace ns_Umbra_OcclusionBuffer_getWidth {
int Umbra_OcclusionBuffer_getWidth(void* self) { return 64; }
}   // namespace ns_Umbra_OcclusionBuffer_getWidth
