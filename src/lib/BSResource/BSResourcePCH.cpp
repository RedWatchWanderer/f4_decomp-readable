// Functions of lib/BSResource/BSResourcePCH in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee6b0
namespace ns_init_DEG_10_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_10_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_10_BSResourcePCH()
{
    DEG_10_BSResourcePCH = DEG_1_BSResourcePCH * 10.0f;
}
}   // namespace ns_init_DEG_10_BSResourcePCH

// @f4 0x142aee6d0
namespace ns_init_DEG_120_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_120_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_120_BSResourcePCH()
{
    DEG_120_BSResourcePCH = DEG_1_BSResourcePCH * 120.0f;
}
}   // namespace ns_init_DEG_120_BSResourcePCH

// @f4 0x142aee6f0
namespace ns_init_DEG_135_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_135_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_135_BSResourcePCH()
{
    DEG_135_BSResourcePCH = DEG_1_BSResourcePCH * 135.0f;
}
}   // namespace ns_init_DEG_135_BSResourcePCH

// @f4 0x142aee710
namespace ns_init_DEG_150_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_150_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_150_BSResourcePCH()
{
    DEG_150_BSResourcePCH = DEG_1_BSResourcePCH * 150.0f;
}
}   // namespace ns_init_DEG_150_BSResourcePCH

// @f4 0x142aee730
namespace ns_init_DEG_15_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_15_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_15_BSResourcePCH()
{
    DEG_15_BSResourcePCH = DEG_1_BSResourcePCH * 15.0f;
}
}   // namespace ns_init_DEG_15_BSResourcePCH

// @f4 0x142aee750
namespace ns_init_DEG_180_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_180_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_180_BSResourcePCH()
{
    DEG_180_BSResourcePCH = DEG_1_BSResourcePCH * 180.0f;
}
}   // namespace ns_init_DEG_180_BSResourcePCH

// @f4 0x142aee770
namespace ns_init_DEG_1_BSResourcePCH {
extern float DEG_TO_RAD_BSResourcePCH;
extern float DEG_1_BSResourcePCH;

void init_DEG_1_BSResourcePCH()
{
    DEG_1_BSResourcePCH = DEG_TO_RAD_BSResourcePCH;
}
}   // namespace ns_init_DEG_1_BSResourcePCH

// @f4 0x142aee790
namespace ns_init_DEG_270_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_270_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_270_BSResourcePCH()
{
    DEG_270_BSResourcePCH = DEG_1_BSResourcePCH * 270.0f;
}
}   // namespace ns_init_DEG_270_BSResourcePCH

// @f4 0x142aee7b0
namespace ns_init_DEG_30_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_30_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_30_BSResourcePCH()
{
    DEG_30_BSResourcePCH = DEG_1_BSResourcePCH * 30.0f;
}
}   // namespace ns_init_DEG_30_BSResourcePCH

// @f4 0x142aee7d0
namespace ns_init_DEG_360_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_360_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_360_BSResourcePCH()
{
    DEG_360_BSResourcePCH = DEG_1_BSResourcePCH * 360.0f;
}
}   // namespace ns_init_DEG_360_BSResourcePCH

// @f4 0x142aee7f0
namespace ns_init_DEG_45_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_45_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_45_BSResourcePCH()
{
    DEG_45_BSResourcePCH = DEG_1_BSResourcePCH * 45.0f;
}
}   // namespace ns_init_DEG_45_BSResourcePCH

// @f4 0x142aee810
namespace ns_init_DEG_5_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_5_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_5_BSResourcePCH()
{
    DEG_5_BSResourcePCH = DEG_1_BSResourcePCH * 5.0f;
}
}   // namespace ns_init_DEG_5_BSResourcePCH

// @f4 0x142aee830
namespace ns_init_DEG_60_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_60_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_60_BSResourcePCH()
{
    DEG_60_BSResourcePCH = DEG_1_BSResourcePCH * 60.0f;
}
}   // namespace ns_init_DEG_60_BSResourcePCH

// @f4 0x142aee850
namespace ns_init_DEG_75_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_75_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_75_BSResourcePCH()
{
    DEG_75_BSResourcePCH = DEG_1_BSResourcePCH * 75.0f;
}
}   // namespace ns_init_DEG_75_BSResourcePCH

// @f4 0x142aee870
namespace ns_init_DEG_90_BSResourcePCH {
extern float DEG_1_BSResourcePCH;
extern float DEG_90_BSResourcePCH;

// Derives one global setting from another at startup.
void init_DEG_90_BSResourcePCH()
{
    DEG_90_BSResourcePCH = DEG_1_BSResourcePCH * 90.0f;
}
}   // namespace ns_init_DEG_90_BSResourcePCH
