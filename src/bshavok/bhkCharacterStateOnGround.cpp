// Functions of bshavok/bhkCharacterStateOnGround in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141e15860
namespace ns_bhkCharacterStateOnGround_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};
extern void* bhkCharacterStateOnGround_vftable[];

Object* bhkCharacterStateOnGround_ctor(Object* apThis)
{
	apThis->u8 = 0xffff0001;
	apThis->u10 = 1;
	apThis->pVtable = bhkCharacterStateOnGround_vftable;
	return apThis;
}
}   // namespace ns_bhkCharacterStateOnGround_ctor

// @f4 0x141e15880
namespace ns_bhkCharacterStateOnGround_getType {
class bhkCharacterStateOnGround;

int bhkCharacterStateOnGround_getType(const bhkCharacterStateOnGround*)
{
    return 0;
}
}   // namespace ns_bhkCharacterStateOnGround_getType

// @f4 0x142c00960
namespace ns_atexit_bUseUnsupportedCastS {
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
extern void* bUseUnsupportedCastS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseUnsupportedCast:HAVOK" (the key of the setting at bUseUnsupportedCastS)
void DestroyINISetting_bUseUnsupportedCast_HAVOK()
{
	bUseUnsupportedCastS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseUnsupportedCastS));
	Setting_dtor(&bUseUnsupportedCastS);
}
}   // namespace ns_atexit_bUseUnsupportedCastS

// @f4 0x142c009a0
namespace ns_atexit_fUnsupportCastLengthS {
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
extern void* fUnsupportCastLengthS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportCastLength:HAVOK" (the key of the setting at fUnsupportCastLengthS)
void DestroyINISetting_fUnsupportCastLength_HAVOK()
{
	fUnsupportCastLengthS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUnsupportCastLengthS));
	Setting_dtor(&fUnsupportCastLengthS);
}
}   // namespace ns_atexit_fUnsupportCastLengthS

// @f4 0x142c009e0
namespace ns_atexit_fUnsupportedGravMultS {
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
extern void* fUnsupportedGravMultS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUnsupportedGravMult:HAVOK" (the key of the setting at fUnsupportedGravMultS)
void DestroyINISetting_fUnsupportedGravMult_HAVOK()
{
	fUnsupportedGravMultS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUnsupportedGravMultS));
	Setting_dtor(&fUnsupportedGravMultS);
}
}   // namespace ns_atexit_fUnsupportedGravMultS
