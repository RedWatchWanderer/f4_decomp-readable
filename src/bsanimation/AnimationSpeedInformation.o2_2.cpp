// Functions of bsanimation/AnimationSpeedInformation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc780
namespace ns_atexit_fSameBinAdjustmentFactorS {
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
extern void* fSameBinAdjustmentFactorS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fSameBinAdjustment:Animation" (the key of the setting at fSameBinAdjustmentFactorS)
void DestroyINISetting_fSameBinAdjustment_Animation()
{
	fSameBinAdjustmentFactorS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fSameBinAdjustmentFactorS));
	Setting_dtor(&fSameBinAdjustmentFactorS);
}
}   // namespace ns_atexit_fSameBinAdjustmentFactorS

// @f4 0x142bfc7c0
namespace ns_atexit_BSTSingletonImplicit_instance_AnimationSpeedInformation {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_at_8_AnimationSpeedInformation;
void BSTScatterTableBase_dtor_AnimationSpeedInformation(void *object);

void atexit_BSTSingletonImplicit_instance_AnimationSpeedInformation() { BSTScatterTableBase_dtor_AnimationSpeedInformation(&instance_at_8_AnimationSpeedInformation); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_AnimationSpeedInformation
