// Functions of Havok/behavior/behavior/classes/reflections/hkbEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3490
namespace ns_init_hkbEventPayloadClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventPayloadClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbEventPayloadClass()
{
    hkClass_ctor(hkbEventPayloadClass, "hkbEventPayload", hkReferencedObjectClass_2, 16,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventPayloadClass

// @f4 0x142ae34f0
namespace ns_init_hkbEventPayloadListClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbEventPayloadListClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbEventPayloadListClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbEventPayloadList"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbEventPayloadList()
{
    hkClass_ctor(&hkbEventPayloadListClass, "hkbEventPayloadList", &hkbEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbEventPayloadListClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventPayloadListClass

// @f4 0x142ae3560
namespace ns_init_hkbEventPayloadListTypeInfo {
extern const char* hkbEventPayloadListTypeInfo;
extern const char* hkbEventPayloadListTypeInfo_m_scopedName;
extern void* hkbEventPayloadListTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventPayloadListTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventPayloadListTypeInfo_m_vtable;
extern unsigned __int64 hkbEventPayloadListTypeInfo_m_size;
void* getVtablehkbEventPayloadList();
void finishLoadedObjecthkbEventPayloadList(void* apObject);
void cleanupLoadedObjecthkbEventPayloadList(void* apObject);

void init_hkbEventPayloadListTypeInfo()
{
	void* pType = getVtablehkbEventPayloadList();
	hkbEventPayloadListTypeInfo = "hkbEventPayloadList";
	hkbEventPayloadListTypeInfo_m_scopedName = "!hkbEventPayloadList";
	hkbEventPayloadListTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventPayloadList;
	hkbEventPayloadListTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventPayloadList;
	hkbEventPayloadListTypeInfo_m_vtable = pType;
	hkbEventPayloadListTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventPayloadListTypeInfo

// @f4 0x142ae35c0
namespace ns_init_hkbEventPayloadTypeInfo {
void cleanupLoadedObjecthkbEventPayload(void* object);
void finishLoadedObjecthkbEventPayload(void* object);
void* getVtablehkbEventPayload();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbEventPayloadTypeInfo;

// Registers the Havok type info for hkbEventPayload (src: STRING "hkbEventPayload").
void init_hkbEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbEventPayload();
    hkbEventPayloadTypeInfo.name = "hkbEventPayload";
    hkbEventPayloadTypeInfo.scopedName = "!hkbEventPayload";
    hkbEventPayloadTypeInfo.finishLoaded = finishLoadedObjecthkbEventPayload;
    hkbEventPayloadTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbEventPayload;
    hkbEventPayloadTypeInfo.classInfo = classInfo;
    hkbEventPayloadTypeInfo.size = 0x10;
}
}   // namespace ns_init_hkbEventPayloadTypeInfo

// @f4 0x142ae3620
namespace ns_init_hkbIntEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbIntEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbIntEventPayload()
{
    hkClass_ctor(&hkbIntEventPayloadClass, "hkbIntEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbIntEventPayloadClass

// @f4 0x142ae3690
namespace ns_init_hkbIntEventPayloadTypeInfo {
extern const char* hkbIntEventPayloadTypeInfo;
extern const char* hkbIntEventPayloadTypeInfo_m_scopedName;
extern void* hkbIntEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbIntEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbIntEventPayloadTypeInfo_m_size;
void* getVtablehkbIntEventPayload();
void finishLoadedObjecthkbIntEventPayload(void* apObject);
void cleanupLoadedObjecthkbIntEventPayload(void* apObject);

void init_hkbIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbIntEventPayload();
	hkbIntEventPayloadTypeInfo = "hkbIntEventPayload";
	hkbIntEventPayloadTypeInfo_m_scopedName = "!hkbIntEventPayload";
	hkbIntEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbIntEventPayload;
	hkbIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbIntEventPayload;
	hkbIntEventPayloadTypeInfo_m_vtable = pType;
	hkbIntEventPayloadTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbIntEventPayloadTypeInfo

// @f4 0x142ae36f0
namespace ns_init_hkbNamedEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbNamedEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedEventPayload()
{
    hkClass_ctor(&hkbNamedEventPayloadClass, "hkbNamedEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbNamedEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedEventPayloadClass

// @f4 0x142ae3760
namespace ns_init_hkbNamedEventPayloadTypeInfo {
struct hkbNamedEventPayload
{
    const void* vtable;
    uint16_t memorySizeAndFlags;
    int16_t referenceCount;
    const char* name;
};


const void* getVtablehkbNamedEventPayload_hkbEventPayloadReflection();
void finishLoadedObjecthkbNamedEventPayload(hkbNamedEventPayload* payload, int finishing);
void cleanupLoadedObjecthkbNamedEventPayload(hkbNamedEventPayload* payload);

extern const char* hkbNamedEventPayloadTypeInfo;
extern const char* hkbNamedEventPayloadTypeInfo_m_scopedName;
extern void (*hkbNamedEventPayloadTypeInfo_m_finishLoadedObjectFunction)(hkbNamedEventPayload*, int);
extern void (*hkbNamedEventPayloadTypeInfo_m_cleanupLoadedObjectFunction)(hkbNamedEventPayload*);
extern const void* hkbNamedEventPayloadTypeInfo_m_vtable;
extern size_t hkbNamedEventPayloadTypeInfo_m_size;

void init_hkbNamedEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbNamedEventPayload_hkbEventPayloadReflection();
    hkbNamedEventPayloadTypeInfo = "hkbNamedEventPayload";
    hkbNamedEventPayloadTypeInfo_m_scopedName = "!hkbNamedEventPayload";
    hkbNamedEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedEventPayload;
    hkbNamedEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedEventPayload;
    hkbNamedEventPayloadTypeInfo_m_vtable = payloadVtable;
    hkbNamedEventPayloadTypeInfo_m_size = sizeof(hkbNamedEventPayload);
}
}   // namespace ns_init_hkbNamedEventPayloadTypeInfo

// @f4 0x142ae37c0
namespace ns_init_hkbNamedIntEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedIntEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedIntEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedIntEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedIntEventPayload()
{
    hkClass_ctor(&hkbNamedIntEventPayloadClass, "hkbNamedIntEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedIntEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedIntEventPayloadClass

// @f4 0x142ae3830
namespace ns_init_hkbNamedIntEventPayloadTypeInfo {
extern const char* hkbNamedIntEventPayloadTypeInfo;
extern const char* hkbNamedIntEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedIntEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedIntEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedIntEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedIntEventPayload();
void finishLoadedObjecthkbNamedIntEventPayload(void* apObject);
void cleanupLoadedObjecthkbNamedIntEventPayload(void* apObject);

void init_hkbNamedIntEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedIntEventPayload();
	hkbNamedIntEventPayloadTypeInfo = "hkbNamedIntEventPayload";
	hkbNamedIntEventPayloadTypeInfo_m_scopedName = "!hkbNamedIntEventPayload";
	hkbNamedIntEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedIntEventPayload;
	hkbNamedIntEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedIntEventPayload;
	hkbNamedIntEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedIntEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedIntEventPayloadTypeInfo

// @f4 0x142ae3890
namespace ns_init_hkbNamedRealEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedRealEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedRealEventPayload()
{
    hkClass_ctor(&hkbNamedRealEventPayloadClass, "hkbNamedRealEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedRealEventPayloadClass

// @f4 0x142ae3900
namespace ns_init_hkbNamedRealEventPayloadTypeInfo {
extern const char* hkbNamedRealEventPayloadTypeInfo;
extern const char* hkbNamedRealEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedRealEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedRealEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedRealEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedRealEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedRealEventPayload();
void finishLoadedObjecthkbNamedRealEventPayload(void* apObject);
void cleanupLoadedObjecthkbNamedRealEventPayload(void* apObject);

void init_hkbNamedRealEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedRealEventPayload();
	hkbNamedRealEventPayloadTypeInfo = "hkbNamedRealEventPayload";
	hkbNamedRealEventPayloadTypeInfo_m_scopedName = "!hkbNamedRealEventPayload";
	hkbNamedRealEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedRealEventPayload;
	hkbNamedRealEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedRealEventPayload;
	hkbNamedRealEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedRealEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedRealEventPayloadTypeInfo

// @f4 0x142ae3960
namespace ns_init_hkbNamedStringEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbNamedStringEventPayloadClass;
extern const hkClass hkbNamedEventPayloadClass;
extern hkClassMember const hkbNamedStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbNamedStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbNamedStringEventPayload()
{
    hkClass_ctor(&hkbNamedStringEventPayloadClass, "hkbNamedStringEventPayload", &hkbNamedEventPayloadClass, 0x20, 0, 0,
                  0, 0, hkbNamedStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbNamedStringEventPayloadClass

// @f4 0x142ae39d0
namespace ns_init_hkbNamedStringEventPayloadTypeInfo {
extern const char* hkbNamedStringEventPayloadTypeInfo;
extern const char* hkbNamedStringEventPayloadTypeInfo_m_scopedName;
extern void* hkbNamedStringEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbNamedStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbNamedStringEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbNamedStringEventPayloadTypeInfo_m_size;
void* getVtablehkbNamedStringEventPayload();
void finishLoadedObjecthkbNamedStringEventPayload_hkbEventPayloadReflection(void* apObject);
void cleanupLoadedObjecthkbNamedStringEventPayload(void* apObject);

void init_hkbNamedStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbNamedStringEventPayload();
	hkbNamedStringEventPayloadTypeInfo = "hkbNamedStringEventPayload";
	hkbNamedStringEventPayloadTypeInfo_m_scopedName = "!hkbNamedStringEventPayload";
	hkbNamedStringEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbNamedStringEventPayload_hkbEventPayloadReflection;
	hkbNamedStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbNamedStringEventPayload;
	hkbNamedStringEventPayloadTypeInfo_m_vtable = pType;
	hkbNamedStringEventPayloadTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbNamedStringEventPayloadTypeInfo

// @f4 0x142ae3a30
namespace ns_init_hkbRealEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbRealEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbRealEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbRealEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbRealEventPayload()
{
    hkClass_ctor(&hkbRealEventPayloadClass, "hkbRealEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbRealEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbRealEventPayloadClass

// @f4 0x142ae3aa0
namespace ns_init_hkbRealEventPayloadTypeInfo {
// A Havok class registration entry (hkTypeInfo-style): names, finish/cleanup callbacks, class and size.
struct HavokClassEntry {
    const char* name;                 // 00
    const char* scopedName;           // 08
    void (*finishFunction)(void*);    // 10
    void (*cleanupFunction)(void*);   // 18
    void* classInfo;                  // 20
    uint64_t size;                    // 28
};

extern HavokClassEntry hkbRealEventPayloadTypeInfo;
// Returns the hkClass of hkbRealEventPayload.
void* getVtablehkbRealEventPayload();
void finishLoadedObjecthkbRealEventPayload(void* object);
void cleanupLoadedObjecthkbRealEventPayload(void* object);

// src: string "hkbRealEventPayload" - static initializer of its class entry.
void init_hkbRealEventPayloadTypeInfo()
{
    void* classInfo = getVtablehkbRealEventPayload();
    hkbRealEventPayloadTypeInfo.name = "hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo.scopedName = "!hkbRealEventPayload";
    hkbRealEventPayloadTypeInfo.finishFunction = finishLoadedObjecthkbRealEventPayload;
    hkbRealEventPayloadTypeInfo.cleanupFunction = cleanupLoadedObjecthkbRealEventPayload;
    hkbRealEventPayloadTypeInfo.classInfo = classInfo;
    hkbRealEventPayloadTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkbRealEventPayloadTypeInfo

// @f4 0x142ae3b00
namespace ns_init_hkbStringEventPayloadClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStringEventPayloadClass;
extern const hkClass hkbEventPayloadClass;
extern hkClassMember const hkbStringEventPayloadClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStringEventPayload"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStringEventPayload()
{
    hkClass_ctor(&hkbStringEventPayloadClass, "hkbStringEventPayload", &hkbEventPayloadClass, 0x18, 0, 0,
                  0, 0, hkbStringEventPayloadClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStringEventPayloadClass

// @f4 0x142ae3b70
namespace ns_init_hkbStringEventPayloadTypeInfo {
extern const char* hkbStringEventPayloadTypeInfo;
extern const char* hkbStringEventPayloadTypeInfo_m_scopedName;
extern void* hkbStringEventPayloadTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbStringEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbStringEventPayloadTypeInfo_m_size;
void* getVtablehkbStringEventPayload_hkbEventPayloadReflection();
void finishLoadedObjecthkbStringEventPayload(void* apObject);
void cleanupLoadedObjecthkbStringEventPayload(void* apObject);

void init_hkbStringEventPayloadTypeInfo()
{
	void* pType = getVtablehkbStringEventPayload_hkbEventPayloadReflection();
	hkbStringEventPayloadTypeInfo = "hkbStringEventPayload";
	hkbStringEventPayloadTypeInfo_m_scopedName = "!hkbStringEventPayload";
	hkbStringEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStringEventPayload;
	hkbStringEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStringEventPayload;
	hkbStringEventPayloadTypeInfo_m_vtable = pType;
	hkbStringEventPayloadTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbStringEventPayloadTypeInfo
