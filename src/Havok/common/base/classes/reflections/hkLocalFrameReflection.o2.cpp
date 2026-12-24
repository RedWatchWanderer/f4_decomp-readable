// Functions of Havok/common/base/classes/reflections/hkLocalFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5ba0
namespace ns_init_hkLocalFrameClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkLocalFrameClass;
extern const hkClass hkReferencedObjectClass_2;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkLocalFrame"); named like the bound hkClassInit_ siblings
void hkClassInit_hkLocalFrame()
{
    hkClass_ctor(&hkLocalFrameClass, "hkLocalFrame", &hkReferencedObjectClass_2, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkLocalFrameClass

// @f4 0x142ae5c00
namespace ns_init_hkLocalFrameGroupClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkLocalFrameGroupClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassMember const hkLocalFrameGroup_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkLocalFrameGroup"); named like the bound hkClassInit_ siblings
void hkClassInit_hkLocalFrameGroup()
{
    hkClass_ctor(&hkLocalFrameGroupClass, "hkLocalFrameGroup", &hkReferencedObjectClass_2, 0x18, 0, 0,
                  0, 0, hkLocalFrameGroup_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkLocalFrameGroupClass

// @f4 0x142ae5c70
namespace ns_init_hkLocalFrameGroupTypeInfo {
void finishLoadedObjecthkLocalFrameGroup(void* object);
void cleanupLoadedObjecthkLocalFrameGroup(void* object);
void* getVtablehkLocalFrameGroup_hkLocalFrameReflection();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkLocalFrameGroupTypeInfo;

// Registers the Havok type info for hkLocalFrameGroup (src: STRING "hkLocalFrameGroup").
void init_hkLocalFrameGroupTypeInfo()
{
    void* classInfo = getVtablehkLocalFrameGroup_hkLocalFrameReflection();
    hkLocalFrameGroupTypeInfo.name = "hkLocalFrameGroup";
    hkLocalFrameGroupTypeInfo.scopedName = "!hkLocalFrameGroup";
    hkLocalFrameGroupTypeInfo.finishLoaded = finishLoadedObjecthkLocalFrameGroup;
    hkLocalFrameGroupTypeInfo.cleanupLoaded = cleanupLoadedObjecthkLocalFrameGroup;
    hkLocalFrameGroupTypeInfo.classInfo = classInfo;
    hkLocalFrameGroupTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkLocalFrameGroupTypeInfo

// @f4 0x142ae5cd0
namespace ns_init_hkSimpleLocalFrameClass {
extern unsigned char hkSimpleLocalFrameClass_Members[];
extern unsigned char hkLocalFrameClass[];
extern unsigned char hkSimpleLocalFrameClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkSimpleLocalFrameClass()
{
    hkClass_ctor(hkSimpleLocalFrameClass, "hkSimpleLocalFrame", hkLocalFrameClass, 128, 0, 0, 0, 0, hkSimpleLocalFrameClass_Members, 5, 0, 0, 0, 1);
}
}   // namespace ns_init_hkSimpleLocalFrameClass

// @f4 0x142ae5d40
namespace ns_init_hkSimpleLocalFrameTypeInfo {
uint64_t getVtablehkSimpleLocalFrame(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char string_1583[];
extern uint64_t hkSimpleLocalFrameTypeInfo_m_size;
extern uint64_t hkSimpleLocalFrameTypeInfo;
extern unsigned char string_1630[];
extern uint64_t hkSimpleLocalFrameTypeInfo_m_vtable;
extern uint64_t hkSimpleLocalFrameTypeInfo_m_scopedName;
extern unsigned char finishLoadedObjecthkSimpleLocalFrame[];
extern uint64_t hkSimpleLocalFrameTypeInfo_m_finishLoadedObjectFunction;
extern unsigned char cleanupLoadedObjecthkSimpleLocalFrame[];
extern uint64_t hkSimpleLocalFrameTypeInfo_m_cleanupLoadedObjectFunction;

uint64_t init_hkSimpleLocalFrameTypeInfo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = getVtablehkSimpleLocalFrame(arg1, arg2, arg3, arg4);
    hkSimpleLocalFrameTypeInfo_m_size = 0x80;
    hkSimpleLocalFrameTypeInfo = reinterpret_cast<uintptr_t>(string_1583);
    hkSimpleLocalFrameTypeInfo_m_vtable = value1;
    hkSimpleLocalFrameTypeInfo_m_scopedName = reinterpret_cast<uintptr_t>(string_1630);
    hkSimpleLocalFrameTypeInfo_m_finishLoadedObjectFunction = reinterpret_cast<uintptr_t>(finishLoadedObjecthkSimpleLocalFrame);
    hkSimpleLocalFrameTypeInfo_m_cleanupLoadedObjectFunction = reinterpret_cast<uintptr_t>(cleanupLoadedObjecthkSimpleLocalFrame);
    return value1;
}
}   // namespace ns_init_hkSimpleLocalFrameTypeInfo
