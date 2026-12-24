// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdDynamicTreeMetricsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae97d0
namespace ns_init_hkcdDynamicTreeAnisotropicMetricClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeAnisotropicMetricClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeAnisotropicMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeAnisotropicMetric()
{
    hkClass_ctor(&hkcdDynamicTreeAnisotropicMetricClass, "hkcdDynamicTreeAnisotropicMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeAnisotropicMetricClass

// @f4 0x142ae9830
namespace ns_init_hkcdDynamicTreeBalanceMetricClass {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkcdDynamicTreeBalanceMetricClass;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicTreeBalanceMetric (no parent, no members, 1 byte).
void init_hkcdDynamicTreeBalanceMetricClass()
{
    hkClass_ctor(&hkcdDynamicTreeBalanceMetricClass, "hkcdDynamicTreeBalanceMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeBalanceMetricClass

// @f4 0x142ae9890
namespace ns_init_hkcdDynamicTreeCentroidMetricClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdDynamicTreeCentroidMetricClass;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdDynamicTreeCentroidMetric"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdDynamicTreeCentroidMetric()
{
    hkClass_ctor(&hkcdDynamicTreeCentroidMetricClass, "hkcdDynamicTreeCentroidMetric", 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdDynamicTreeCentroidMetricClass
