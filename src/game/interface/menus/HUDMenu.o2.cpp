// Functions of game/interface/menus/HUDMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142bf1f60
namespace ns_atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cLegRLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr() { BSFixedString_dtor(&fHUD_cLegRLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cLegRLamp_fHUD_cLegRLampStr

// @f4 0x142bf1f70
namespace ns_atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoColorStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr() { BSFixedString_dtor(&fHUD_cTorsoColorStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cTorsoColor_fHUD_cTorsoColorStr

// @f4 0x142bf1f80
namespace ns_atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char fHUD_cTorsoLampStr;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr() { BSFixedString_dtor(&fHUD_cTorsoLampStr); }
}   // namespace ns_atexit_anonymous_namespace_QfHUD_cTorsoLamp_fHUD_cTorsoLampStr

// @f4 0x142bf2190
namespace ns_atexit_fUIPowerArmorGeometry_TranslateZ {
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
extern void* fUIPowerArmorGeometry_TranslateZ_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fUIPowerArmorGeometry_TranslateZ:Interface" (the key of the setting at fUIPowerArmorGeometry_TranslateZ_2)
void DestroyINISetting_fUIPowerArmorGeometry_TranslateZ_Interface()
{
	fUIPowerArmorGeometry_TranslateZ_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fUIPowerArmorGeometry_TranslateZ_2));
	Setting_dtor(&fUIPowerArmorGeometry_TranslateZ_2);
}
}   // namespace ns_atexit_fUIPowerArmorGeometry_TranslateZ

// @f4 0x142bf2290
namespace ns_atexit_iHUDColorAltWarningR {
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
extern void* iHUDColorAltWarningR_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorAltWarningR:Interface" (the key of the setting at iHUDColorAltWarningR_2)
void DestroyINISetting_iHUDColorAltWarningR_Interface()
{
	iHUDColorAltWarningR_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorAltWarningR_2));
	Setting_dtor(&iHUDColorAltWarningR_2);
}
}   // namespace ns_atexit_iHUDColorAltWarningR

// @f4 0x142bf22d0
namespace ns_atexit_iHUDColorB {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* iHUDColorB_2;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorB:Interface" (the key of the setting at iHUDColorB_2)
void DestroyINIPrefSetting_iHUDColorB_Interface()
{
	iHUDColorB_2 = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorB_2));
	Setting_dtor(&iHUDColorB_2);
}
}   // namespace ns_atexit_iHUDColorB

// @f4 0x142bf2310
namespace ns_atexit_iHUDColorG {
class INIPrefSettingCollection;

// src: RTTI
template <class Collection>
class SettingT
{
public:
    // Only installs the vtable.
    SettingT() {}
    virtual void unk00();
};

struct Collection_142bf2310
{
    virtual void unk00();
    virtual void unk01();
    virtual void Add(SettingT<INIPrefSettingCollection>* setting); // slot 2
};

extern SettingT<INIPrefSettingCollection> iHUDColorG;
extern Collection_142bf2310*              SettingT_INIPrefSettingCollection_pCollection;

void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(SettingT<INIPrefSettingCollection>* setting);

// Start-up initialiser: constructs the setting and adds it to the INI preference collection.
void atexit_iHUDColorG()
{
    iHUDColorG.SettingT<INIPrefSettingCollection>::SettingT();
    SettingT_INIPrefSettingCollection_InitCollection();
    SettingT_INIPrefSettingCollection_pCollection->Add(&iHUDColorG);
    Setting_dtor(&iHUDColorG);
}
}   // namespace ns_atexit_iHUDColorG

// @f4 0x142bf2350
namespace ns_atexit_iHUDColorR {
class Setting;

// src: RTTI (INIPrefSettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INIPrefSettingCollection
{
public:
	virtual ~INIPrefSettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INIPrefSettingCollection* SettingT_INIPrefSettingCollection_pCollection;
extern void* iHUDColorR_2;
extern unsigned char SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorR:Interface" (the key of the setting at iHUDColorR_2)
void DestroyINIPrefSetting_iHUDColorR_Interface()
{
	iHUDColorR_2 = SettingT_INIPrefSettingCollection_vftable;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorR_2));
	Setting_dtor(&iHUDColorR_2);
}
}   // namespace ns_atexit_iHUDColorR

// @f4 0x142bf2410
namespace ns_atexit_iHUDColorWarningR {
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
extern void* iHUDColorWarningR_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iHUDColorWarningR:Interface" (the key of the setting at iHUDColorWarningR_2)
void DestroyINISetting_iHUDColorWarningR_Interface()
{
	iHUDColorWarningR_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iHUDColorWarningR_2));
	Setting_dtor(&iHUDColorWarningR_2);
}
}   // namespace ns_atexit_iHUDColorWarningR

// @f4 0x142bf2490
namespace ns_atexit_iHUDElementDisplayTimeShort {
class Setting;

void SettingT_GameSettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_GameSettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_GameSettingCollection_InitCollection();
        SettingT_GameSettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "iHUDElementDisplayTimeShort".
extern SettingT<GameSettingCollection> iHUDElementDisplayTimeShort_2;

// Exit-time destructor of the game setting "iHUDElementDisplayTimeShort".  src: STRING "iHUDElementDisplayTimeShort" (the setting's key)
void DestroyGameSetting_iHUDElementDisplayTimeShort()
{
    iHUDElementDisplayTimeShort_2.~SettingT();
}
}   // namespace ns_atexit_iHUDElementDisplayTimeShort
