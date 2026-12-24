// Functions of Havok/behavior/utilities/classes/reflections/hkbPoseStoringGeneratorOutputListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04ea0
namespace ns_init_hkbPoseStoringGeneratorOutputListenerClass {
extern unsigned char hkbPoseStoringGeneratorOutputListener_Members[];
extern unsigned char hkbGeneratorOutputListenerClass[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerClass, "hkbPoseStoringGeneratorOutputListener", hkbGeneratorOutputListenerClass, 48, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerClass

// @f4 0x142b04f10
namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass {
extern unsigned char hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbPoseStoringGeneratorOutputListenerStoredPoseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass()
{
    hkClass_ctor(hkbPoseStoringGeneratorOutputListenerStoredPoseClass, "hkbPoseStoringGeneratorOutputListenerStoredPose", hkReferencedObjectClass_2, 112, 0, 0, 0, 0, hkbPoseStoringGeneratorOutputListener_StoredPoseClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseClass

// @f4 0x142b04f80
namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo {
extern const void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo;
extern const void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_scopedName;
extern void (*hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_vtable;
extern unsigned __int64 hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_size;
extern char string_2096[];
extern char string_2097[];
void* getVtablehkbPoseStoringGeneratorOutputListenerStoredPose();
void finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose();
void cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose();

void init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo()
{
	void* pResult = getVtablehkbPoseStoringGeneratorOutputListenerStoredPose();
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo = string_2096;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_scopedName = string_2097;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListenerStoredPose;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_vtable = pResult;
	hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo_m_size = 0x70;
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerStoredPoseTypeInfo

// @f4 0x142b04fe0
namespace ns_init_hkbPoseStoringGeneratorOutputListenerTypeInfo {
// src: modding community (Havok hkTypeInfo)
struct hkTypeInfo_142b04fe0
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern hkTypeInfo_142b04fe0 hkbPoseStoringGeneratorOutputListenerTypeInfo;

const void* getVtablehkbPoseStoringGeneratorOutputListener_hkbPoseStoringGeneratorOutputListenerRef(); // the class's vtable
void        finishLoadedObjecthkbPoseStoringGeneratorOutputListener(); // finishes a loaded object
void        cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener(); // cleans up a loaded object

// Static initialiser: the type info of hkbPoseStoringGeneratorOutputListener.
void init_hkbPoseStoringGeneratorOutputListenerTypeInfo()
{
    const void* vtable = getVtablehkbPoseStoringGeneratorOutputListener_hkbPoseStoringGeneratorOutputListenerRef();
    hkbPoseStoringGeneratorOutputListenerTypeInfo.typeName = "hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo.scopedName = "!hkbPoseStoringGeneratorOutputListener";
    hkbPoseStoringGeneratorOutputListenerTypeInfo.finishLoaded = finishLoadedObjecthkbPoseStoringGeneratorOutputListener;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbPoseStoringGeneratorOutputListener;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.vtable = vtable;
    hkbPoseStoringGeneratorOutputListenerTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkbPoseStoringGeneratorOutputListenerTypeInfo
