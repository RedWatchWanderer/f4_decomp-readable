// Functions of game/interface/UI3DSceneManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x142acf9d0
namespace ns_init_UI3DSceneManager_fBookLightDimmerValue {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightDimmerValue;
void DestroyINISetting_fBookLightDimmerValue_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightDimmerValue:Interface"
void InitINISetting_fBookLightDimmerValue_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightDimmerValue, 1.75f);
    atexit_atonexit(DestroyINISetting_fBookLightDimmerValue_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightDimmerValue

// @f4 0x142acfa40
namespace ns_init_UI3DSceneManager_fBookLightRadius {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightRadius;
void DestroyINISetting_fBookLightRadius_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightRadius:Interface"
void InitINISetting_fBookLightRadius_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightRadius, 400.0f);
    atexit_atonexit(DestroyINISetting_fBookLightRadius_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightRadius

// @f4 0x142acfab0
namespace ns_init_UI3DSceneManager_fBookLightX {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightX;
void DestroyINISetting_fBookLightX_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightX:Interface"
void InitINISetting_fBookLightX_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightX, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightX_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightX

// @f4 0x142acfb20
namespace ns_init_UI3DSceneManager_fBookLightY {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightY;
void DestroyINISetting_fBookLightY_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightY:Interface"
void InitINISetting_fBookLightY_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightY, 350.0f);
    atexit_atonexit(DestroyINISetting_fBookLightY_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightY

// @f4 0x142acfb90
namespace ns_init_UI3DSceneManager_fBookLightZ {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting UI3DSceneManager_fBookLightZ;
void DestroyINISetting_fBookLightZ_Interface();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fBookLightZ:Interface"
void InitINISetting_fBookLightZ_Interface()
{
    INISettingCollection::Register(&UI3DSceneManager_fBookLightZ, 100.0f);
    atexit_atonexit(DestroyINISetting_fBookLightZ_Interface);
}
}   // namespace ns_init_UI3DSceneManager_fBookLightZ

// @f4 0x142bf57c0
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorB {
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
extern void* UI3DSceneManager_fBookLight2DiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorB)
void DestroyINISetting_fBookLight2DiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorB);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorB

// @f4 0x142bf5800
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorG {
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
extern void* UI3DSceneManager_fBookLight2DiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DiffuseColorG)
void DestroyINISetting_fBookLight2DiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLight2DiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorG);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorG

// @f4 0x142bf5840
namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR {
extern "C" {
extern uint64_t UI3DSceneManager_fBookLight2DiffuseColorR;
extern void** SettingT_INISettingCollection_pCollection;
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* obj);
}

class INISettingCollection {};
template <class T> class SettingT {
public:
    virtual void Unk0() {}
};
template class SettingT<INISettingCollection>;

// atexit_UI3DSceneManager_fBookLight2DiffuseColorR: initialize the global INI setting object.
void atexit_UI3DSceneManager_fBookLight2DiffuseColorR()
{
    SettingT<INISettingCollection> obj;
    UI3DSceneManager_fBookLight2DiffuseColorR = *(uint64_t*)&obj;
    SettingT_INISettingCollection_InitCollection();
    void** reg = (void**)SettingT_INISettingCollection_pCollection;
    void** vt = (void**)reg[0];
    ((void(__fastcall*)(void*, void*))vt[2])(reg, &UI3DSceneManager_fBookLight2DiffuseColorR);
    Setting_dtor(&UI3DSceneManager_fBookLight2DiffuseColorR);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DiffuseColorR

// @f4 0x142bf5880
namespace ns_atexit_UI3DSceneManager_fBookLight2DimmerValue {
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
extern void* UI3DSceneManager_fBookLight2DimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2DimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLight2DimmerValue)
void DestroyINISetting_fBookLight2DimmerValue_Interface()
{
	UI3DSceneManager_fBookLight2DimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2DimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLight2DimmerValue);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2DimmerValue

// @f4 0x142bf58c0
namespace ns_atexit_UI3DSceneManager_fBookLight2Radius {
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
extern void* UI3DSceneManager_fBookLight2Radius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Radius:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Radius)
void DestroyINISetting_fBookLight2Radius_Interface()
{
	UI3DSceneManager_fBookLight2Radius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Radius));
	Setting_dtor(&UI3DSceneManager_fBookLight2Radius);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Radius

// @f4 0x142bf5900
namespace ns_atexit_UI3DSceneManager_fBookLight2X {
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
extern void* UI3DSceneManager_fBookLight2X;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2X:Interface" (the key of the setting at UI3DSceneManager_fBookLight2X)
void DestroyINISetting_fBookLight2X_Interface()
{
	UI3DSceneManager_fBookLight2X = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2X));
	Setting_dtor(&UI3DSceneManager_fBookLight2X);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2X

// @f4 0x142bf5940
namespace ns_atexit_UI3DSceneManager_fBookLight2Y {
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
extern void* UI3DSceneManager_fBookLight2Y;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Y:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Y)
void DestroyINISetting_fBookLight2Y_Interface()
{
	UI3DSceneManager_fBookLight2Y = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Y));
	Setting_dtor(&UI3DSceneManager_fBookLight2Y);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Y

// @f4 0x142bf5980
namespace ns_atexit_UI3DSceneManager_fBookLight2Z {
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
extern void* UI3DSceneManager_fBookLight2Z;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLight2Z:Interface" (the key of the setting at UI3DSceneManager_fBookLight2Z)
void DestroyINISetting_fBookLight2Z_Interface()
{
	UI3DSceneManager_fBookLight2Z = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLight2Z));
	Setting_dtor(&UI3DSceneManager_fBookLight2Z);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLight2Z

// @f4 0x142bf59c0
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorB {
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
extern void* UI3DSceneManager_fBookLightDiffuseColorB;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorB:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorB)
void DestroyINISetting_fBookLightDiffuseColorB_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorB = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorB));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorB);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorB

// @f4 0x142bf5a00
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorG {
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
extern void* UI3DSceneManager_fBookLightDiffuseColorG;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorG:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorG)
void DestroyINISetting_fBookLightDiffuseColorG_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorG = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorG));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorG);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorG

// @f4 0x142bf5a40
namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorR {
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
extern void* UI3DSceneManager_fBookLightDiffuseColorR;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDiffuseColorR:Interface" (the key of the setting at UI3DSceneManager_fBookLightDiffuseColorR)
void DestroyINISetting_fBookLightDiffuseColorR_Interface()
{
	UI3DSceneManager_fBookLightDiffuseColorR = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDiffuseColorR));
	Setting_dtor(&UI3DSceneManager_fBookLightDiffuseColorR);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDiffuseColorR

// @f4 0x142bf5a80
namespace ns_atexit_UI3DSceneManager_fBookLightDimmerValue {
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
extern void* UI3DSceneManager_fBookLightDimmerValue;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightDimmerValue:Interface" (the key of the setting at UI3DSceneManager_fBookLightDimmerValue)
void DestroyINISetting_fBookLightDimmerValue_Interface()
{
	UI3DSceneManager_fBookLightDimmerValue = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightDimmerValue));
	Setting_dtor(&UI3DSceneManager_fBookLightDimmerValue);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightDimmerValue

// @f4 0x142bf5ac0
namespace ns_atexit_UI3DSceneManager_fBookLightRadius {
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
extern void* UI3DSceneManager_fBookLightRadius;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightRadius:Interface" (the key of the setting at UI3DSceneManager_fBookLightRadius)
void DestroyINISetting_fBookLightRadius_Interface()
{
	UI3DSceneManager_fBookLightRadius = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightRadius));
	Setting_dtor(&UI3DSceneManager_fBookLightRadius);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightRadius

// @f4 0x142bf5b00
namespace ns_atexit_UI3DSceneManager_fBookLightX {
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
extern void* UI3DSceneManager_fBookLightX;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightX:Interface" (the key of the setting at UI3DSceneManager_fBookLightX)
void DestroyINISetting_fBookLightX_Interface()
{
	UI3DSceneManager_fBookLightX = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightX));
	Setting_dtor(&UI3DSceneManager_fBookLightX);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightX

// @f4 0x142bf5b40
namespace ns_atexit_UI3DSceneManager_fBookLightY {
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
extern void* UI3DSceneManager_fBookLightY;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightY:Interface" (the key of the setting at UI3DSceneManager_fBookLightY)
void DestroyINISetting_fBookLightY_Interface()
{
	UI3DSceneManager_fBookLightY = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightY));
	Setting_dtor(&UI3DSceneManager_fBookLightY);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightY

// @f4 0x142bf5b80
namespace ns_atexit_UI3DSceneManager_fBookLightZ {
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
extern void* UI3DSceneManager_fBookLightZ;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fBookLightZ:Interface" (the key of the setting at UI3DSceneManager_fBookLightZ)
void DestroyINISetting_fBookLightZ_Interface()
{
	UI3DSceneManager_fBookLightZ = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&UI3DSceneManager_fBookLightZ));
	Setting_dtor(&UI3DSceneManager_fBookLightZ);
}
}   // namespace ns_atexit_UI3DSceneManager_fBookLightZ
