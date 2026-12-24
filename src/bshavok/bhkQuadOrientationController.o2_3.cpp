// Functions of bshavok/bhkQuadOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00a20
namespace ns_atexit_StabilityBackC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityBackC_bhkQuadOrientationController;
void BSFixedString_dtor(void *object);

void atexit_StabilityBackC() { BSFixedString_dtor(&StabilityBackC_bhkQuadOrientationController); }
}   // namespace ns_atexit_StabilityBackC

// @f4 0x142c00a30
namespace ns_atexit_StabilityFrontC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityFrontC_bhkQuadOrientationController;
void BSFixedString_dtor(void *object);

void atexit_StabilityFrontC() { BSFixedString_dtor(&StabilityFrontC_bhkQuadOrientationController); }
}   // namespace ns_atexit_StabilityFrontC

// @f4 0x142c00a40
namespace ns_atexit_StabilityLeftC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityLeftC_bhkQuadOrientationController;
void BSFixedString_dtor(void *object);

void atexit_StabilityLeftC() { BSFixedString_dtor(&StabilityLeftC_bhkQuadOrientationController); }
}   // namespace ns_atexit_StabilityLeftC

// @f4 0x142c00a50
namespace ns_atexit_StabilityRightC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char StabilityRightC_bhkQuadOrientationController;
void BSFixedString_dtor(void *object);

void atexit_StabilityRightC() { BSFixedString_dtor(&StabilityRightC_bhkQuadOrientationController); }
}   // namespace ns_atexit_StabilityRightC

// @f4 0x142c00a60
namespace ns_atexit_bUseCastFromOffset {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseCastFromOffset_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCastFromOffset:Havok" (the key of the setting at bUseCastFromOffset_2)
void DestroyINISetting_bUseCastFromOffset_Havok()
{
	bUseCastFromOffset_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseCastFromOffset_2));
	Setting_dtor(&bUseCastFromOffset_2);
}
}   // namespace ns_atexit_bUseCastFromOffset
