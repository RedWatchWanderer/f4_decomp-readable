// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b11e90
namespace ns_init_hknpVehicleDefaultAerodynamicsClass {
extern unsigned char hknpVehicleDefaultAerodynamicsClass_Members[];
extern unsigned char hknpVehicleAerodynamicsClass[];
extern unsigned char hknpVehicleDefaultAerodynamicsClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAerodynamicsClass()
{
    hkClass_ctor(hknpVehicleDefaultAerodynamicsClass, "hknpVehicleDefaultAerodynamics", hknpVehicleAerodynamicsClass, 48, 0, 0, 0, 0, hknpVehicleDefaultAerodynamicsClass_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultAerodynamicsClass

// @f4 0x142b11f00
namespace ns_init_hknpVehicleDefaultAerodynamicsTypeInfo {
extern const char string_2264[];  // "hknpVehicleDefaultAerodynamics"
extern const char string_2265[];  // "!hknpVehicleDefaultAerodynamics"
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_scopedName;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_finishLoadedObjectFunction;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_cleanupLoadedObjectFunction;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_size;

extern void *getVtablehknpVehicleDefaultAerodynamics(void);
extern void finishLoadedObjecthknpVehicleDefaultAerodynamics(void *obj, int size);
extern void cleanupLoadedObjecthknpVehicleDefaultAerodynamics(void *obj);

void *init_hknpVehicleDefaultAerodynamicsTypeInfo(void)
{
  void *vtable = getVtablehknpVehicleDefaultAerodynamics();
  hknpVehicleDefaultAerodynamicsTypeInfo_m_size = 0x30;
  hknpVehicleDefaultAerodynamicsTypeInfo = (unsigned __int64)string_2264;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_vtable = (unsigned __int64)vtable;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_scopedName = (unsigned __int64)string_2265;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_finishLoadedObjectFunction = (unsigned __int64)finishLoadedObjecthknpVehicleDefaultAerodynamics;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_cleanupLoadedObjectFunction = (unsigned __int64)cleanupLoadedObjecthknpVehicleDefaultAerodynamics;
  return vtable;
}
}   // namespace ns_init_hknpVehicleDefaultAerodynamicsTypeInfo
