// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00880
namespace ns_atexit_bUseCharRBExtrapolation {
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
extern void* bUseCharRBExtrapolation_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseCharRBExtrapolation:HAVOK" (the key of the setting at bUseCharRBExtrapolation_2)
void DestroyINISetting_bUseCharRBExtrapolation_HAVOK()
{
	bUseCharRBExtrapolation_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseCharRBExtrapolation_2));
	Setting_dtor(&bUseCharRBExtrapolation_2);
}
}   // namespace ns_atexit_bUseCharRBExtrapolation
