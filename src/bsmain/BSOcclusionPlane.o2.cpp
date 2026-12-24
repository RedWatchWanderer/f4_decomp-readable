// Functions of bsmain/BSOcclusionPlane in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142af4ae0
namespace ns_init_BSOcclusionPlane_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSOcclusionPlane_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSOcclusionPlane type by name.  src: STRING "BSOcclusionPlane"
void init_BSOcclusionPlane_ms_RTTI()
{
    NiRTTI_ctor(&BSOcclusionPlane_ms_RTTI, "BSOcclusionPlane", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSOcclusionPlane_ms_RTTI

// @f4 0x142af4b00
namespace ns_init_bFadePortals {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS_2;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bFadePortals_2;   // INISetting "bFadePortals:LOD"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bFadePortals();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bFadePortals:LOD": registers it with the INISettingCollection.
// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals_2)
void InitINISetting_bFadePortals_LOD()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bFadePortals_2);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_bFadePortals);
}
}   // namespace ns_init_bFadePortals

// @f4 0x142bfe620
namespace ns_atexit_bFadePortals {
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
extern void* bFadePortals_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bFadePortals:LOD" (the key of the setting at bFadePortals_2)
void DestroyINISetting_bFadePortals_LOD()
{
	bFadePortals_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bFadePortals_2));
	Setting_dtor(&bFadePortals_2);
}
}   // namespace ns_atexit_bFadePortals

// @f4 0x142bfe660
namespace ns_atexit_fPortalFadeMultiplier {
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
extern void* fPortalFadeMultiplier_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fPortalFadeMultiplier:LOD" (the key of the setting at fPortalFadeMultiplier_2)
void DestroyINISetting_fPortalFadeMultiplier_LOD()
{
	fPortalFadeMultiplier_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fPortalFadeMultiplier_2));
	Setting_dtor(&fPortalFadeMultiplier_2);
}
}   // namespace ns_atexit_fPortalFadeMultiplier
