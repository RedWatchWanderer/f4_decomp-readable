// Functions of lib/BSAnimation/BSAnimationPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1540
extern float DEG_1_BSAnimationPCH;
extern float DEG_10_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSAnimationPCH()
{
    DEG_10_BSAnimationPCH = DEG_1_BSAnimationPCH * 10.0f;
}

// @f4 0x142ae1560
extern float DEG_1_BSAnimationPCH;
extern float DEG_120_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSAnimationPCH()
{
    DEG_120_BSAnimationPCH = DEG_1_BSAnimationPCH * 120.0f;
}

// @f4 0x142ae1580
extern float DEG_1_BSAnimationPCH;
extern float DEG_135_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSAnimationPCH()
{
    DEG_135_BSAnimationPCH = DEG_1_BSAnimationPCH * 135.0f;
}

// @f4 0x142ae15a0
extern float DEG_1_BSAnimationPCH;
extern float DEG_150_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSAnimationPCH()
{
    DEG_150_BSAnimationPCH = DEG_1_BSAnimationPCH * 150.0f;
}

// @f4 0x142ae15c0
extern float DEG_1_BSAnimationPCH;
extern float DEG_15_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSAnimationPCH()
{
    DEG_15_BSAnimationPCH = DEG_1_BSAnimationPCH * 15.0f;
}

// @f4 0x142ae15e0
extern float DEG_1_BSAnimationPCH;
extern float DEG_180_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSAnimationPCH()
{
    DEG_180_BSAnimationPCH = DEG_1_BSAnimationPCH * 180.0f;
}

// @f4 0x142ae1600
extern float DEG_TO_RAD_BSAnimationPCH;
extern float DEG_1_BSAnimationPCH;

void init_DEG_1_BSAnimationPCH()
{
    DEG_1_BSAnimationPCH = DEG_TO_RAD_BSAnimationPCH;
}

// @f4 0x142ae1620
extern float DEG_1_BSAnimationPCH;
extern float DEG_270_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSAnimationPCH()
{
    DEG_270_BSAnimationPCH = DEG_1_BSAnimationPCH * 270.0f;
}

// @f4 0x142ae1640
extern float DEG_1_BSAnimationPCH;
extern float DEG_30_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSAnimationPCH()
{
    DEG_30_BSAnimationPCH = DEG_1_BSAnimationPCH * 30.0f;
}

// @f4 0x142ae1660
extern float DEG_1_BSAnimationPCH;
extern float DEG_360_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSAnimationPCH()
{
    DEG_360_BSAnimationPCH = DEG_1_BSAnimationPCH * 360.0f;
}

// @f4 0x142ae1680
extern float DEG_1_BSAnimationPCH;
extern float DEG_45_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSAnimationPCH()
{
    DEG_45_BSAnimationPCH = DEG_1_BSAnimationPCH * 45.0f;
}

// @f4 0x142ae16a0
extern float DEG_1_BSAnimationPCH;
extern float DEG_5_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSAnimationPCH()
{
    DEG_5_BSAnimationPCH = DEG_1_BSAnimationPCH * 5.0f;
}

// @f4 0x142ae16c0
extern float DEG_1_BSAnimationPCH;
extern float DEG_60_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSAnimationPCH()
{
    DEG_60_BSAnimationPCH = DEG_1_BSAnimationPCH * 60.0f;
}

// @f4 0x142ae16e0
extern float DEG_1_BSAnimationPCH;
extern float DEG_75_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSAnimationPCH()
{
    DEG_75_BSAnimationPCH = DEG_1_BSAnimationPCH * 75.0f;
}

// @f4 0x142ae1700
extern float DEG_1_BSAnimationPCH;
extern float DEG_90_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSAnimationPCH()
{
    DEG_90_BSAnimationPCH = DEG_1_BSAnimationPCH * 90.0f;
}

// @f4 0x142ae1770
extern float fHk2BSScaleSC_BSAnimationPCH;
extern float fBS2HkScaleSC_BSAnimationPCH;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSAnimationPCH()
{
    fBS2HkScaleSC_BSAnimationPCH = 1.0f / fHk2BSScaleSC_BSAnimationPCH;
}

// @f4 0x142ae1790
extern float fBS2HkScaleSC_BSAnimationPCH;
extern float vBS2HkScaleSC_BSAnimationPCH;
extern float vBS2HkScaleSC_m128_f32_1_BSAnimationPCH;
extern float vBS2HkScaleSC_m128_f32_2_BSAnimationPCH;

void init_bhkConvert_vBS2HkScaleSC_BSAnimationPCH()
{
	vBS2HkScaleSC_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
	vBS2HkScaleSC_m128_f32_1_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
	vBS2HkScaleSC_m128_f32_2_BSAnimationPCH = fBS2HkScaleSC_BSAnimationPCH;
}

// @f4 0x142ae17c0
extern float fHk2BSScaleSC_BSAnimationPCH;
extern float vHk2BSScaleSC_BSAnimationPCH;
extern float vHk2BSScaleSC_m128_f32_1_BSAnimationPCH;
extern float vHk2BSScaleSC_m128_f32_2_BSAnimationPCH;

void init_bhkConvert_vHk2BSScaleSC_BSAnimationPCH()
{
	vHk2BSScaleSC_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
	vHk2BSScaleSC_m128_f32_1_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
	vHk2BSScaleSC_m128_f32_2_BSAnimationPCH = fHk2BSScaleSC_BSAnimationPCH;
}
