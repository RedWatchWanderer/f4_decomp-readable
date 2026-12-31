// Functions of lib/libpng-1.5.13/png in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14245a380
extern const double real_41dfffffffc00000;  // 2147483647.0

double floor_2(double);

// Rounded integer reciprocal of val, 0 when it does not fit in an int.
// src: PDB 1.10.155
int png_reciprocal(int val)
{
    double recip = floor_2(1.0e10 / (double)val + 0.5);

    if (real_41dfffffffc00000 < recip || recip < -2147483648.0)
        return 0;

    return (int)recip;
}
