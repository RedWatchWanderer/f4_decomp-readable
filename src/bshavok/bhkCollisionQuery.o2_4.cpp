// Functions of bshavok/bhkCollisionQuery in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142c00480
namespace ns_atexit_ClosestRequestA {
struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    RefObject* object;
    uint8_t unk08[0x48];
};

extern Slot ClosestResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_ClosestRequestA()
{
    int remaining = 0xff;
    Slot* slot = &ClosestResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        RefObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_ClosestRequestA

// @f4 0x142c00500
namespace ns_atexit_RayCastRequestA {
struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    RefObject* object;
    uint8_t unk08[0x48];
};

extern Slot RayCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_RayCastRequestA()
{
    int remaining = 0xff;
    Slot* slot = &RayCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        RefObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_RayCastRequestA

// @f4 0x142c00580
namespace ns_atexit_ShapeCastRequestA {
struct RefObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void release() = 0;
    uint16_t refCount;
    uint16_t flags;
};

struct Slot
{
    RefObject* object;
    uint8_t unk08[0x48];
};

extern Slot ShapeCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;

void atexit_ShapeCastRequestA()
{
    int remaining = 0xff;
    Slot* slot = &ShapeCastResultA_0_m_queryBodyInfo_m_shapeUserData_m_storage;
    do
    {
        RefObject* object = slot[-1].object;
        --slot;
        if (object != 0 && object->flags != 0)
        {
            for (;;)
            {
                uint32_t oldValue = *(uint32_t*)&object->refCount;
                uint32_t difference = (oldValue - 1) ^ oldValue;
                uint32_t newValue = oldValue ^ (difference & 0xffffu);
                if (_InterlockedCompareExchange(reinterpret_cast<long*>(&object->refCount), static_cast<long>(newValue), static_cast<long>(oldValue)) == static_cast<long>(oldValue))
                {
                    if (static_cast<uint16_t>(newValue) == 0)
                        object->release();
                    break;
                }
            }
        }
        --remaining;
        slot->object = 0;
    } while (remaining >= 0);
}
}   // namespace ns_atexit_ShapeCastRequestA

// @f4 0x142c00600
namespace ns_atexit_bDrawVDBClosestResults {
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
extern void* bDrawVDBClosestResults_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBClosestResults:CollisionQuery" (the key of the setting at bDrawVDBClosestResults_2)
void DestroyINISetting_bDrawVDBClosestResults_CollisionQuery()
{
	bDrawVDBClosestResults_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawVDBClosestResults_2));
	Setting_dtor(&bDrawVDBClosestResults_2);
}
}   // namespace ns_atexit_bDrawVDBClosestResults

// @f4 0x142c00640
namespace ns_atexit_bDrawVDBContactResults {
struct IniSetting
{
    const void* dispatch;
};

struct IniSettingCollection
{
    virtual void Destroy();
    virtual bool Register(IniSetting* setting);
    virtual bool Unregister(IniSetting* setting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern IniSetting bDrawVDBContactResults_2;
extern IniSettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(IniSetting* setting);

void atexit_bDrawVDBContactResults()
{
    bDrawVDBContactResults_2.dispatch = SettingT_INISettingCollection_vftable;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Unregister(&bDrawVDBContactResults_2);
    return Setting_dtor(&bDrawVDBContactResults_2);
}
}   // namespace ns_atexit_bDrawVDBContactResults

// @f4 0x142c00680
namespace ns_atexit_bDrawVDBRaycastResults {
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
extern void* bDrawVDBRaycastResults_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bDrawVDBRaycastResults:CollisionQuery" (the key of the setting at bDrawVDBRaycastResults_2)
void DestroyINISetting_bDrawVDBRaycastResults_CollisionQuery()
{
	bDrawVDBRaycastResults_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bDrawVDBRaycastResults_2));
	Setting_dtor(&bDrawVDBRaycastResults_2);
}
}   // namespace ns_atexit_bDrawVDBRaycastResults

// @f4 0x142c006c0
namespace ns_atexit_bForceToPPU {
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
extern void* bForceToPPU_2;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bForceToPPU:CollisionQuery" (the key of the setting at bForceToPPU_2)
void DestroyINISetting_bForceToPPU_CollisionQuery()
{
	bForceToPPU_2 = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bForceToPPU_2));
	Setting_dtor(&bForceToPPU_2);
}
}   // namespace ns_atexit_bForceToPPU
