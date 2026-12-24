// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aeacb0
namespace ns_init_hkxAnimatedQuaternionClass {
extern unsigned char hkxAnimatedQuaternionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedQuaternionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedQuaternionClass()
{
    hkClass_ctor(hkxAnimatedQuaternionClass, "hkxAnimatedQuaternion", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxAnimatedQuaternionClass_Members, 1, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxAnimatedQuaternionClass

// @f4 0x142aead20
namespace ns_init_hkxAnimatedQuaternionTypeInfo {
// src: Havok 2014 SDK (class name hkxAnimatedQuaternion)
// Static records of the hkxAnimatedQuaternion class: name, memory-tracker name, value, and object size.
extern const char* hkxAnimatedQuaternionTypeInfo;
extern const char* hkxAnimatedQuaternionTypeInfo_m_scopedName;
extern void* hkxAnimatedQuaternionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxAnimatedQuaternionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxAnimatedQuaternionTypeInfo_m_vtable;
extern int64_t hkxAnimatedQuaternionTypeInfo_m_size;
extern char finishLoadedObjecthkxAnimatedQuaternion;
extern char cleanupLoadedObjecthkxAnimatedQuaternion;
void* getVtablehkxAnimatedQuaternion(void);

// Fills the static class record for hkxAnimatedQuaternion (32-byte object).
void init_hkxAnimatedQuaternionTypeInfo(void) {
  void* parent = getVtablehkxAnimatedQuaternion();
  hkxAnimatedQuaternionTypeInfo_m_size = 0x20;
  hkxAnimatedQuaternionTypeInfo = "hkxAnimatedQuaternion";
  hkxAnimatedQuaternionTypeInfo_m_scopedName = "!hkxAnimatedQuaternion";
  hkxAnimatedQuaternionTypeInfo_m_finishLoadedObjectFunction = &finishLoadedObjecthkxAnimatedQuaternion;
  hkxAnimatedQuaternionTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthkxAnimatedQuaternion;
  hkxAnimatedQuaternionTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkxAnimatedQuaternionTypeInfo
