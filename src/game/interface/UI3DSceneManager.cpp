// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142acf500
namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorB {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DiffuseColorB;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBookLight2DiffuseColorB_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_UI3DSceneManager_fBookLight2DiffuseColorB()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&UI3DSceneManager_fBookLight2DiffuseColorB);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fBookLight2DiffuseColorB_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorB

// @f4 0x142acf570
namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorG {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLight2DiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorG[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorG);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLight2DiffuseColorG);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorG

// @f4 0x142acf5e0
namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorR {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLight2DiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLight2DiffuseColorR[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLight2DiffuseColorR);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLight2DiffuseColorR);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2DiffuseColorR

// @f4 0x142acf650
namespace ns_init_UI3DSceneManager_fBookLight2DimmerValue {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2DimmerValue;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBookLight2DimmerValue_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_UI3DSceneManager_fBookLight2DimmerValue()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&UI3DSceneManager_fBookLight2DimmerValue);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fBookLight2DimmerValue_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2DimmerValue

// @f4 0x142acf6c0
namespace ns_init_UI3DSceneManager_fBookLight2Radius {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLight2Radius();
extern "C" uint8_t UI3DSceneManager_fBookLight2Radius[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLight2Radius);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLight2Radius);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2Radius

// @f4 0x142acf730
namespace ns_init_UI3DSceneManager_fBookLight2X {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2X;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBookLight2X_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_UI3DSceneManager_fBookLight2X()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&UI3DSceneManager_fBookLight2X);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fBookLight2X_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2X

// @f4 0x142acf7a0
namespace ns_init_UI3DSceneManager_fBookLight2Y {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLight2Y();
extern "C" uint8_t UI3DSceneManager_fBookLight2Y[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLight2Y);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLight2Y);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2Y

// @f4 0x142acf810
namespace ns_init_UI3DSceneManager_fBookLight2Z {
extern __declspec(thread) int32_t etMemContextS_2;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_INISettingCollection_pCollection;
extern uint8_t UI3DSceneManager_fBookLight2Z;

void SettingT_INISettingCollection_InitCollection();
void DestroyINISetting_fBookLight2Z_Interface();  // src: symbol name
int atexit_atonexit(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_UI3DSceneManager_fBookLight2Z()
{
	int32_t saved = etMemContextS_2;
	etMemContextS_2 = 99;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Register(&UI3DSceneManager_fBookLight2Z);
	etMemContextS_2 = saved;
	return atexit_atonexit(DestroyINISetting_fBookLight2Z_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLight2Z

// @f4 0x142acf8f0
namespace ns_init_UI3DSceneManager_fBookLightDiffuseColorG {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLightDiffuseColorG();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorG[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLightDiffuseColorG);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLightDiffuseColorG);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightDiffuseColorG

// @f4 0x142acf960
namespace ns_init_UI3DSceneManager_fBookLightDiffuseColorR {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" int atexit_atonexit(void (*fn)());
extern "C" void __cdecl atexit_UI3DSceneManager_fBookLightDiffuseColorR();
extern "C" uint8_t UI3DSceneManager_fBookLightDiffuseColorR[];
extern "C" void** SettingT_INISettingCollection_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting() {
    uint32_t prev = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_INISettingCollection_pCollection[0])[1])(SettingT_INISettingCollection_pCollection, &UI3DSceneManager_fBookLightDiffuseColorR);
    etMemContextS_2 = prev;
    atexit_atonexit(atexit_UI3DSceneManager_fBookLightDiffuseColorR);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightDiffuseColorR

// @f4 0x142acfc00
namespace ns_init_fBackgroundScreenLight2DiffuseColorB {
// src: PC_PDB_2019 0x142acfc00: fBackgroundScreenLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acfc00 and its atexit
// destructor 0x142bf5bc0.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorB("fBackgroundScreenLight2DiffuseColorB:Interface", 0.8f);
}   // namespace ns_init_fBackgroundScreenLight2DiffuseColorB

// @f4 0x142acfc70
namespace ns_init_fBackgroundScreenLight2DiffuseColorG {
// src: PC_PDB_2019 0x142acfc70: fBackgroundScreenLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfc70 and its atexit
// destructor 0x142bf5c00.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorG("fBackgroundScreenLight2DiffuseColorG:Interface", 0.81f);
}   // namespace ns_init_fBackgroundScreenLight2DiffuseColorG

// @f4 0x142acfce0
namespace ns_init_fBackgroundScreenLight2DiffuseColorR {
// src: PC_PDB_2019 0x142acfce0: fBackgroundScreenLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acfce0 and its atexit
// destructor 0x142bf5c40.
SettingT<INISettingCollection> fBackgroundScreenLight2DiffuseColorR("fBackgroundScreenLight2DiffuseColorR:Interface", 0.7f);
}   // namespace ns_init_fBackgroundScreenLight2DiffuseColorR

// @f4 0x142acfd50
namespace ns_init_fBackgroundScreenLight2DimmerValue {
// src: PC_PDB_2019 0x142acfd50: fBackgroundScreenLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acfd50 and its atexit
// destructor 0x142bf5c80.
SettingT<INISettingCollection> fBackgroundScreenLight2DimmerValue("fBackgroundScreenLight2DimmerValue:Interface", 3.0f);
}   // namespace ns_init_fBackgroundScreenLight2DimmerValue

// @f4 0x142acfdc0
namespace ns_init_fBackgroundScreenLight2Radius {
// src: PC_PDB_2019 0x142acfdc0: fBackgroundScreenLight2Radius. One definition, two functions: its dynamic initializer 0x142acfdc0 and its atexit
// destructor 0x142bf5cc0.
SettingT<INISettingCollection> fBackgroundScreenLight2Radius("fBackgroundScreenLight2Radius:Interface", 1024.0f);
}   // namespace ns_init_fBackgroundScreenLight2Radius

// @f4 0x142acfe30
namespace ns_init_fBackgroundScreenLight2X {
// src: PC_PDB_2019 0x142acfe30: fBackgroundScreenLight2X. One definition, two functions: its dynamic initializer 0x142acfe30 and its atexit
// destructor 0x142bf5d00.
SettingT<INISettingCollection> fBackgroundScreenLight2X("fBackgroundScreenLight2X:Interface", 160.0f);
}   // namespace ns_init_fBackgroundScreenLight2X

// @f4 0x142acfea0
namespace ns_init_fBackgroundScreenLight2Y {
// src: PC_PDB_2019 0x142acfea0: fBackgroundScreenLight2Y. One definition, two functions: its dynamic initializer 0x142acfea0 and its atexit
// destructor 0x142bf5d40.
SettingT<INISettingCollection> fBackgroundScreenLight2Y("fBackgroundScreenLight2Y:Interface", 96.0f);
}   // namespace ns_init_fBackgroundScreenLight2Y

// @f4 0x142acff10
namespace ns_init_fBackgroundScreenLight2Z {
// src: PC_PDB_2019 0x142acff10: fBackgroundScreenLight2Z. One definition, two functions: its dynamic initializer 0x142acff10 and its atexit
// destructor 0x142bf5d80.
SettingT<INISettingCollection> fBackgroundScreenLight2Z("fBackgroundScreenLight2Z:Interface", 160.0f);
}   // namespace ns_init_fBackgroundScreenLight2Z

// @f4 0x142acff80
namespace ns_init_fBackgroundScreenLight3DiffuseColorB {
// src: PC_PDB_2019 0x142acff80: fBackgroundScreenLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acff80 and its atexit
// destructor 0x142bf5dc0.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorB("fBackgroundScreenLight3DiffuseColorB:Interface", 1.0f);
}   // namespace ns_init_fBackgroundScreenLight3DiffuseColorB

// @f4 0x142acfff0
namespace ns_init_fBackgroundScreenLight3DiffuseColorG {
// src: PC_PDB_2019 0x142acfff0: fBackgroundScreenLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acfff0 and its atexit
// destructor 0x142bf5e00.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorG("fBackgroundScreenLight3DiffuseColorG:Interface", 1.0f);
}   // namespace ns_init_fBackgroundScreenLight3DiffuseColorG

// @f4 0x142ad0060
namespace ns_init_fBackgroundScreenLight3DiffuseColorR {
// src: PC_PDB_2019 0x142ad0060: fBackgroundScreenLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0060 and its atexit
// destructor 0x142bf5e40.
SettingT<INISettingCollection> fBackgroundScreenLight3DiffuseColorR("fBackgroundScreenLight3DiffuseColorR:Interface", 1.0f);
}   // namespace ns_init_fBackgroundScreenLight3DiffuseColorR

// @f4 0x142ad00d0
namespace ns_init_fBackgroundScreenLight3DimmerValue {
// src: PC_PDB_2019 0x142ad00d0: fBackgroundScreenLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142ad00d0 and its atexit
// destructor 0x142bf5e80.
SettingT<INISettingCollection> fBackgroundScreenLight3DimmerValue("fBackgroundScreenLight3DimmerValue:Interface", 0.1f);
}   // namespace ns_init_fBackgroundScreenLight3DimmerValue

// @f4 0x142ad0140
namespace ns_init_fBackgroundScreenLight3Radius {
// src: PC_PDB_2019 0x142ad0140: fBackgroundScreenLight3Radius. One definition, two functions: its dynamic initializer 0x142ad0140 and its atexit
// destructor 0x142bf5ec0.
SettingT<INISettingCollection> fBackgroundScreenLight3Radius("fBackgroundScreenLight3Radius:Interface", 1024.0f);
}   // namespace ns_init_fBackgroundScreenLight3Radius

// @f4 0x142ad01b0
namespace ns_init_fBackgroundScreenLight3X {
// src: PC_PDB_2019 0x142ad01b0: fBackgroundScreenLight3X. One definition, two functions: its dynamic initializer 0x142ad01b0 and its atexit
// destructor 0x142bf5f00.
SettingT<INISettingCollection> fBackgroundScreenLight3X("fBackgroundScreenLight3X:Interface", 128.0f);
}   // namespace ns_init_fBackgroundScreenLight3X

// @f4 0x142ad0220
namespace ns_init_fBackgroundScreenLight3Y {
// src: PC_PDB_2019 0x142ad0220: fBackgroundScreenLight3Y. One definition, two functions: its dynamic initializer 0x142ad0220 and its atexit
// destructor 0x142bf5f40.
SettingT<INISettingCollection> fBackgroundScreenLight3Y("fBackgroundScreenLight3Y:Interface", -160.0f);
}   // namespace ns_init_fBackgroundScreenLight3Y

// @f4 0x142ad0300
namespace ns_init_fBackgroundScreenLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0300: fBackgroundScreenLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0300 and its atexit
// destructor 0x142bf5fc0.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorB("fBackgroundScreenLightDiffuseColorB:Interface", 0.82f);
}   // namespace ns_init_fBackgroundScreenLightDiffuseColorB

// @f4 0x142ad0370
namespace ns_init_fBackgroundScreenLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad0370: fBackgroundScreenLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0370 and its atexit
// destructor 0x142bf6000.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorG("fBackgroundScreenLightDiffuseColorG:Interface", 0.96f);
}   // namespace ns_init_fBackgroundScreenLightDiffuseColorG

// @f4 0x142ad03e0
namespace ns_init_fBackgroundScreenLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad03e0: fBackgroundScreenLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad03e0 and its atexit
// destructor 0x142bf6040.
SettingT<INISettingCollection> fBackgroundScreenLightDiffuseColorR("fBackgroundScreenLightDiffuseColorR:Interface", 0.96f);
}   // namespace ns_init_fBackgroundScreenLightDiffuseColorR

// @f4 0x142ad0450
namespace ns_init_fBackgroundScreenLightDimmerValue {
// src: PC_PDB_2019 0x142ad0450: fBackgroundScreenLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0450 and its atexit
// destructor 0x142bf6080.
SettingT<INISettingCollection> fBackgroundScreenLightDimmerValue("fBackgroundScreenLightDimmerValue:Interface", 1.6f);
}   // namespace ns_init_fBackgroundScreenLightDimmerValue

// @f4 0x142ad04c0
namespace ns_init_fBackgroundScreenLightRadius {
// src: PC_PDB_2019 0x142ad04c0: fBackgroundScreenLightRadius. One definition, two functions: its dynamic initializer 0x142ad04c0 and its atexit
// destructor 0x142bf60c0.
SettingT<INISettingCollection> fBackgroundScreenLightRadius("fBackgroundScreenLightRadius:Interface", 1500.0f);
}   // namespace ns_init_fBackgroundScreenLightRadius

// @f4 0x142ad0530
namespace ns_init_fBackgroundScreenLightX {
// src: PC_PDB_2019 0x142ad0530: fBackgroundScreenLightX. One definition, two functions: its dynamic initializer 0x142ad0530 and its atexit
// destructor 0x142bf6100.
SettingT<INISettingCollection> fBackgroundScreenLightX("fBackgroundScreenLightX:Interface", -160.0f);
}   // namespace ns_init_fBackgroundScreenLightX

// @f4 0x142ad05a0
namespace ns_init_fBackgroundScreenLightY {
// src: PC_PDB_2019 0x142ad05a0: fBackgroundScreenLightY. One definition, two functions: its dynamic initializer 0x142ad05a0 and its atexit
// destructor 0x142bf6140.
SettingT<INISettingCollection> fBackgroundScreenLightY("fBackgroundScreenLightY:Interface", -160.0f);
}   // namespace ns_init_fBackgroundScreenLightY

// @f4 0x142ad0610
namespace ns_init_fBackgroundScreenLightZ {
// src: PC_PDB_2019 0x142ad0610: fBackgroundScreenLightZ. One definition, two functions: its dynamic initializer 0x142ad0610 and its atexit
// destructor 0x142bf6180.
SettingT<INISettingCollection> fBackgroundScreenLightZ("fBackgroundScreenLightZ:Interface", 128.0f);
}   // namespace ns_init_fBackgroundScreenLightZ

// @f4 0x142ad0680
namespace ns_init_fLockpickLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0680: fLockpickLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0680 and its atexit
// destructor 0x142bf61c0.
SettingT<INISettingCollection> fLockpickLightDiffuseColorB("fLockpickLightDiffuseColorB:Interface", 0.83f);
}   // namespace ns_init_fLockpickLightDiffuseColorB

// @f4 0x142ad06f0
namespace ns_init_fLockpickLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad06f0: fLockpickLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad06f0 and its atexit
// destructor 0x142bf6200.
SettingT<INISettingCollection> fLockpickLightDiffuseColorG("fLockpickLightDiffuseColorG:Interface", 0.95f);
}   // namespace ns_init_fLockpickLightDiffuseColorG

// @f4 0x142ad0760
namespace ns_init_fLockpickLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad0760: fLockpickLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0760 and its atexit
// destructor 0x142bf6240.
SettingT<INISettingCollection> fLockpickLightDiffuseColorR("fLockpickLightDiffuseColorR:Interface", 0.98f);
}   // namespace ns_init_fLockpickLightDiffuseColorR

// @f4 0x142ad07d0
namespace ns_init_fLockpickLightDimmerValue {
// src: PC_PDB_2019 0x142ad07d0: fLockpickLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad07d0 and its atexit
// destructor 0x142bf6280.
SettingT<INISettingCollection> fLockpickLightDimmerValue("fLockpickLightDimmerValue:Interface", 1.75f);
}   // namespace ns_init_fLockpickLightDimmerValue

// @f4 0x142ad0840
namespace ns_init_fLockpickLightRadius {
// src: PC_PDB_2019 0x142ad0840: fLockpickLightRadius. One definition, two functions: its dynamic initializer 0x142ad0840 and its atexit
// destructor 0x142bf62c0.
SettingT<INISettingCollection> fLockpickLightRadius("fLockpickLightRadius:Interface", 400.0f);
}   // namespace ns_init_fLockpickLightRadius

// @f4 0x142ad08b0
namespace ns_init_fLockpickLightX {
// src: PC_PDB_2019 0x142ad08b0: fLockpickLightX. One definition, two functions: its dynamic initializer 0x142ad08b0 and its atexit
// destructor 0x142bf6300.
SettingT<INISettingCollection> fLockpickLightX("fLockpickLightX:Interface", 100.0f);
}   // namespace ns_init_fLockpickLightX

// @f4 0x142ad0920
namespace ns_init_fLockpickLightY {
// src: PC_PDB_2019 0x142ad0920: fLockpickLightY. One definition, two functions: its dynamic initializer 0x142ad0920 and its atexit
// destructor 0x142bf6340.
SettingT<INISettingCollection> fLockpickLightY("fLockpickLightY:Interface", 1000.0f);
}   // namespace ns_init_fLockpickLightY

// @f4 0x142ad0990
namespace ns_init_fLockpickLightZ {
// src: PC_PDB_2019 0x142ad0990: fLockpickLightZ. One definition, two functions: its dynamic initializer 0x142ad0990 and its atexit
// destructor 0x142bf6380.
SettingT<INISettingCollection> fLockpickLightZ("fLockpickLightZ:Interface", 100.0f);
}   // namespace ns_init_fLockpickLightZ

// @f4 0x142ad0a00
namespace ns_init_fUIRaceSexLight2DiffuseColorB {
// src: PC_PDB_2019 0x142ad0a00: fUIRaceSexLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0a00 and its atexit
// destructor 0x142bf63c0.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorB("fUIRaceSexLight2DiffuseColorB:Interface", 0.83f);
}   // namespace ns_init_fUIRaceSexLight2DiffuseColorB

// @f4 0x142ad0a70
namespace ns_init_fUIRaceSexLight2DiffuseColorG {
// src: PC_PDB_2019 0x142ad0a70: fUIRaceSexLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0a70 and its atexit
// destructor 0x142bf6400.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorG("fUIRaceSexLight2DiffuseColorG:Interface", 0.95f);
}   // namespace ns_init_fUIRaceSexLight2DiffuseColorG

// @f4 0x142ad0ae0
namespace ns_init_fUIRaceSexLight2DiffuseColorR {
// src: PC_PDB_2019 0x142ad0ae0: fUIRaceSexLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0ae0 and its atexit
// destructor 0x142bf6440.
SettingT<INISettingCollection> fUIRaceSexLight2DiffuseColorR("fUIRaceSexLight2DiffuseColorR:Interface", 0.98f);
}   // namespace ns_init_fUIRaceSexLight2DiffuseColorR

// @f4 0x142ad0b50
namespace ns_init_fUIRaceSexLight2DimmerValue {
// src: PC_PDB_2019 0x142ad0b50: fUIRaceSexLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142ad0b50 and its atexit
// destructor 0x142bf6480.
SettingT<INISettingCollection> fUIRaceSexLight2DimmerValue("fUIRaceSexLight2DimmerValue:Interface", 1.75f);
}   // namespace ns_init_fUIRaceSexLight2DimmerValue

// @f4 0x142ad0bc0
namespace ns_init_fUIRaceSexLight2Radius {
// src: PC_PDB_2019 0x142ad0bc0: fUIRaceSexLight2Radius. One definition, two functions: its dynamic initializer 0x142ad0bc0 and its atexit
// destructor 0x142bf64c0.
SettingT<INISettingCollection> fUIRaceSexLight2Radius("fUIRaceSexLight2Radius:Interface", 1400.0f);
}   // namespace ns_init_fUIRaceSexLight2Radius

// @f4 0x142ad0c30
namespace ns_init_fUIRaceSexLight2X {
// src: PC_PDB_2019 0x142ad0c30: fUIRaceSexLight2X. One definition, two functions: its dynamic initializer 0x142ad0c30 and its atexit
// destructor 0x142bf6500.
SettingT<INISettingCollection> fUIRaceSexLight2X("fUIRaceSexLight2X:Interface", 0.5f);
}   // namespace ns_init_fUIRaceSexLight2X

// @f4 0x142ad0ca0
namespace ns_init_fUIRaceSexLight2Y {
// src: PC_PDB_2019 0x142ad0ca0: fUIRaceSexLight2Y. One definition, two functions: its dynamic initializer 0x142ad0ca0 and its atexit
// destructor 0x142bf6540.
SettingT<INISettingCollection> fUIRaceSexLight2Y("fUIRaceSexLight2Y:Interface", 150.0f);
}   // namespace ns_init_fUIRaceSexLight2Y

// @f4 0x142ad0d10
namespace ns_init_fUIRaceSexLight2Z {
// src: PC_PDB_2019 0x142ad0d10: fUIRaceSexLight2Z. One definition, two functions: its dynamic initializer 0x142ad0d10 and its atexit
// destructor 0x142bf6580.
SettingT<INISettingCollection> fUIRaceSexLight2Z("fUIRaceSexLight2Z:Interface", 60.5f);
}   // namespace ns_init_fUIRaceSexLight2Z

// @f4 0x142ad0d80
namespace ns_init_fUIRaceSexLightDiffuseColorB {
// src: PC_PDB_2019 0x142ad0d80: fUIRaceSexLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142ad0d80 and its atexit
// destructor 0x142bf65c0.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorB("fUIRaceSexLightDiffuseColorB:Interface", 0.83f);
}   // namespace ns_init_fUIRaceSexLightDiffuseColorB

// @f4 0x142ad0df0
namespace ns_init_fUIRaceSexLightDiffuseColorG {
// src: PC_PDB_2019 0x142ad0df0: fUIRaceSexLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142ad0df0 and its atexit
// destructor 0x142bf6600.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorG("fUIRaceSexLightDiffuseColorG:Interface", 0.95f);
}   // namespace ns_init_fUIRaceSexLightDiffuseColorG

// @f4 0x142ad0e60
namespace ns_init_fUIRaceSexLightDiffuseColorR {
// src: PC_PDB_2019 0x142ad0e60: fUIRaceSexLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142ad0e60 and its atexit
// destructor 0x142bf6640.
SettingT<INISettingCollection> fUIRaceSexLightDiffuseColorR("fUIRaceSexLightDiffuseColorR:Interface", 0.98f);
}   // namespace ns_init_fUIRaceSexLightDiffuseColorR

// @f4 0x142ad0ed0
namespace ns_init_fUIRaceSexLightDimmerValue {
// src: PC_PDB_2019 0x142ad0ed0: fUIRaceSexLightDimmerValue. One definition, two functions: its dynamic initializer 0x142ad0ed0 and its atexit
// destructor 0x142bf6680.
SettingT<INISettingCollection> fUIRaceSexLightDimmerValue("fUIRaceSexLightDimmerValue:Interface", 0.65f);
}   // namespace ns_init_fUIRaceSexLightDimmerValue

// @f4 0x142ad0f40
namespace ns_init_fUIRaceSexLightRadius {
// src: PC_PDB_2019 0x142ad0f40: fUIRaceSexLightRadius. One definition, two functions: its dynamic initializer 0x142ad0f40 and its atexit
// destructor 0x142bf66c0.
SettingT<INISettingCollection> fUIRaceSexLightRadius("fUIRaceSexLightRadius:Interface", 1400.0f);
}   // namespace ns_init_fUIRaceSexLightRadius

// @f4 0x142ad0fb0
namespace ns_init_fUIRaceSexLightX {
// src: PC_PDB_2019 0x142ad0fb0: fUIRaceSexLightX. One definition, two functions: its dynamic initializer 0x142ad0fb0 and its atexit
// destructor 0x142bf6700.
SettingT<INISettingCollection> fUIRaceSexLightX("fUIRaceSexLightX:Interface", 0.5f);
}   // namespace ns_init_fUIRaceSexLightX

// @f4 0x142ad1020
namespace ns_init_fUIRaceSexLightY {
// src: PC_PDB_2019 0x142ad1020: fUIRaceSexLightY. One definition, two functions: its dynamic initializer 0x142ad1020 and its atexit
// destructor 0x142bf6740.
SettingT<INISettingCollection> fUIRaceSexLightY("fUIRaceSexLightY:Interface", 600.0f);
}   // namespace ns_init_fUIRaceSexLightY

// @f4 0x142ad1090
namespace ns_init_fUIRaceSexLightZ {
// src: PC_PDB_2019 0x142ad1090: fUIRaceSexLightZ. One definition, two functions: its dynamic initializer 0x142ad1090 and its atexit
// destructor 0x142bf6780.
SettingT<INISettingCollection> fUIRaceSexLightZ("fUIRaceSexLightZ:Interface", 60.5f);
}   // namespace ns_init_fUIRaceSexLightZ
