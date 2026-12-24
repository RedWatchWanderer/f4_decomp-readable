// Functions of Havok/behavior/behavior/classes/reflections/hkbFootIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5080
namespace ns_init_hkbFootIkDriverInfoClass {
extern const unsigned char hkbFootIkDriverInfoClass_Members[];
extern const unsigned char hkbFootIkDriverInfo_Default[];
extern const char string_1625[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbFootIkDriverInfoClass[];

void hkClass_ctor(
    void *result,
    const char *className,
    const void *parentClass,
    int objectSizeInBytes,
    const void *implementedInterfaces,
    int numImplementedInterfaces,
    const void *declaredEnums,
    int numDeclaredEnums,
    const void *declaredMembers,
    int numDeclaredMembers,
    const void *defaults,
    const void *attributes,
    uint32_t flags,
    uint32_t version);

void init_hkbFootIkDriverInfoClass(void)
{
    hkClass_ctor(
        hkbFootIkDriverInfoClass,
        string_1625,
        hkReferencedObjectClass_2,
        72,
        nullptr,
        0,
        nullptr,
        0,
        hkbFootIkDriverInfoClass_Members,
        13,
        hkbFootIkDriverInfo_Default,
        nullptr,
        0,
        1u);
}
}   // namespace ns_init_hkbFootIkDriverInfoClass

// @f4 0x142ae50f0
namespace ns_init_hkbFootIkDriverInfoLegClass {
extern unsigned char hkbFootIkDriverInfo_LegClass_Members[];
extern const char hkbFootIkDriverInfoLeg_Default[];
extern unsigned char hkbFootIkDriverInfoLegClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkDriverInfoLegClass()
{
    hkClass_ctor(hkbFootIkDriverInfoLegClass, "hkbFootIkDriverInfoLeg", 0, 80, 0, 0, 0, 0, hkbFootIkDriverInfo_LegClass_Members, 14, hkbFootIkDriverInfoLeg_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbFootIkDriverInfoLegClass

// @f4 0x142ae5160
namespace ns_init_hkbFootIkDriverInfoTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbFootIkDriverInfo();
void finishLoadedObjecthkbFootIkDriverInfo();
void cleanupLoadedObjecthkbFootIkDriverInfo();

extern const char* hkbFootIkDriverInfoTypeInfo;
extern const char* hkbFootIkDriverInfoTypeInfo_m_scopedName;
extern void (*hkbFootIkDriverInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbFootIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbFootIkDriverInfoTypeInfo_m_vtable;
extern uint64_t hkbFootIkDriverInfoTypeInfo_m_size;

void init_hkbFootIkDriverInfoTypeInfo()
{
    void* parent = getVtablehkbFootIkDriverInfo();
    hkbFootIkDriverInfoTypeInfo_m_size = 0x48;
    hkbFootIkDriverInfoTypeInfo = "hkbFootIkDriverInfo";
    hkbFootIkDriverInfoTypeInfo_m_scopedName = "!hkbFootIkDriverInfo";
    hkbFootIkDriverInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbFootIkDriverInfo;
    hkbFootIkDriverInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbFootIkDriverInfo;
    hkbFootIkDriverInfoTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbFootIkDriverInfoTypeInfo
