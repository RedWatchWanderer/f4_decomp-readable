// Functions of Havok/behavior/behavior/classes/reflections/hkbSequencedDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae61b0
namespace ns_init_hkbBoolVariableSequencedDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBoolVariableSequencedDataClass;
extern const hkClass hkbSequencedDataClass;
extern hkClassMember const hkbBoolVariableSequencedDataClass_Members[];
extern unsigned char const hkbBoolVariableSequencedData_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBoolVariableSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBoolVariableSequencedData()
{
    hkClass_ctor(&hkbBoolVariableSequencedDataClass, "hkbBoolVariableSequencedData", &hkbSequencedDataClass, 0x28, 0, 0,
                  0, 0, hkbBoolVariableSequencedDataClass_Members, 2, hkbBoolVariableSequencedData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbBoolVariableSequencedDataClass

// @f4 0x142ae6220
namespace ns_init_hkbBoolVariableSequencedDataSampleClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbBoolVariableSequencedDataSample_Default[];
extern unsigned char hkbBoolVariableSequencedData_SampleClass_Members[];
extern unsigned char hkbBoolVariableSequencedDataSampleClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbBoolVariableSequencedDataSampleClass()
{
    hkClass_ctor(hkbBoolVariableSequencedDataSampleClass, "hkbBoolVariableSequencedDataSample", 0, 8,
                  0, 0, 0, 0, hkbBoolVariableSequencedData_SampleClass_Members, 2, hkbBoolVariableSequencedDataSample_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbBoolVariableSequencedDataSampleClass

// @f4 0x142ae6290
namespace ns_init_hkbBoolVariableSequencedDataTypeInfo {
extern uint64_t hkbBoolVariableSequencedDataTypeInfo_m_size;
extern const char* hkbBoolVariableSequencedDataTypeInfo;
extern void* hkbBoolVariableSequencedDataTypeInfo_m_vtable;
extern const char* hkbBoolVariableSequencedDataTypeInfo_m_scopedName;
extern void (*hkbBoolVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbBoolVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbBoolVariableSequencedData();
void finishLoadedObjecthkbBoolVariableSequencedData();
void cleanupLoadedObjecthkbBoolVariableSequencedData();

// Fills a global class descriptor record.
void init_hkbBoolVariableSequencedDataTypeInfo()
{
    void* parent = getVtablehkbBoolVariableSequencedData();
    hkbBoolVariableSequencedDataTypeInfo_m_size = 0x28;
    hkbBoolVariableSequencedDataTypeInfo = "hkbBoolVariableSequencedData";
    hkbBoolVariableSequencedDataTypeInfo_m_scopedName = "!hkbBoolVariableSequencedData";
    hkbBoolVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBoolVariableSequencedData;
    hkbBoolVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBoolVariableSequencedData;
    hkbBoolVariableSequencedDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbBoolVariableSequencedDataTypeInfo

// @f4 0x142ae62f0
namespace ns_init_hkbEventSequencedDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbEventSequencedDataClass;
extern const hkClass hkbSequencedDataClass;
extern hkClassMember const hkbEventSequencedDataClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventSequencedData()
{
    hkClass_ctor(&hkbEventSequencedDataClass, "hkbEventSequencedData", &hkbSequencedDataClass, 0x20, 0, 0,
                  0, 0, hkbEventSequencedDataClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventSequencedDataClass

// @f4 0x142ae6360
namespace ns_init_hkbEventSequencedDataSequencedEventClass {
extern unsigned char hkbEventSequencedDataSequencedEvent_Default[];
extern unsigned char hkbEventSequencedData_SequencedEventClass_Members[];
extern unsigned char hkbEventSequencedDataSequencedEventClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventSequencedDataSequencedEventClass()
{
    hkClass_ctor(hkbEventSequencedDataSequencedEventClass, "hkbEventSequencedDataSequencedEvent", 0, 32, 0, 0, 0, 0, hkbEventSequencedData_SequencedEventClass_Members, 2, hkbEventSequencedDataSequencedEvent_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventSequencedDataSequencedEventClass

// @f4 0x142ae63d0
namespace ns_init_hkbEventSequencedDataTypeInfo {
extern const char* hkbEventSequencedDataTypeInfo;
extern const char* hkbEventSequencedDataTypeInfo_m_scopedName;
extern void* hkbEventSequencedDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventSequencedDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventSequencedDataTypeInfo_m_vtable;
extern unsigned __int64 hkbEventSequencedDataTypeInfo_m_size;
void* getVtablehkbEventSequencedData();
void finishLoadedObjecthkbEventSequencedData(void* apObject);
void cleanupLoadedObjecthkbEventSequencedData(void* apObject);

void init_hkbEventSequencedDataTypeInfo()
{
	void* pType = getVtablehkbEventSequencedData();
	hkbEventSequencedDataTypeInfo = "hkbEventSequencedData";
	hkbEventSequencedDataTypeInfo_m_scopedName = "!hkbEventSequencedData";
	hkbEventSequencedDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventSequencedData;
	hkbEventSequencedDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventSequencedData;
	hkbEventSequencedDataTypeInfo_m_vtable = pType;
	hkbEventSequencedDataTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventSequencedDataTypeInfo

// @f4 0x142ae6430
namespace ns_init_hkbIntVariableSequencedDataClass {
// Havok reflection types used by the hkClass constructor (forward declarations only).
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern const unsigned char hkbIntVariableSequencedDataClass_Members[];
extern const unsigned char hkbIntVariableSequencedData_Default[];
extern const char string_1639[]; // "hkbIntVariableSequencedData"
extern unsigned char hkbIntVariableSequencedDataClass[];
extern unsigned char hkbSequencedDataClass[];

// hkClass::hkClass  // src: PDB 1.10.155
extern "C" hkClass* hkClass_ctor(
    hkClass* pThis,
    const char* className,
    const hkClass* parentClass,
    int objectSizeInBytes,
    const hkClass** implementedInterfaces,
    int numImplementedInterfaces,
    const hkClassEnum* declaredEnums,
    int numDeclaredEnums,
    const hkClassMember* declaredMembers,
    int numDeclaredMembers,
    const void* defaults,
    const hkCustomAttributes* attributes,
    unsigned int flags,
    unsigned int version);

// Constructs the hkbIntVariableSequencedData reflection descriptor.  // src: PDB 1.10.155
hkClass* init_hkbIntVariableSequencedDataClass()
{
    return hkClass_ctor(
        (hkClass*)hkbIntVariableSequencedDataClass,
        string_1639,
        (const hkClass*)hkbSequencedDataClass,
        40,
        nullptr,
        0,
        nullptr,
        0,
        (const hkClassMember*)hkbIntVariableSequencedDataClass_Members,
        2,
        hkbIntVariableSequencedData_Default,
        nullptr,
        0u,
        0u);
}
}   // namespace ns_init_hkbIntVariableSequencedDataClass

// @f4 0x142ae64a0
namespace ns_init_hkbIntVariableSequencedDataSampleClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbIntVariableSequencedDataSampleClass;
extern const hkClassMember hkbIntVariableSequencedData_SampleClass_Members[];
extern const unsigned char hkbIntVariableSequencedDataSample_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass** implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntVariableSequencedDataSample"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntVariableSequencedDataSample()
{
    hkClass_ctor(&hkbIntVariableSequencedDataSampleClass, "hkbIntVariableSequencedDataSample", 0, 8, 0, 0, 0, 0, hkbIntVariableSequencedData_SampleClass_Members, 2,
                  hkbIntVariableSequencedDataSample_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbIntVariableSequencedDataSampleClass

// @f4 0x142ae6510
namespace ns_init_hkbIntVariableSequencedDataTypeInfo {

extern uint64_t hkbIntVariableSequencedDataTypeInfo_m_size;
extern const char* hkbIntVariableSequencedDataTypeInfo;
extern void* hkbIntVariableSequencedDataTypeInfo_m_vtable;
extern const char* hkbIntVariableSequencedDataTypeInfo_m_scopedName;
extern void (*hkbIntVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbIntVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbIntVariableSequencedData();
void finishLoadedObjecthkbIntVariableSequencedData();
void cleanupLoadedObjecthkbIntVariableSequencedData();

// Fills a global class descriptor record.
void init_hkbIntVariableSequencedDataTypeInfo()
{
    void* parent = getVtablehkbIntVariableSequencedData();
    hkbIntVariableSequencedDataTypeInfo_m_size = 0x28;
    hkbIntVariableSequencedDataTypeInfo = "hkbIntVariableSequencedData";
    hkbIntVariableSequencedDataTypeInfo_m_scopedName = "!hkbIntVariableSequencedData";
    hkbIntVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbIntVariableSequencedData;
    hkbIntVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbIntVariableSequencedData;
    hkbIntVariableSequencedDataTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkbIntVariableSequencedDataTypeInfo

// @f4 0x142ae6570
namespace ns_init_hkbRealVariableSequencedDataClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbRealVariableSequencedDataClass;
extern const hkClass hkbSequencedDataClass;
extern hkClassMember const hkbRealVariableSequencedDataClass_Members[];
extern unsigned char const hkbRealVariableSequencedData_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealVariableSequencedData"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealVariableSequencedData()
{
    hkClass_ctor(&hkbRealVariableSequencedDataClass, "hkbRealVariableSequencedData", &hkbSequencedDataClass, 0x28, 0, 0,
                  0, 0, hkbRealVariableSequencedDataClass_Members, 2, hkbRealVariableSequencedData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRealVariableSequencedDataClass

// @f4 0x142ae65e0
namespace ns_init_hkbRealVariableSequencedDataSampleClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbRealVariableSequencedDataSampleClass;
extern hkClassMember const hkbRealVariableSequencedData_SampleClass_Members[];
extern unsigned char const hkbRealVariableSequencedDataSample_Default[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealVariableSequencedDataSample"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealVariableSequencedDataSample()
{
    hkClass_ctor(&hkbRealVariableSequencedDataSampleClass, "hkbRealVariableSequencedDataSample", 0, 8, 0, 0,
                  0, 0, hkbRealVariableSequencedData_SampleClass_Members, 2, hkbRealVariableSequencedDataSample_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbRealVariableSequencedDataSampleClass

// @f4 0x142ae6650
namespace ns_init_hkbRealVariableSequencedDataTypeInfo {

extern uint64_t hkbRealVariableSequencedDataTypeInfo_m_size;
extern const char* hkbRealVariableSequencedDataTypeInfo;
extern void* hkbRealVariableSequencedDataTypeInfo_m_vtable;
extern const char* hkbRealVariableSequencedDataTypeInfo_m_scopedName;
extern void (*hkbRealVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbRealVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbRealVariableSequencedData();
void finishLoadedObjecthkbRealVariableSequencedData();
void cleanupLoadedObjecthkbRealVariableSequencedData();

// Fills a global class descriptor record.
void init_hkbRealVariableSequencedDataTypeInfo()
{
    void* parent = getVtablehkbRealVariableSequencedData();
    hkbRealVariableSequencedDataTypeInfo_m_size = 0x28;
    hkbRealVariableSequencedDataTypeInfo = "hkbRealVariableSequencedData";
    hkbRealVariableSequencedDataTypeInfo_m_scopedName = "!hkbRealVariableSequencedData";
    hkbRealVariableSequencedDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbRealVariableSequencedData;
    hkbRealVariableSequencedDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbRealVariableSequencedData;
    hkbRealVariableSequencedDataTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkbRealVariableSequencedDataTypeInfo

// @f4 0x142ae66b0
namespace ns_init_hkbSequencedDataClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbSequencedDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbSequencedDataClass()
{
    hkClass_ctor(hkbSequencedDataClass, "hkbSequencedData", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbSequencedDataClass
