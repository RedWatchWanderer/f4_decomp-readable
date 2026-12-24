// Functions of bshavok/BSHavok in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x142af85e0
namespace ns_init_HavokThreadMemorySink_HavokThreadMemoryMap {
void atexit_HavokThreadMemorySink_HavokThreadMemoryMap();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_HavokThreadMemorySink_HavokThreadMemoryMap()
{
    atexit_atonexit(atexit_HavokThreadMemorySink_HavokThreadMemoryMap);
}
}   // namespace ns_init_HavokThreadMemorySink_HavokThreadMemoryMap

// @f4 0x142af85f0
namespace ns_init_HavokThreadMemorySink_MapLock {
void atexit_HavokThreadMemorySink_MapLock();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_HavokThreadMemorySink_MapLock()
{
    atexit_atonexit(atexit_HavokThreadMemorySink_MapLock);
}
}   // namespace ns_init_HavokThreadMemorySink_MapLock

// @f4 0x142af8600
namespace ns_init_HavokStackThreadNameSC {
class BSFixedString;

extern BSFixedString HavokStackThreadNameSC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_HavokStackThreadNameSC();

// src: The initializer's string literal supplies the name.
void InitializeBSThreadFixedString()
{
    BSFixedString_ctor_char(&HavokStackThreadNameSC, "BSThread");
    atexit_atonexit(atexit_HavokStackThreadNameSC);
}
}   // namespace ns_init_HavokStackThreadNameSC

// @f4 0x142af8630
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSHavok {
extern float real_3f800000;
extern float fHk2BSScaleSC_BSHavok;
extern float fBS2HkScaleSC_BSHavok;

void init_bhkConvert_fBS2HkScaleSC_BSHavok()
{
    fBS2HkScaleSC_BSHavok = real_3f800000 / fHk2BSScaleSC_BSHavok;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSHavok

// @f4 0x142af8650
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSHavok {
extern float fBS2HkScaleSC_BSHavok;
extern float vBS2HkScaleSC_BSHavok;
extern float vBS2HkScaleSC_m128_f32_1_BSHavok;
extern float vBS2HkScaleSC_m128_f32_2_BSHavok;

void init_bhkConvert_vBS2HkScaleSC_BSHavok()
{
	vBS2HkScaleSC_BSHavok = fBS2HkScaleSC_BSHavok;
	vBS2HkScaleSC_m128_f32_1_BSHavok = fBS2HkScaleSC_BSHavok;
	vBS2HkScaleSC_m128_f32_2_BSHavok = fBS2HkScaleSC_BSHavok;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSHavok
