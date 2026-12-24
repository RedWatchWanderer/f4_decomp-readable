// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afbd40
namespace ns_init_hkbEventRangeDataArrayClass {
extern unsigned char hkbEventRangeDataArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventRangeDataArrayClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventRangeDataArrayClass()
{
    hkClass_ctor(hkbEventRangeDataArrayClass, "hkbEventRangeDataArray", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventRangeDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventRangeDataArrayClass

// @f4 0x142afbdb0
namespace ns_init_hkbEventRangeDataArrayTypeInfo {
void finishLoadedObjecthkbEventRangeDataArray(void* object);
void cleanupLoadedObjecthkbEventRangeDataArray(void* object);
void* getVtablehkbEventRangeDataArray();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbEventRangeDataArrayTypeInfo;

// Registers the Havok type info for hkbEventRangeDataArray (src: STRING "hkbEventRangeDataArray").
void init_hkbEventRangeDataArrayTypeInfo()
{
    void* classInfo = getVtablehkbEventRangeDataArray();
    hkbEventRangeDataArrayTypeInfo.name = "hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.scopedName = "!hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.finishLoaded = finishLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.classInfo = classInfo;
    hkbEventRangeDataArrayTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkbEventRangeDataArrayTypeInfo

// @f4 0x142afbe10
namespace ns_init_hkbEventRangeDataClass {
extern unsigned char hkbEventRangeDataEnums[];
extern unsigned char hkbEventRangeData_Default[];
extern unsigned char hkbEventRangeDataClass_Members[];
extern unsigned char hkbEventRangeDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventRangeDataClass()
{
    hkClass_ctor(hkbEventRangeDataClass, "hkbEventRangeData", 0, 32, 0, 0, hkbEventRangeDataEnums, 1, hkbEventRangeDataClass_Members, 3, hkbEventRangeData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventRangeDataClass

// @f4 0x142afbe80
namespace ns_init_hkbEventRangeDataClass_Members {
extern uint64_t hkbEventRangeDataEventRangeModeEnum;
extern uint64_t hkbEventRangeDataClass_Members_2_m_enum;

void init_hkbEventRangeDataClass_Members()
{
    hkbEventRangeDataClass_Members_2_m_enum = hkbEventRangeDataEventRangeModeEnum;
}
}   // namespace ns_init_hkbEventRangeDataClass_Members

// @f4 0x142afbe90
namespace ns_init_hkbEventsFromRangeModifierClass {
extern unsigned char hkbEventsFromRangeModifier_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbEventsFromRangeModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierClass, "hkbEventsFromRangeModifier", hkbModifierClass_2, 120, 0, 0, 0, 0, hkbEventsFromRangeModifier_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventsFromRangeModifierClass

// @f4 0x142afbf00
namespace ns_init_hkbEventsFromRangeModifierTypeInfo {
extern const char* hkbEventsFromRangeModifierTypeInfo;
extern const char* hkbEventsFromRangeModifierTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifier();
void finishLoadedObjecthkbEventsFromRangeModifier(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifier(void* apObject);

void init_hkbEventsFromRangeModifierTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifier();
	hkbEventsFromRangeModifierTypeInfo = "hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_scopedName = "!hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierTypeInfo_m_size = 0x78;
}
}   // namespace ns_init_hkbEventsFromRangeModifierTypeInfo
