// Functions of game/interface/menus/VATSMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8c8a0
namespace ns_init_fVATSAPCostStimpak {
// src: PC_PDB_2019 0x142a8c8a0: fVATSAPCostStimpak. One definition, two functions: its dynamic initializer 0x142a8c8a0 and its atexit
// destructor 0x142bd1440.
SettingT<GameSettingCollection> fVATSAPCostStimpak("fVATSAPCostStimpak", 20.0f);
}   // namespace ns_init_fVATSAPCostStimpak

// @f4 0x142a8c910
namespace ns_init_fVATSAPCostWeaponThrown {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
	~MemoryContextScope() { etMemContextS_2 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;   // the singleton
extern unsigned char fVATSAPCostWeaponThrown_2[];         // the setting object
void SettingT_GameSettingCollection_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fVATSAPCostWeaponThrown();
int atexit_atonexit(void (*function)());         // atexit

// src: STRING "fVATSAPCostWeaponThrown" (the key of the setting at fVATSAPCostWeaponThrown_2)
void InitGameSetting_fVATSAPCostWeaponThrown()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_GameSettingCollection_InitCollection();
		SettingT_GameSettingCollection_pCollection->Add(fVATSAPCostWeaponThrown_2);
	}
	atexit_atonexit(DestroyGameSetting_fVATSAPCostWeaponThrown);
}
}   // namespace ns_init_fVATSAPCostWeaponThrown

// @f4 0x142a8c980
namespace ns_init_fVATSBackgroundRectScale {
// src: PC_PDB_2019 0x142a8c980: fVATSBackgroundRectScale. One definition, two functions: its dynamic initializer 0x142a8c980 and its atexit
// destructor 0x142bd14c0.
SettingT<INISettingCollection> fVATSBackgroundRectScale("fVATSBackgroundRectScale:Interface", 1.0f);
}   // namespace ns_init_fVATSBackgroundRectScale

// @f4 0x142a8c9f0
namespace ns_init_fVATSEnterSec {
// src: PC_PDB_2019 0x142a8c9f0: fVATSEnterSec. One definition, two functions: its dynamic initializer 0x142a8c9f0 and its atexit
// destructor 0x142bd1500.
SettingT<INISettingCollection> fVATSEnterSec("fVATSEnterSec:VATS", 0.0f);
}   // namespace ns_init_fVATSEnterSec

// @f4 0x142a8ca60
namespace ns_init_fVATSExitSec {
// src: PC_PDB_2019 0x142a8ca60: fVATSExitSec. One definition, two functions: its dynamic initializer 0x142a8ca60 and its atexit
// destructor 0x142bd1540.
SettingT<INISettingCollection> fVATSExitSec("fVATSExitSec:VATS", 0.0f);
}   // namespace ns_init_fVATSExitSec

// @f4 0x142a8cad0
namespace ns_init_fVATSFreeLookFOVPercent {
// src: PC_PDB_2019 0x142a8cad0: fVATSFreeLookFOVPercent. One definition, two functions: its dynamic initializer 0x142a8cad0 and its atexit
// destructor 0x142bd1580.
SettingT<INISettingCollection> fVATSFreeLookFOVPercent("fVATSFreeLookFOVPercent:VATS", 0.6f);
}   // namespace ns_init_fVATSFreeLookFOVPercent

// @f4 0x142a8cb40
namespace ns_init_fVATSInitialTargetAngleWeight {
// src: PC_PDB_2019 0x142a8cb40: fVATSInitialTargetAngleWeight. One definition, two functions: its dynamic initializer 0x142a8cb40 and its atexit
// destructor 0x142bd15c0.
SettingT<INISettingCollection> fVATSInitialTargetAngleWeight("fVATSInitialTargetAngleWeight:VATS", 10.0f);
}   // namespace ns_init_fVATSInitialTargetAngleWeight

// @f4 0x142a8cbb0
namespace ns_init_fVATSInputFreeLookDelay {
// src: PC_PDB_2019 0x142a8cbb0: fVATSInputFreeLookDelay. One definition, two functions: its dynamic initializer 0x142a8cbb0 and its atexit
// destructor 0x142bd1600.
SettingT<INISettingCollection> fVATSInputFreeLookDelay("fVATSInputFreeLookDelay:VATS", 0.5f);
}   // namespace ns_init_fVATSInputFreeLookDelay

// @f4 0x142a8cc20
namespace ns_init_fVATSLongBurstFakeShotFreq {
// src: PC_PDB_2019 0x142a8cc20: fVATSLongBurstFakeShotFreq. One definition, two functions: its dynamic initializer 0x142a8cc20 and its atexit
// destructor 0x142bd1640.
SettingT<INISettingCollection> fVATSLongBurstFakeShotFreq("fVATSLongBurstFakeShotFreq:VATS", 0.5f);
}   // namespace ns_init_fVATSLongBurstFakeShotFreq

// @f4 0x142a8cc90
namespace ns_init_fVATSMouseLimbPickMinimumPrecision {
// src: PC_PDB_2019 0x142a8cc90: fVATSMouseLimbPickMinimumPrecision. One definition, two functions: its dynamic initializer 0x142a8cc90 and its atexit
// destructor 0x142bd1680.
SettingT<INISettingCollection> fVATSMouseLimbPickMinimumPrecision("fVATSMouseLimbPickMinimumPrecision:Interface", 0.9985f);
}   // namespace ns_init_fVATSMouseLimbPickMinimumPrecision

// @f4 0x142a8cd00
namespace ns_init_fVATSOcclusionQueryIssueSec {
// src: PC_PDB_2019 0x142a8cd00: fVATSOcclusionQueryIssueSec. One definition, two functions: its dynamic initializer 0x142a8cd00 and its atexit
// destructor 0x142bd16c0.
SettingT<INISettingCollection> fVATSOcclusionQueryIssueSec("fVATSOcclusionQueryIssueSec:VATS", 0.5f);
}   // namespace ns_init_fVATSOcclusionQueryIssueSec

// @f4 0x142a8cd70
namespace ns_init_fVATSOffscreenPartFocusDelay {
// src: PC_PDB_2019 0x142a8cd70: fVATSOffscreenPartFocusDelay. One definition, two functions: its dynamic initializer 0x142a8cd70 and its atexit
// destructor 0x142bd1700.
SettingT<INISettingCollection> fVATSOffscreenPartFocusDelay("fVATSOffscreenPartFocusDelay:VATS", 1.5f);
}   // namespace ns_init_fVATSOffscreenPartFocusDelay

// @f4 0x142a8cde0
namespace ns_init_fVATSPartChanceUpdateSec {
// src: PC_PDB_2019 0x142a8cde0: fVATSPartChanceUpdateSec. One definition, two functions: its dynamic initializer 0x142a8cde0 and its atexit
// destructor 0x142bd1740.
SettingT<INISettingCollection> fVATSPartChanceUpdateSec("fVATSPartChanceUpdateSec:VATS", 2.0f);
}   // namespace ns_init_fVATSPartChanceUpdateSec

// @f4 0x142a8ce50
namespace ns_init_fVATSPartSelectDistanceWeight {
// src: PC_PDB_2019 0x142a8ce50: fVATSPartSelectDistanceWeight. One definition, two functions: its dynamic initializer 0x142a8ce50 and its atexit
// destructor 0x142bd1780.
SettingT<INISettingCollection> fVATSPartSelectDistanceWeight("fVATSPartSelectDistanceWeight:VATS", 0.3f);
}   // namespace ns_init_fVATSPartSelectDistanceWeight

// @f4 0x142a8cec0
namespace ns_init_fVATSPlayerCachedNavmeshLocationMaxDistance {
// src: PC_PDB_2019 0x142a8cec0: fVATSPlayerCachedNavmeshLocationMaxDistance. One definition, two functions: its dynamic initializer 0x142a8cec0 and its atexit
// destructor 0x142bd17c0.
SettingT<INISettingCollection> fVATSPlayerCachedNavmeshLocationMaxDistance("fVATSPlayerCachedNavmeshLocationMaxDistance:VATS", 100.0f);
}   // namespace ns_init_fVATSPlayerCachedNavmeshLocationMaxDistance

// @f4 0x142a8cf30
namespace ns_init_fVATSPotentialTargetRaycastDist {
// src: PC_PDB_2019 0x142a8cf30: fVATSPotentialTargetRaycastDist. One definition, two functions: its dynamic initializer 0x142a8cf30 and its atexit
// destructor 0x142bd1800.
SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist("fVATSPotentialTargetRaycastDist:VATS", 3500.0f);
}   // namespace ns_init_fVATSPotentialTargetRaycastDist

// @f4 0x142a8cfa0
namespace ns_init_fVATSTargetSelectSec {
// src: PC_PDB_2019 0x142a8cfa0: fVATSTargetSelectSec. One definition, two functions: its dynamic initializer 0x142a8cfa0 and its atexit
// destructor 0x142bd1840.
SettingT<INISettingCollection> fVATSTargetSelectSec("fVATSTargetSelectSec:VATS", 0.5f);
}   // namespace ns_init_fVATSTargetSelectSec

// @f4 0x142a8d010
namespace ns_init_fVATSTargetUpdateSec {
// src: PC_PDB_2019 0x142a8d010: fVATSTargetUpdateSec. One definition, two functions: its dynamic initializer 0x142a8d010 and its atexit
// destructor 0x142bd1880.
SettingT<INISettingCollection> fVATSTargetUpdateSec("fVATSTargetUpdateSec:VATS", 1.0f);
}   // namespace ns_init_fVATSTargetUpdateSec

// @f4 0x142a8d080
namespace ns_init_fVATSThumbstickSelectionAngle {
// src: PC_PDB_2019 0x142a8d080: fVATSThumbstickSelectionAngle. One definition, two functions: its dynamic initializer 0x142a8d080 and its atexit
// destructor 0x142bd18c0.
SettingT<INISettingCollection> fVATSThumbstickSelectionAngle("fVATSThumbstickSelectionAngle:VATS", 80.0f);
}   // namespace ns_init_fVATSThumbstickSelectionAngle

// @f4 0x142a8d0f0
namespace ns_init_fVATSThumbstickSelectionAnglePower {
// src: PC_PDB_2019 0x142a8d0f0: fVATSThumbstickSelectionAnglePower. One definition, two functions: its dynamic initializer 0x142a8d0f0 and its atexit
// destructor 0x142bd1900.
SettingT<INISettingCollection> fVATSThumbstickSelectionAnglePower("fVATSThumbstickSelectionAnglePower:VATS", 1.8f);
}   // namespace ns_init_fVATSThumbstickSelectionAnglePower

// @f4 0x142a8d160
namespace ns_init_fVATSWaitIntroDelay {
// src: PC_PDB_2019 0x142a8d160: fVATSWaitIntroDelay. One definition, two functions: its dynamic initializer 0x142a8d160 and its atexit
// destructor 0x142bd1940.
SettingT<INISettingCollection> fVATSWaitIntroDelay("fVATSWaitIntroDelay:VATS", 0.1f);
}   // namespace ns_init_fVATSWaitIntroDelay

// @f4 0x142a8d1d0
namespace ns_init_fVATSWaitWeaponSightedRelease {
// src: PC_PDB_2019 0x142a8d1d0: fVATSWaitWeaponSightedRelease. One definition, two functions: its dynamic initializer 0x142a8d1d0 and its atexit
// destructor 0x142bd1980.
SettingT<INISettingCollection> fVATSWaitWeaponSightedRelease("fVATSWaitWeaponSightedRelease:VATS", 0.5f);
}   // namespace ns_init_fVATSWaitWeaponSightedRelease
