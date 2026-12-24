// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorSyncInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>
#include <intrin.h>

// @f4 0x141de6040
namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint() {
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfoSyncPoint

// @f4 0x141de6050
namespace ns_finishLoadedObjecthkbGeneratorSyncInfoActiveInterval {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbGeneratorSyncInfoActiveInterval() {
}
}   // namespace ns_finishLoadedObjecthkbGeneratorSyncInfoActiveInterval

// @f4 0x141de6060
namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval() {
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfoActiveInterval

// @f4 0x141de6070
namespace ns_finishLoadedObjecthkbGeneratorSyncInfo {
void hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbGeneratorSyncInfo(void* object)
{
    if (object != 0)
        hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbGeneratorSyncInfo

// @f4 0x141de6090
namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfo {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbGeneratorSyncInfo() {
}
}   // namespace ns_cleanupLoadedObjecthkbGeneratorSyncInfo

// @f4 0x141de60a0
namespace ns_finishLoadedObjecthkbReferencedGeneratorSyncInfo {
void hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbReferencedGeneratorSyncInfo(void* object)
{
    if (object != 0)
        hkbReferencedGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbReferencedGeneratorSyncInfo

// @f4 0x141de60c0
namespace ns_cleanupLoadedObjecthkbReferencedGeneratorSyncInfo {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbReferencedGeneratorSyncInfo

// @f4 0x141de60d0
namespace ns_getVtablehkbReferencedGeneratorSyncInfo {
// src: REASONED 0x141de60d0
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbReferencedGeneratorSyncInfo
{
public:
	hkbReferencedGeneratorSyncInfo(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xb8];
};

void* getVtablehkbReferencedGeneratorSyncInfo()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbReferencedGeneratorSyncInfo obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbReferencedGeneratorSyncInfo

// @f4 0x142afe850
namespace ns_init_hkbGeneratorSyncInfoActiveIntervalClass {
extern unsigned char hkbGeneratorSyncInfo_ActiveIntervalClass_Members[];
extern unsigned char hkbGeneratorSyncInfoActiveIntervalClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoActiveIntervalClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoActiveIntervalClass, "hkbGeneratorSyncInfoActiveInterval", 0, 20, 0, 0, 0, 0, hkbGeneratorSyncInfo_ActiveIntervalClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGeneratorSyncInfoActiveIntervalClass

// @f4 0x142afe8b0
namespace ns_init_hkbGeneratorSyncInfoClass {
extern unsigned char hkbGeneratorSyncInfoClass_Members[];
extern unsigned char hkbGeneratorSyncInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbGeneratorSyncInfoClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoClass, "hkbGeneratorSyncInfo", 0, 168, 0, 0, 0, 0, hkbGeneratorSyncInfoClass_Members, 10, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbGeneratorSyncInfoClass

// @f4 0x142afe920
namespace ns_init_hkbGeneratorSyncInfoSyncPointClass {
extern const char hkbGeneratorSyncInfo_SyncPointClass_Members[];
extern unsigned char hkbGeneratorSyncInfoSyncPointClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGeneratorSyncInfoSyncPointClass()
{
    hkClass_ctor(hkbGeneratorSyncInfoSyncPointClass, "hkbGeneratorSyncInfoSyncPoint", 0, 8, 0, 0, 0, 0, hkbGeneratorSyncInfo_SyncPointClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGeneratorSyncInfoSyncPointClass

// @f4 0x142afe980
namespace ns_init_hkbReferencedGeneratorSyncInfoClass {
class hkClassMember;

class hkClass
{
public:
    void hkClass_ctor(const char* name, const hkClass* parent, int objectSize, const void* interfaces,
                       int interfaceCount, const void* enums, int enumCount, const hkClassMember* members,
                       int memberCount, const void* defaults, const void* attributes, uint32_t flags,
                       uint32_t version);
};

extern hkClass hkbReferencedGeneratorSyncInfoClass;
extern hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkbReferencedGeneratorSyncInfoClass_Members[];

// Static initializer: builds the reflection class for hkbReferencedGeneratorSyncInfo.
void init_hkbReferencedGeneratorSyncInfoClass()
{
    hkbReferencedGeneratorSyncInfoClass.hkClass_ctor("hkbReferencedGeneratorSyncInfo", &hkReferencedObjectClass_2, 0xb8, 0, 0, 0, 0,
                                hkbReferencedGeneratorSyncInfoClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbReferencedGeneratorSyncInfoClass

// @f4 0x142afe9f0
namespace ns_init_hkbReferencedGeneratorSyncInfoTypeInfo {
extern const char* hkbReferencedGeneratorSyncInfoTypeInfo;
extern const char* hkbReferencedGeneratorSyncInfoTypeInfo_m_scopedName;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbReferencedGeneratorSyncInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbReferencedGeneratorSyncInfoTypeInfo_m_size;
void* getVtablehkbReferencedGeneratorSyncInfo_hkbGeneratorSyncInfoReflection();
void finishLoadedObjecthkbReferencedGeneratorSyncInfo(void* apObject);
void cleanupLoadedObjecthkbReferencedGeneratorSyncInfo(void* apObject);

void init_hkbReferencedGeneratorSyncInfoTypeInfo()
{
	void* pType = getVtablehkbReferencedGeneratorSyncInfo_hkbGeneratorSyncInfoReflection();
	hkbReferencedGeneratorSyncInfoTypeInfo = "hkbReferencedGeneratorSyncInfo";
	hkbReferencedGeneratorSyncInfoTypeInfo_m_scopedName = "!hkbReferencedGeneratorSyncInfo";
	hkbReferencedGeneratorSyncInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbReferencedGeneratorSyncInfo;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbReferencedGeneratorSyncInfo;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_vtable = pType;
	hkbReferencedGeneratorSyncInfoTypeInfo_m_size = 0xb8;
}
}   // namespace ns_init_hkbReferencedGeneratorSyncInfoTypeInfo
