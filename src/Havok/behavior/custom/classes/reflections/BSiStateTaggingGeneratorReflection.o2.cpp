// Functions of Havok/behavior/custom/classes/reflections/BSiStateTaggingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2770
namespace ns_init_BSiStateTaggingGeneratorClass {
extern unsigned char BSiStateTaggingGeneratorClass_Members[];
extern unsigned char BSiStateTaggingGenerator_Default[];
extern unsigned char BSiStateTaggingGeneratorClass[];
extern unsigned char hkbGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSiStateTaggingGeneratorClass()
{
    hkClass_ctor(BSiStateTaggingGeneratorClass, "BSiStateTaggingGenerator", hkbGeneratorClass, 160, 0, 0, 0, 0, BSiStateTaggingGeneratorClass_Members, 3, BSiStateTaggingGenerator_Default, 0, 0, 1);
}
}   // namespace ns_init_BSiStateTaggingGeneratorClass

// @f4 0x142ae27e0
namespace ns_init_BSiStateTaggingGeneratorTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtableBSiStateTaggingGenerator();
void finishLoadedObjectBSiStateTaggingGenerator();
void cleanupLoadedObjectBSiStateTaggingGenerator();

extern uint64_t BSiStateTaggingGeneratorTypeInfo_m_size;
extern const char* BSiStateTaggingGeneratorTypeInfo;
extern const char* BSiStateTaggingGeneratorTypeInfo_m_scopedName;
extern void (*BSiStateTaggingGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*BSiStateTaggingGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* BSiStateTaggingGeneratorTypeInfo_m_vtable;

void init_BSiStateTaggingGeneratorTypeInfo()
{
    void* parent = getVtableBSiStateTaggingGenerator();
    BSiStateTaggingGeneratorTypeInfo_m_size = 0xa0;
    BSiStateTaggingGeneratorTypeInfo = "BSiStateTaggingGenerator";
    BSiStateTaggingGeneratorTypeInfo_m_scopedName = "!BSiStateTaggingGenerator";
    BSiStateTaggingGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSiStateTaggingGenerator;
    BSiStateTaggingGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSiStateTaggingGenerator;
    BSiStateTaggingGeneratorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_BSiStateTaggingGeneratorTypeInfo

// @f4 0x142ae2840
namespace ns_init_BSiStateTaggingStateListenerClass {
extern unsigned char BSiStateTaggingStateListener_Members[];
extern unsigned char BSiStateTaggingStateListenerClass[];
extern unsigned char hkbStateListenerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSiStateTaggingStateListenerClass()
{
    hkClass_ctor(BSiStateTaggingStateListenerClass, "BSiStateTaggingStateListener", hkbStateListenerClass, 24, 0, 0, 0, 0, BSiStateTaggingStateListener_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_BSiStateTaggingStateListenerClass

// @f4 0x142ae28b0
namespace ns_init_BSiStateTaggingStateListenerTypeInfo {
extern const char* BSiStateTaggingStateListenerTypeInfo;
extern const char* BSiStateTaggingStateListenerTypeInfo_m_scopedName;
extern void* BSiStateTaggingStateListenerTypeInfo_m_finishLoadedObjectFunction;
extern void* BSiStateTaggingStateListenerTypeInfo_m_cleanupLoadedObjectFunction;
extern void* BSiStateTaggingStateListenerTypeInfo_m_vtable;
extern unsigned __int64 BSiStateTaggingStateListenerTypeInfo_m_size;
void* getVtableBSiStateTaggingStateListener_BSiStateTaggingGeneratorReflection();
void finishLoadedObjectBSiStateTaggingStateListener(void* apObject);
void cleanupLoadedObjectBSiStateTaggingStateListener(void* apObject);

void init_BSiStateTaggingStateListenerTypeInfo()
{
	void* pType = getVtableBSiStateTaggingStateListener_BSiStateTaggingGeneratorReflection();
	BSiStateTaggingStateListenerTypeInfo = "BSiStateTaggingStateListener";
	BSiStateTaggingStateListenerTypeInfo_m_scopedName = "!BSiStateTaggingStateListener";
	BSiStateTaggingStateListenerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSiStateTaggingStateListener;
	BSiStateTaggingStateListenerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSiStateTaggingStateListener;
	BSiStateTaggingStateListenerTypeInfo_m_vtable = pType;
	BSiStateTaggingStateListenerTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_BSiStateTaggingStateListenerTypeInfo
