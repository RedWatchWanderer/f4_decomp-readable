// Functions of Havok/geometry/internal/classes/reflections/InternalhkcdStaticTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7a30
namespace ns_init_hkcdStaticTreeDefaultTreeStorage32Class {
// Class-descriptor constructor: (this, name, parent, objectSize, interfaces, numInterfaces,
// enums, numEnums, members, numMembers, defaults, attributes, flags, version).
void hkClass_ctor(void* self, const char* name, void* parent, int objectSize,
                   const void* interfaces, int numInterfaces,
                   const void* enums, int numEnums,
                   const void* members, int numMembers,
                   const void* defaults, const void* attributes,
                   uint32_t flags, uint32_t version);

extern uint8_t hkcdStaticTreeDefaultTreeStorage32Class[];
extern uint8_t hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class[];

// src: reasoned name unknown; kept as the placeholder.
// Static initializer for the hkcdStaticTreeDefaultTreeStorage32 class descriptor.
void init_hkcdStaticTreeDefaultTreeStorage32Class()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage32Class, "hkcdStaticTreeDefaultTreeStorage32", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage32Class

// @f4 0x142ae7a90
namespace ns_init_hkcdStaticTreeDefaultTreeStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDefaultTreeStorage4Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage4()
{
    hkClass_ctor(&hkcdStaticTreeDefaultTreeStorage4Class, "hkcdStaticTreeDefaultTreeStorage4", &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage4Class

// @f4 0x142ae7af0
namespace ns_init_hkcdStaticTreeDefaultTreeStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeDefaultTreeStorage5Class;
extern const hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeDefaultTreeStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeDefaultTreeStorage5()
{
    hkClass_ctor(&hkcdStaticTreeDefaultTreeStorage5Class, "hkcdStaticTreeDefaultTreeStorage5", &hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, 0x30, 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage5Class

// @f4 0x142ae7b50
namespace ns_init_hkcdStaticTreeDefaultTreeStorage6Class {
extern "C" char hkcdStaticTreeDefaultTreeStorage6Class[];
extern "C" char hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class[];

void hkClass_ctor(void* object, const char* name, const void* parent, int objectSize,
                   const void* p5, int p6, const void* p7, int p8, const void* p9, int p10,
                   const void* p11, const void* p12, int p13, int p14);

// src: reasoned name — the class registration string "hkcdStaticTreeDefaultTreeStorage6"
// and the name/parent/object-size fields hkClass_ctor stores.
void hkClassInit_hkcdStaticTreeDefaultTreeStorage6()
{
    hkClass_ctor(hkcdStaticTreeDefaultTreeStorage6Class, "hkcdStaticTreeDefaultTreeStorage6", hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class, 0x30,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeDefaultTreeStorage6Class

// @f4 0x142ae7bb0
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class;
extern hkClass hkcdStaticTreeDynamicStorage32Class;
extern const hkClassMember hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32"); named like the bound
// hkClassInit_ siblings (hkClassInit_hkcdStaticTreeDefaultTreeStorage6 just before it)
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32", &hkcdStaticTreeDynamicStorage32Class, 0x30,
                  0, 0, 0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage32Class

// @f4 0x142ae7c20
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class;
extern const hkClass hkcdStaticTreeDynamicStorage4Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4", &hkcdStaticTreeDynamicStorage4Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage4Class

// @f4 0x142ae7c90
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class;
extern const hkClass hkcdStaticTreeDynamicStorage5Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5", &hkcdStaticTreeDynamicStorage5Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage5Class

// @f4 0x142ae7d00
namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class;
extern const hkClass hkcdStaticTreeDynamicStorage6Class;
extern hkClassMember const hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6"); named like the bound hkClassInit_ siblings
void hkClassInit_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6()
{
    hkClass_ctor(&hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class, "hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6", &hkcdStaticTreeDynamicStorage6Class, 0x30, 0, 0,
                  0, 0, hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6_typenameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdStaticTreeTreehkcdStaticTreeDynamicStorage6Class
