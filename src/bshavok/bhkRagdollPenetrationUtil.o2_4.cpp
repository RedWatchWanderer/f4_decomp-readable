// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00370
namespace ns_atexit_bhkRagdollPenetrationUtil_fDesiredVel {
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
extern void* bhkRagdollPenetrationUtil_fDesiredVel;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDesiredVel:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDesiredVel)
void DestroyINISetting_fDesiredVel_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDesiredVel = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDesiredVel));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDesiredVel);
}
}   // namespace ns_atexit_bhkRagdollPenetrationUtil_fDesiredVel

// @f4 0x142c003b0
namespace ns_atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec {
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
extern void* bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDetectionUpdateTimeSec:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec)
void DestroyINISetting_fDetectionUpdateTimeSec_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec));
	Setting_dtor(&bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec);
}
}   // namespace ns_atexit_bhkRagdollPenetrationUtil_fDetectionUpdateTimeSec

// @f4 0x142c003f0
namespace ns_atexit_bhkRagdollPenetrationUtil_fImpulseLimit {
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
extern void* bhkRagdollPenetrationUtil_fImpulseLimit;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fImpulseLimit:RagdollAnim" (the key of the setting at bhkRagdollPenetrationUtil_fImpulseLimit)
void DestroyINISetting_fImpulseLimit_RagdollAnim()
{
	bhkRagdollPenetrationUtil_fImpulseLimit = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhkRagdollPenetrationUtil_fImpulseLimit));
	Setting_dtor(&bhkRagdollPenetrationUtil_fImpulseLimit);
}
}   // namespace ns_atexit_bhkRagdollPenetrationUtil_fImpulseLimit
