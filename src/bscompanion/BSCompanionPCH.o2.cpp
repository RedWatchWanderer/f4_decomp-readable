// Functions of bscompanion/BSCompanionPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <string.h>
#include <windows.h>

// @f4 0x142aec850
extern float DEG_1_BSCompanionPCH;
extern float DEG_10_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSCompanionPCH()
{
    DEG_10_BSCompanionPCH = DEG_1_BSCompanionPCH * 10.0f;
}

// @f4 0x142aec870
extern float DEG_1_BSCompanionPCH;
extern float DEG_120_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSCompanionPCH()
{
    DEG_120_BSCompanionPCH = DEG_1_BSCompanionPCH * 120.0f;
}

// @f4 0x142aec890
extern float DEG_1_BSCompanionPCH;
extern float DEG_135_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSCompanionPCH()
{
    DEG_135_BSCompanionPCH = DEG_1_BSCompanionPCH * 135.0f;
}

// @f4 0x142aec8b0
extern float DEG_1_BSCompanionPCH;
extern float DEG_150_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSCompanionPCH()
{
    DEG_150_BSCompanionPCH = DEG_1_BSCompanionPCH * 150.0f;
}

// @f4 0x142aec8d0
extern float DEG_1_BSCompanionPCH;
extern float DEG_15_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSCompanionPCH()
{
    DEG_15_BSCompanionPCH = DEG_1_BSCompanionPCH * 15.0f;
}

// @f4 0x142aec8f0
// init_DEG_180_BSCompanionPCH: static initialiser: DEG_180_BSCompanionPCH = DEG_1_BSCompanionPCH * 180.

extern float DEG_180_BSCompanionPCH;
extern float DEG_1_BSCompanionPCH;

void init_DEG_180_BSCompanionPCH()
{
    DEG_180_BSCompanionPCH = DEG_1_BSCompanionPCH * 180.0f;
}

// @f4 0x142aec910
extern float DEG_TO_RAD_BSCompanionPCH;
extern float DEG_1_BSCompanionPCH;

void init_DEG_1_BSCompanionPCH()
{
    DEG_1_BSCompanionPCH = DEG_TO_RAD_BSCompanionPCH;
}

// @f4 0x142aec930
extern float DEG_1_BSCompanionPCH;
extern float DEG_270_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSCompanionPCH()
{
    DEG_270_BSCompanionPCH = DEG_1_BSCompanionPCH * 270.0f;
}

// @f4 0x142aec950
extern float DEG_1_BSCompanionPCH;
extern float DEG_30_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSCompanionPCH()
{
    DEG_30_BSCompanionPCH = DEG_1_BSCompanionPCH * 30.0f;
}

// @f4 0x142aec970
extern float DEG_1_BSCompanionPCH;
extern float DEG_360_BSCompanionPCH;

// Static initializer: converts the turns setting into degrees.
void init_DEG_360_BSCompanionPCH()
{
    DEG_360_BSCompanionPCH = DEG_1_BSCompanionPCH * 360.0f;
}

// @f4 0x142aec990
extern float DEG_1_BSCompanionPCH;
extern float DEG_45_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSCompanionPCH()
{
    DEG_45_BSCompanionPCH = DEG_1_BSCompanionPCH * 45.0f;
}

// @f4 0x142aec9b0
extern float DEG_1_BSCompanionPCH;
extern float DEG_5_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSCompanionPCH()
{
    DEG_5_BSCompanionPCH = DEG_1_BSCompanionPCH * 5.0f;
}

// @f4 0x142aec9d0
extern float DEG_1_BSCompanionPCH;
extern float DEG_60_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSCompanionPCH()
{
    DEG_60_BSCompanionPCH = DEG_1_BSCompanionPCH * 60.0f;
}

// @f4 0x142aec9f0
extern float DEG_1_BSCompanionPCH;
extern float DEG_75_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSCompanionPCH()
{
    DEG_75_BSCompanionPCH = DEG_1_BSCompanionPCH * 75.0f;
}

// @f4 0x142aeca10
extern float DEG_1_BSCompanionPCH;
extern float DEG_90_BSCompanionPCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSCompanionPCH()
{
    DEG_90_BSCompanionPCH = DEG_1_BSCompanionPCH * 90.0f;
}
