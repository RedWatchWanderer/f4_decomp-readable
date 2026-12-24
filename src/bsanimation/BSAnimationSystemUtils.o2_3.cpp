// Functions of bsanimation/BSAnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x142bfbfd0
namespace ns_atexit_AnimationArchiveNameS {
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
extern void* AnimationArchiveNameS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sAnimationArchiveName:Archive" (the key of the setting at AnimationArchiveNameS)
void DestroyINISetting_sAnimationArchiveName_Archive()
{
	AnimationArchiveNameS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&AnimationArchiveNameS));
	Setting_dtor(&AnimationArchiveNameS);
}
}   // namespace ns_atexit_AnimationArchiveNameS

// @f4 0x142bfc010
namespace ns_atexit_DLCArchiveNameSuffixS {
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
extern void* DLCArchiveNameSuffixS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "sDLCArchiveNameSuffix:Archive" (the key of the setting at DLCArchiveNameSuffixS)
void DestroyINISetting_sDLCArchiveNameSuffix_Archive()
{
	DLCArchiveNameSuffixS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&DLCArchiveNameSuffixS));
	Setting_dtor(&DLCArchiveNameSuffixS);
}
}   // namespace ns_atexit_DLCArchiveNameSuffixS
