// Functions of Havok/behavior/behavior/classes/reflections/hkbClipGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2b40
namespace ns_init_hkbClipGenerator_Members {
extern uint64_t hkbClipGeneratorPlaybackModeEnum;
extern uint64_t hkbClipGenerator_Members_11_m_enum;

void init_hkbClipGenerator_Members()
{
    hkbClipGenerator_Members_11_m_enum = hkbClipGeneratorPlaybackModeEnum;
}
}   // namespace ns_init_hkbClipGenerator_Members

// @f4 0x142ae2b50
namespace ns_init_hkbClipGeneratorClass {
// init_hkbClipGeneratorClass: static initialiser for the reflection class record of "hkbClipGenerator".

struct hkClassRecord
{
    unsigned char pad00[0x50];
};

extern unsigned char hkbClipGeneratorEnums[];
extern unsigned char hkbClipGenerator_Default[];
extern unsigned char hkbClipGenerator_Members[];
extern hkClassRecord hkbGeneratorClass;
extern hkClassRecord hkbClipGeneratorClass;

void hkClass_ctor(hkClassRecord* a_class, const char* a_name, const hkClassRecord* a_parent, int a_objectSize,
                   const void* a_interfaces, int a_numInterfaces, const void* a_enums, int a_numEnums,
                   const void* a_members, int a_numMembers, const void* a_defaults, const void* a_attributes,
                   uint32_t a_flags, int a_version);

void init_hkbClipGeneratorClass()
{
    hkClass_ctor(&hkbClipGeneratorClass, "hkbClipGenerator", &hkbGeneratorClass, 0x160, 0, 0, hkbClipGeneratorEnums, 2, hkbClipGenerator_Members, 0x1c, hkbClipGenerator_Default, 0, 0, 4);
}
}   // namespace ns_init_hkbClipGeneratorClass

// @f4 0x142ae2bd0
namespace ns_init_hkbClipGeneratorEchoClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipGenerator_EchoClass_Members[];
extern unsigned char hkbClipGeneratorEchoClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipGeneratorEchoClass()
{
    hkClass_ctor(hkbClipGeneratorEchoClass, "hkbClipGeneratorEcho", 0, 16,
                  0, 0, 0, 0, hkbClipGenerator_EchoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbClipGeneratorEchoClass

// @f4 0x142ae2c30
namespace ns_init_hkbClipGeneratorTypeInfo {
extern const char* hkbClipGeneratorTypeInfo;
extern const char* hkbClipGeneratorTypeInfo_m_scopedName;
extern void* hkbClipGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClipGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClipGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbClipGeneratorTypeInfo_m_size;
void* getVtablehkbClipGenerator();
void finishLoadedObjecthkbClipGenerator(void* apObject);
void cleanupLoadedObjecthkbClipGenerator(void* apObject);

void init_hkbClipGeneratorTypeInfo()
{
	void* pType = getVtablehkbClipGenerator();
	hkbClipGeneratorTypeInfo = "hkbClipGenerator";
	hkbClipGeneratorTypeInfo_m_scopedName = "!hkbClipGenerator";
	hkbClipGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClipGenerator;
	hkbClipGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClipGenerator;
	hkbClipGeneratorTypeInfo_m_vtable = pType;
	hkbClipGeneratorTypeInfo_m_size = 0x160;
}
}   // namespace ns_init_hkbClipGeneratorTypeInfo

// @f4 0x142ae2c90
namespace ns_init_hkbClipTriggerArrayClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbClipTriggerArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbClipTriggerArrayClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbClipTriggerArrayClass()
{
    hkClass_ctor(hkbClipTriggerArrayClass, "hkbClipTriggerArray", hkReferencedObjectClass_2, 32,
                  0, 0, 0, 0, hkbClipTriggerArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbClipTriggerArrayClass

// @f4 0x142ae2d00
namespace ns_init_hkbClipTriggerArrayTypeInfo {
extern const char* hkbClipTriggerArrayTypeInfo;
extern const char* hkbClipTriggerArrayTypeInfo_m_scopedName;
extern void* hkbClipTriggerArrayTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbClipTriggerArrayTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbClipTriggerArrayTypeInfo_m_vtable;
extern unsigned __int64 hkbClipTriggerArrayTypeInfo_m_size;
void* getVtablehkbClipTriggerArray();
void finishLoadedObjecthkbClipTriggerArray(void* apObject);
void cleanupLoadedObjecthkbClipTriggerArray(void* apObject);

void init_hkbClipTriggerArrayTypeInfo()
{
	void* pType = getVtablehkbClipTriggerArray();
	hkbClipTriggerArrayTypeInfo = "hkbClipTriggerArray";
	hkbClipTriggerArrayTypeInfo_m_scopedName = "!hkbClipTriggerArray";
	hkbClipTriggerArrayTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbClipTriggerArray;
	hkbClipTriggerArrayTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbClipTriggerArray;
	hkbClipTriggerArrayTypeInfo_m_vtable = pType;
	hkbClipTriggerArrayTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbClipTriggerArrayTypeInfo

// @f4 0x142ae2d60
namespace ns_init_hkbClipTriggerClass {
extern unsigned char hkbClipTrigger_Default[];
extern unsigned char hkbClipTriggerClass_Members[];
extern unsigned char hkbClipTriggerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbClipTriggerClass()
{
    hkClass_ctor(hkbClipTriggerClass, "hkbClipTrigger", 0, 32, 0, 0, 0, 0, hkbClipTriggerClass_Members, 5, hkbClipTrigger_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbClipTriggerClass
