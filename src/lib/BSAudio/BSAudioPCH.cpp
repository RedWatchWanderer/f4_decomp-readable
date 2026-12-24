// Functions of lib/BSAudio/BSAudioPCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <new>
#include <math.h>
#include <string.h>

// @f4 0x142aebb60
namespace ns_init_DEG_10_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_10_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSAudioPCH()
{
    DEG_10_BSAudioPCH = DEG_1_BSAudioPCH * 10.0f;
}
}   // namespace ns_init_DEG_10_BSAudioPCH

// @f4 0x142aebb80
namespace ns_init_DEG_120_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_120_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSAudioPCH()
{
    DEG_120_BSAudioPCH = DEG_1_BSAudioPCH * 120.0f;
}
}   // namespace ns_init_DEG_120_BSAudioPCH

// @f4 0x142aebba0
namespace ns_init_DEG_135_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_135_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSAudioPCH()
{
    DEG_135_BSAudioPCH = DEG_1_BSAudioPCH * 135.0f;
}
}   // namespace ns_init_DEG_135_BSAudioPCH

// @f4 0x142aebbc0
namespace ns_init_DEG_150_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_150_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSAudioPCH()
{
    DEG_150_BSAudioPCH = DEG_1_BSAudioPCH * 150.0f;
}
}   // namespace ns_init_DEG_150_BSAudioPCH

// @f4 0x142aebbe0
namespace ns_init_DEG_15_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_15_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSAudioPCH()
{
    DEG_15_BSAudioPCH = DEG_1_BSAudioPCH * 15.0f;
}
}   // namespace ns_init_DEG_15_BSAudioPCH

// @f4 0x142aebc00
namespace ns_init_DEG_180_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_180_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSAudioPCH()
{
    DEG_180_BSAudioPCH = DEG_1_BSAudioPCH * 180.0f;
}
}   // namespace ns_init_DEG_180_BSAudioPCH

// @f4 0x142aebc20
namespace ns_init_DEG_1_BSAudioPCH {
extern float DEG_TO_RAD_BSAudioPCH;
extern float DEG_1_BSAudioPCH;

void init_DEG_1_BSAudioPCH()
{
    DEG_1_BSAudioPCH = DEG_TO_RAD_BSAudioPCH;
}
}   // namespace ns_init_DEG_1_BSAudioPCH

// @f4 0x142aebc40
namespace ns_init_DEG_270_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_270_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSAudioPCH()
{
    DEG_270_BSAudioPCH = DEG_1_BSAudioPCH * 270.0f;
}
}   // namespace ns_init_DEG_270_BSAudioPCH

// @f4 0x142aebc60
namespace ns_init_DEG_30_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_30_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSAudioPCH()
{
    DEG_30_BSAudioPCH = DEG_1_BSAudioPCH * 30.0f;
}
}   // namespace ns_init_DEG_30_BSAudioPCH

// @f4 0x142aebc80
namespace ns_init_DEG_360_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_360_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSAudioPCH()
{
    DEG_360_BSAudioPCH = DEG_1_BSAudioPCH * 360.0f;
}
}   // namespace ns_init_DEG_360_BSAudioPCH

// @f4 0x142aebca0
namespace ns_init_DEG_45_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_45_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSAudioPCH()
{
    DEG_45_BSAudioPCH = DEG_1_BSAudioPCH * 45.0f;
}
}   // namespace ns_init_DEG_45_BSAudioPCH

// @f4 0x142aebcc0
namespace ns_init_DEG_5_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_5_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSAudioPCH()
{
    DEG_5_BSAudioPCH = DEG_1_BSAudioPCH * 5.0f;
}
}   // namespace ns_init_DEG_5_BSAudioPCH

// @f4 0x142aebce0
namespace ns_init_DEG_60_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_60_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSAudioPCH()
{
    DEG_60_BSAudioPCH = DEG_1_BSAudioPCH * 60.0f;
}
}   // namespace ns_init_DEG_60_BSAudioPCH

// @f4 0x142aebd00
namespace ns_init_DEG_75_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_75_BSAudioPCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSAudioPCH()
{
    DEG_75_BSAudioPCH = DEG_1_BSAudioPCH * 75.0f;
}
}   // namespace ns_init_DEG_75_BSAudioPCH

// @f4 0x142aebd20
namespace ns_init_DEG_90_BSAudioPCH {
extern float DEG_1_BSAudioPCH;
extern float DEG_90_BSAudioPCH;

void init_DEG_90_BSAudioPCH() {
    DEG_90_BSAudioPCH = DEG_1_BSAudioPCH * 90.0f;
}
}   // namespace ns_init_DEG_90_BSAudioPCH
