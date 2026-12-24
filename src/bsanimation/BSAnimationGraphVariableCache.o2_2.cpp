// Functions of bsanimation/BSAnimationGraphVariableCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfc9e0
namespace ns_atexit_bUseVariableCacheS {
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
extern void* bUseVariableCacheS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseVariableCache:Animation" (the key of the setting at bUseVariableCacheS)
void DestroyINISetting_bUseVariableCache_Animation()
{
	bUseVariableCacheS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseVariableCacheS));
	Setting_dtor(&bUseVariableCacheS);
}
}   // namespace ns_atexit_bUseVariableCacheS
