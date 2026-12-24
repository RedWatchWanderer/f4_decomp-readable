// Functions of bspathfinding/BSPathingSearchParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x142562420
namespace ns_BSPathingSearchParameters_ctor {
// The two floats and the word below come from shared game data; the trailing
// word is a fixed discriminator value of eight.
extern float fDefaultPreferredFactorC_uValue_str;
extern float fDefaultTangentSmoothingFactorC_uValue_str;
extern uint16_t iDefaultRetryCountC_uValue_str;

struct InitRecord {
    float first;
    float second;
    uint16_t tag;
    uint16_t discriminator;
};

InitRecord* BSPathingSearchParameters_ctor(InitRecord* record) {
    record->first = fDefaultPreferredFactorC_uValue_str;
    record->second = fDefaultTangentSmoothingFactorC_uValue_str;
    record->tag = iDefaultRetryCountC_uValue_str;
    record->discriminator = 8;
    return record;
}
}   // namespace ns_BSPathingSearchParameters_ctor

// @f4 0x142562460
namespace ns_BSPathingSearchParameters_Write {
struct Cls {
    float f00;
    float f04;
    uint16_t u08;
    uint16_t u0a;
};

extern "C" void BSPathingSearchParameters_Write(Cls* self, void* obj)
{
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn8)(void*, float);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f00);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn8>(vtable[1])(obj, self->f04);
    vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Fn30)(void*, uint16_t);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u08);
    vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<Fn30>(vtable[6])(obj, self->u0a);
}
}   // namespace ns_BSPathingSearchParameters_Write

// @f4 0x1425624c0
namespace ns_BSPathingSearchParameters_Read {
struct Cls {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
};

extern "C" void BSPathingSearchParameters_Read(Cls* self, void* reader)
{
    void** vtable = *reinterpret_cast<void***>(reader);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    reinterpret_cast<Fn8>(vtable[1])(reader, self);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn8>(vtable[1])(reader, &self->unk04);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk08);
    vtable = *reinterpret_cast<void***>(reader);
    reinterpret_cast<Fn30>(vtable[6])(reader, &self->unk0a);
}
}   // namespace ns_BSPathingSearchParameters_Read

// @f4 0x142b404f0
namespace ns_init_iDefaultRetryCountC {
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
extern Setting iDefaultRetryCountC;   // INISetting "iDefaultRetryCount:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iDefaultRetryCountC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iDefaultRetryCount:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at iDefaultRetryCountC)
void InitINISetting_iDefaultRetryCount_Pathfinding()
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iDefaultRetryCountC);
    etMemContextS_2 = uiSaved;
    atexit_atonexit(atexit_iDefaultRetryCountC);
}
}   // namespace ns_init_iDefaultRetryCountC

// @f4 0x142c04000
namespace ns_atexit_fDefaultPreferredFactorC {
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
extern void* fDefaultPreferredFactorC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultPreferredFactor:Pathfinding" (the key of the setting at fDefaultPreferredFactorC)
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding()
{
	fDefaultPreferredFactorC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fDefaultPreferredFactorC));
	Setting_dtor(&fDefaultPreferredFactorC);
}
}   // namespace ns_atexit_fDefaultPreferredFactorC

// @f4 0x142c04080
namespace ns_atexit_iDefaultRetryCountC {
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
extern void* iDefaultRetryCountC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iDefaultRetryCount:Pathfinding" (the key of the setting at iDefaultRetryCountC)
void DestroyINISetting_iDefaultRetryCount_Pathfinding()
{
	iDefaultRetryCountC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iDefaultRetryCountC));
	Setting_dtor(&iDefaultRetryCountC);
}
}   // namespace ns_atexit_iDefaultRetryCountC
