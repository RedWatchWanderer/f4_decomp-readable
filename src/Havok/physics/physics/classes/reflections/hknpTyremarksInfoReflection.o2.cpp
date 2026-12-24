// Functions of Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11b60
namespace ns_init_hknpTyremarkPointClass {
extern unsigned char hknpTyremarkPointClass_Members[];
extern unsigned char hknpTyremarkPointClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarkPointClass()
{
    hkClass_ctor(hknpTyremarkPointClass, "hknpTyremarkPoint", 0, 32, 0, 0, 0, 0, hknpTyremarkPointClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpTyremarkPointClass

// @f4 0x142b11bc0
namespace ns_init_hknpTyremarksInfoClass {
extern unsigned char hknpTyremarksInfoClass_Members[];
extern unsigned char hknpTyremarksInfoClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksInfoClass()
{
    hkClass_ctor(hknpTyremarksInfoClass, "hknpTyremarksInfo", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hknpTyremarksInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpTyremarksInfoClass

// @f4 0x142b11c30
namespace ns_init_hknpTyremarksInfoTypeInfo {
extern uint64_t hknpTyremarksInfoTypeInfo_m_size;
extern const char* hknpTyremarksInfoTypeInfo;
extern void* hknpTyremarksInfoTypeInfo_m_vtable;
extern const char* hknpTyremarksInfoTypeInfo_m_scopedName;
extern void (*hknpTyremarksInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTyremarksInfoTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpTyremarksInfo();
void finishLoadedObjecthknpTyremarksInfo();
void cleanupLoadedObjecthknpTyremarksInfo();

// Fills a global class descriptor record.
void init_hknpTyremarksInfoTypeInfo()
{
    void* parent = getVtablehknpTyremarksInfo();
    hknpTyremarksInfoTypeInfo_m_size = 0x28;
    hknpTyremarksInfoTypeInfo = "hknpTyremarksInfo";
    hknpTyremarksInfoTypeInfo_m_scopedName = "!hknpTyremarksInfo";
    hknpTyremarksInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTyremarksInfo;
    hknpTyremarksInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTyremarksInfo;
    hknpTyremarksInfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpTyremarksInfoTypeInfo

// @f4 0x142b11c90
namespace ns_init_hknpTyremarksWheelClass {
extern unsigned char hknpTyremarksWheelClass_Members[];
extern unsigned char hknpTyremarksWheelClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksWheelClass()
{
    hkClass_ctor(hknpTyremarksWheelClass, "hknpTyremarksWheel", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hknpTyremarksWheelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpTyremarksWheelClass

// @f4 0x142b11d00
namespace ns_init_hknpTyremarksWheelTypeInfo {
extern uint64_t hknpTyremarksWheelTypeInfo_m_size;
extern const char* hknpTyremarksWheelTypeInfo;
extern void* hknpTyremarksWheelTypeInfo_m_vtable;
extern const char* hknpTyremarksWheelTypeInfo_m_scopedName;
extern void (*hknpTyremarksWheelTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTyremarksWheelTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpTyremarksWheel();
void finishLoadedObjecthknpTyremarksWheel();
void cleanupLoadedObjecthknpTyremarksWheel();

// Fills a global class descriptor record.
void init_hknpTyremarksWheelTypeInfo()
{
    void* parent = getVtablehknpTyremarksWheel();
    hknpTyremarksWheelTypeInfo_m_size = 0x28;
    hknpTyremarksWheelTypeInfo = "hknpTyremarksWheel";
    hknpTyremarksWheelTypeInfo_m_scopedName = "!hknpTyremarksWheel";
    hknpTyremarksWheelTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTyremarksWheel;
    hknpTyremarksWheelTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTyremarksWheel;
    hknpTyremarksWheelTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpTyremarksWheelTypeInfo
