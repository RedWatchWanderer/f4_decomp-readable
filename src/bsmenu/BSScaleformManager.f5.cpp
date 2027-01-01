// Functions of bsmenu/BSScaleformManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b155a0  bsmenu/BSScaleformManager.cpp:42
// src: PC_PDB_2019 0x142b155a0: fDebugFontSize. One definition, two functions: its dynamic initializer 0x142b155a0 and its atexit
// destructor 0x142c01260.
SettingT<INISettingCollection> fDebugFontSize("fDebugFontSize:Interface", 13.0f);

// @f4 0x142b15610  bsmenu/BSScaleformManager.cpp:61
namespace ns_init_fSafeZoneX {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneX();
extern "C" uint8_t fSafeZoneX[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneX'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneX);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneX);
}
}   // namespace ns_init_fSafeZoneX

// @f4 0x142b15680  bsmenu/BSScaleformManager.cpp:65
namespace ns_init_fSafeZoneXWide16x10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneXWide16x10();
extern "C" uint8_t fSafeZoneXWide16x10[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneXWide16x10'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneXWide16x10);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneXWide16x10);
}
}   // namespace ns_init_fSafeZoneXWide16x10

// @f4 0x142b156f0  bsmenu/BSScaleformManager.cpp:63
namespace ns_init_fSafeZoneXWide {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneXWide();
extern "C" uint8_t fSafeZoneXWide[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneXWide'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneXWide);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneXWide);
}
}   // namespace ns_init_fSafeZoneXWide

// @f4 0x142b15760  bsmenu/BSScaleformManager.cpp:62
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneY();
extern "C" uint8_t fSafeZoneY[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneY'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneY);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneY);
}

// @f4 0x142b157d0  bsmenu/BSScaleformManager.cpp:66
namespace ns_init_fSafeZoneYWide16x10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneYWide16x10();
extern "C" uint8_t fSafeZoneYWide16x10[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneYWide16x10'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneYWide16x10);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneYWide16x10);
}
}   // namespace ns_init_fSafeZoneYWide16x10

// @f4 0x142b15840  bsmenu/BSScaleformManager.cpp:64
namespace ns_init_fSafeZoneYWide {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_fSafeZoneYWide();
extern "C" uint8_t fSafeZoneYWide[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// Original: dynamic initializer for '(anonymous namespace)::fSafeZoneYWide'. src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((INISettingCollection *)SettingT_INISettingCollection_pCollection)->Add((Setting *)&fSafeZoneYWide);
    etMemContextS = prev;
    atexit_atonexit(atexit_fSafeZoneYWide);
}
}   // namespace ns_init_fSafeZoneYWide
