// Functions of Umbra/GateStateVector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cmath>
#include <cstdint>
#include "NiPoint3.h"

// @f4 0x1428b8950
namespace ns_Umbra_GateStateVector_setState {
namespace Umbra
{
class GateStateVector
{
 public:
    void setState(int index, bool open);

 private:
    static void setBit(unsigned int* bits, int index)
    {
        bits[index >> 5] |= 1 << (index & 31);
    }

    static void clearBit(unsigned int* bits, int index)
    {
        bits[index >> 5] &= ~(1 << (index & 31));
    }

    unsigned int* m_bits;
};

// src: PDB 1.10.155 0x1428b8950 (Umbra::GateStateVector::setState)
void GateStateVector::setState(int index, bool open)
{
    if (open)
        setBit(m_bits, index);
    else
        clearBit(m_bits, index);
}
}
}   // namespace ns_Umbra_GateStateVector_setState
