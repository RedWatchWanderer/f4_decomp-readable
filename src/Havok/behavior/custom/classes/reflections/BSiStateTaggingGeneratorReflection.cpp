// Functions of Havok/behavior/custom/classes/reflections/BSiStateTaggingGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1418bc700
namespace ns_BSiStateTaggingGenerator_staticClass {
extern unsigned char BSiStateTaggingGeneratorClass[];

void* BSiStateTaggingGenerator_staticClass()
{
    return BSiStateTaggingGeneratorClass;
}
}   // namespace ns_BSiStateTaggingGenerator_staticClass

// @f4 0x1418bc710
namespace ns_BSiStateTaggingStateListener_staticClass {
extern unsigned char BSiStateTaggingStateListenerClass[];

void* BSiStateTaggingStateListener_staticClass()
{
    return BSiStateTaggingStateListenerClass;
}
}   // namespace ns_BSiStateTaggingStateListener_staticClass

// @f4 0x1418bc720
namespace ns_finishLoadedObjectBSiStateTaggingGenerator {
void BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjectBSiStateTaggingGenerator(void* object)
{
    if (object != 0)
        BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjectBSiStateTaggingGenerator

// @f4 0x1418bc740
namespace ns_cleanupLoadedObjectBSiStateTaggingGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjectBSiStateTaggingGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSiStateTaggingGenerator

// @f4 0x1418bc750
namespace ns_getVtableBSiStateTaggingGenerator {
struct BSiStateTaggingGenerator
{
    uint8_t storage[0xa0];
};

void BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(BSiStateTaggingGenerator*, int);

void* getVtableBSiStateTaggingGenerator()
{
    BSiStateTaggingGenerator u;
    BSiStateTaggingGenerator_ctor_hkFinishLoadedObjectFlag(&u, 0);
    return *(void**)&u;
}
}   // namespace ns_getVtableBSiStateTaggingGenerator

// @f4 0x1418bc780
namespace ns_finishLoadedObjectBSiStateTaggingStateListener {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSiStateTaggingStateListener(void* apThis)
{
	if (apThis)
		BSiStateTaggingStateListener_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSiStateTaggingStateListener

// @f4 0x1418bc7a0
namespace ns_cleanupLoadedObjectBSiStateTaggingStateListener {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSiStateTaggingStateListener(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjectBSiStateTaggingStateListener

// @f4 0x1418bc7b0
namespace ns_getVtableBSiStateTaggingStateListener {
// Flag Havok passes while it finishes loading an object.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class BSiStateTaggingStateListener
{
public:
    BSiStateTaggingStateListener(hkFinishLoadedObjectFlag flag);

    virtual const void* getClassType() const;

    void* m_pListener;   // 0x08
    void* m_pUserData;   // 0x10
};

// src: PC_PDB_2019 0x1418bc7b0
const void* getVtableBSiStateTaggingStateListener()
{
    BSiStateTaggingStateListener object(hkFinishLoadedObjectFlag(false));
    return *(void* const*)&object;
}
}   // namespace ns_getVtableBSiStateTaggingStateListener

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
void* getVtableBSiStateTaggingStateListener();
void finishLoadedObjectBSiStateTaggingStateListener(void* apObject);
void cleanupLoadedObjectBSiStateTaggingStateListener(void* apObject);

void init_BSiStateTaggingStateListenerTypeInfo()
{
	void* pType = getVtableBSiStateTaggingStateListener();
	BSiStateTaggingStateListenerTypeInfo = "BSiStateTaggingStateListener";
	BSiStateTaggingStateListenerTypeInfo_m_scopedName = "!BSiStateTaggingStateListener";
	BSiStateTaggingStateListenerTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjectBSiStateTaggingStateListener;
	BSiStateTaggingStateListenerTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjectBSiStateTaggingStateListener;
	BSiStateTaggingStateListenerTypeInfo_m_vtable = pType;
	BSiStateTaggingStateListenerTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_BSiStateTaggingStateListenerTypeInfo
