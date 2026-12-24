// Functions of bsmain/BSProceduralGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142af4e20
namespace ns_init_fBendableSplineSagPct {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fBendableSplineSagPct();
extern "C" uint8_t fBendableSplineSagPct_2[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &fBendableSplineSagPct_2);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_fBendableSplineSagPct);
}
}   // namespace ns_init_fBendableSplineSagPct

// @f4 0x142af4e90
namespace ns_init_BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct();
extern "C" uint8_t BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct);
}
}   // namespace ns_init_BSProceduralGeometry_BendableSpline_fBendableSplineSegmentLengthPct
