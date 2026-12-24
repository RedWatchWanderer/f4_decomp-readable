// Functions of Havok/behavior/utilities/classes/reflections/hkbPinBonesGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04dd0
namespace ns_init_hkbPinBonesGeneratorClass {
extern unsigned char hkbPinBonesGeneratorClass_Members[];
extern unsigned char hkbPinBonesGenerator_Default[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbPinBonesGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbPinBonesGeneratorClass()
{
    hkClass_ctor(hkbPinBonesGeneratorClass, "hkbPinBonesGenerator", hkbGeneratorClass, 168, 0, 0, 0, 0, hkbPinBonesGeneratorClass_Members, 4, hkbPinBonesGenerator_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbPinBonesGeneratorClass

// @f4 0x142b04e40
namespace ns_init_hkbPinBonesGeneratorTypeInfo {
// dynamic initializer for 'hkbPinBonesGeneratorTypeInfo' // src: PDB 1.10.155

extern const char string_2094[];  // "hkbPinBonesGenerator"
extern const char string_2095[];  // "!hkbPinBonesGenerator"
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_2;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_scopedName;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbPinBonesGeneratorTypeInfo_m_size;

extern unsigned __int64 __fastcall getVtablehkbPinBonesGenerator_hkbPinBonesGeneratorReflection(void);  // getVtablehkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall finishLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection(void*, int);  // finishLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155
extern void __fastcall cleanupLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection(void*);  // cleanupLoadedObjecthkbPinBonesGenerator // src: PDB 1.10.155

unsigned __int64 __fastcall init_hkbPinBonesGeneratorTypeInfo(void)
{
    unsigned __int64 vtable = getVtablehkbPinBonesGenerator_hkbPinBonesGeneratorReflection();
    hkbPinBonesGeneratorTypeInfo_m_size = 0xa8;
    hkbPinBonesGeneratorTypeInfo_2 = (unsigned __int64)string_2094;
    hkbPinBonesGeneratorTypeInfo_m_vtable = vtable;
    hkbPinBonesGeneratorTypeInfo_m_scopedName = (unsigned __int64)string_2095;
    hkbPinBonesGeneratorTypeInfo_m_finishLoadedObjectFunction = (unsigned __int64)&finishLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection;
    hkbPinBonesGeneratorTypeInfo_m_cleanupLoadedObjectFunction = (unsigned __int64)&cleanupLoadedObjecthkbPinBonesGenerator_hkbPinBonesGeneratorReflection;
    return vtable;
}
}   // namespace ns_init_hkbPinBonesGeneratorTypeInfo
