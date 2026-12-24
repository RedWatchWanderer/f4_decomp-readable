// Functions of Havok/common/base/algorithm/collide/1axissweep/hk1AxisSweep in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1419842a0
namespace ns_hk1AxisSweep_AabbInt_set {
extern __m128i simdSignBit;
extern __m128i simdOne_hk1AxisSweep;

void hk1AxisSweep_AabbInt_set(__m128i* out, const __m128i* in, uint32_t value)
{
    __m128i lo = _mm_load_si128(in);
    __m128i hi = _mm_load_si128(in + 1);

    __m128i signLo = _mm_srai_epi32(lo, 31);
    __m128i signHi = _mm_srai_epi32(hi, 31);

    signLo = _mm_or_si128(signLo, simdSignBit);
    signHi = _mm_or_si128(signHi, simdSignBit);

    lo = _mm_xor_si128(signLo, lo);
    hi = _mm_xor_si128(signHi, hi);

    lo = _mm_srli_epi32(lo, 1);
    hi = _mm_srli_epi32(hi, 1);

    hi = _mm_add_epi32(hi, simdOne_hk1AxisSweep);

    lo = _mm_insert_epi16(lo, (int)value, 6);
    value >>= 16;
    lo = _mm_insert_epi16(lo, (int)value, 7);

    _mm_store_si128(out, lo);
    _mm_store_si128(out + 1, hi);
}
}   // namespace ns_hk1AxisSweep_AabbInt_set

// @f4 0x141984bb0
namespace ns_hk1AxisSweep_collide_hk1AxisSweep_AabbInt_int_hkKeyPair_int_hkPadSpu_int {
int64_t hk1AxisSweep_collide(int64_t argument1,int argument2,int *argument3,int argument4,int *argument5)
{
  uint32_t *value1;
  int *value2;
  uint32_t value3;
  int value4;
  int value5;
  int value6;
  int value7;
  int *value8;
  int *value9;
  uint32_t value10;
  int *value11;
  uint32_t value12;
  uint32_t value13;
  uint32_t value14;

  argument2 = argument2 + -1;
  value2 = argument3 + (int64_t)argument4 * 2;
  *argument5 = 0;
  value8 = argument3;
  if (0 < argument2) {
    value9 = (int *)(argument1 + 0x18);
    do {
      value3 = value9[-2];
      if ((uint32_t)value9[2] <= value3) {
        value11 = value9 + 0xb;
        do {
          value4 = *value9;
          value5 = value9[-1];
          value7 = value9[-5];
          value6 = value9[-4];
          value10 = (value5 - value11[-8] | value4 - value11[-7] | value11[-3] - value6 |
                    value11[-4] - value7) & 0x80000000;
          value13 = (value4 - value11[1] | value11[5] - value6 | value11[4] - value7 | value5 - *value11)
                    & 0x80000000;
          value12 = (value5 - value11[8] | value4 - value11[9] | value11[0xd] - value6 |
                     value11[0xc] - value7) & 0x80000000;
          value14 = (value5 - value11[0x10] | value4 - value11[0x11] | value11[0x15] - value6 |
                     value11[0x14] - value7) & 0x80000000;
          if ((value10 & value14 & value12 & value13) == 0) {
            if (value10 == 0) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[-6];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value13 == 0) && ((uint32_t)value11[-1] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[2];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value12 == 0) && ((uint32_t)value11[7] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[10];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
            if ((value14 == 0) && ((uint32_t)value11[0xf] <= value3)) {
              if (value8 < value2) {
                *value8 = value9[-3];
                value8[1] = value11[0x12];
                value8 = value8 + 2;
              }
              else {
                *argument5 = *argument5 + 1;
              }
            }
          }
          value11 = value11 + 0x20;
          value1 = (uint32_t *)(value11 - 9);
        } while (*value1 <= value3);
      }
      argument2 = argument2 + -1;
      value9 = value9 + 8;
    } while (0 < argument2);
  }
  return ((int64_t)value8 - (int64_t)argument3) >> 3;
}
}   // namespace ns_hk1AxisSweep_collide_hk1AxisSweep_AabbInt_int_hkKeyPair_int_hkPadSpu_int
