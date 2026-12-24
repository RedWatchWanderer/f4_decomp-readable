// Functions of bsanimation/BSRagdollUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae13d0
namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpRagdollScaledSkeletonClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpRagdollScaledSkeletonClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpRagdollScaledSkeletonClass()
{
    hkClass_ctor(&hkbnpRagdollScaledSkeletonClass_sInstance, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpRagdollScaledSkeletonClass_sInstance

// @f4 0x142ae1430
namespace ns_init_hkbnpRagdollSkeletonRemapDataClass_sInstance {
struct HKClass;
struct HKClassEnum;
struct HKClassMember;

// Fills in a class description in place.
// src: reasoned name (twin of 0x142b01ea0 RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane)
extern void hkClass_ctor(HKClass* self, const char* name, const HKClass* parent, int objectSize,
                          const HKClass** interfaces, int numInterfaces,
                          const HKClassEnum* enums, int numEnums,
                          const HKClassMember* members, int numMembers,
                          const void* defaults, const HKClass* attributes,
                          int flags, int version);

// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
extern HKClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

// Registers the ragdoll skeleton remap class description with the class registry.
// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
void RegisterHkClass_hkbnpRagdollSkeletonRemapDataClass()
{
    hkClass_ctor(&hkbnpRagdollSkeletonRemapDataClass_sInstance, "hkbnpRagdollSkeletonRemapDataClass", 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpRagdollSkeletonRemapDataClass_sInstance

// @f4 0x142ae1490
namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpSerializedRagdollInterfaceClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpSerializedRagdollInterfaceClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpSerializedRagdollInterfaceClass()
{
    hkClass_ctor(&hkbnpSerializedRagdollInterfaceClass_sInstance, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbnpSerializedRagdollInterfaceClass_sInstance
