// Functions of bshavok/bhkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00760
namespace ns_atexit_LocalProcessA {
// Stand-in (Q5 flagged until include/ has the class).
class Obj {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void*, uint32_t);
};

extern Obj hkContainerHeapAllocator_s_alloc;
extern void* LocalProcessA;
extern uint32_t LocalProcessA_m_size;
extern uint32_t LocalProcessA_m_capacityAndFlags;

void atexit_LocalProcessA()
{
    uint32_t v = LocalProcessA_m_capacityAndFlags;
    LocalProcessA_m_size = 0;
    if ((int)v >= 0) {
        Obj* gp = &hkContainerHeapAllocator_s_alloc;
        gp->Slot4(LocalProcessA, (v & 0x3fffffff) * 8);
    }
    LocalProcessA = 0;
    LocalProcessA_m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_atexit_LocalProcessA

// @f4 0x142c007c0
namespace ns_atexit_bhavokDebugS {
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
extern void* bhavokDebugS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void DestroyINISetting_bHavokDebug_HAVOK()
{
	bhavokDebugS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhavokDebugS));
	Setting_dtor(&bhavokDebugS);
}
}   // namespace ns_atexit_bhavokDebugS

// @f4 0x142c00800
namespace ns_atexit_bregisterAllVDBViewersS {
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
extern void* bregisterAllVDBViewersS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void DestroyINISetting_bRegisterAllVDBViewers_HAVOK()
{
	bregisterAllVDBViewersS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bregisterAllVDBViewersS));
	Setting_dtor(&bregisterAllVDBViewersS);
}
}   // namespace ns_atexit_bregisterAllVDBViewersS

// @f4 0x142c00840
namespace ns_atexit_bshowDisabledAsserts {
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
extern void* bshowDisabledAsserts_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts_2)
void DestroyINISetting_bshowDisabledAsserts_HAVOK()
{
	bshowDisabledAsserts_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bshowDisabledAsserts_2));
	Setting_dtor(&bshowDisabledAsserts_2);
}
}   // namespace ns_atexit_bshowDisabledAsserts
