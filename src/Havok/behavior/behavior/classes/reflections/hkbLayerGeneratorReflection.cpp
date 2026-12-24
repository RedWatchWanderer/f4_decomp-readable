// Functions of Havok/behavior/behavior/classes/reflections/hkbLayerGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4d50
namespace ns_finishLoadedObjecthkbLayerGeneratorLayerInternalState {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbLayerGeneratorLayerInternalState() {
}
}   // namespace ns_finishLoadedObjecthkbLayerGeneratorLayerInternalState

// @f4 0x141de4d60
namespace ns_cleanupLoadedObjecthkbLayerGeneratorLayerInternalState {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbLayerGeneratorLayerInternalState() {
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGeneratorLayerInternalState

// @f4 0x141de4d70
namespace ns_finishLoadedObjecthkbLayerGenerator {
void hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbLayerGenerator(void* object)
{
    if (object != 0)
        hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbLayerGenerator

// @f4 0x141de4d90
namespace ns_cleanupLoadedObjecthkbLayerGenerator {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbLayerGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLayerGenerator

// @f4 0x141de4da0
namespace ns_getVtablehkbLayerGenerator {
void hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbLayerGenerator()
{
    char object[0xc0];
    hkbLayerGenerator_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbLayerGenerator

// @f4 0x142afd610
namespace ns_init_hkbLayerGenerator_Members {
extern uint64_t hkbLayerGeneratorLayerFlagBitsEnum;
extern uint64_t hkbLayerGenerator_Members_2_m_enum;

void init_hkbLayerGenerator_Members()
{
    hkbLayerGenerator_Members_2_m_enum = hkbLayerGeneratorLayerFlagBitsEnum;
}
}   // namespace ns_init_hkbLayerGenerator_Members

// @f4 0x142afd620
namespace ns_init_hkbLayerGeneratorClass {
extern unsigned char hkbLayerGeneratorEnums[];
extern unsigned char hkbLayerGenerator_Default[];
extern unsigned char hkbLayerGenerator_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char hkbLayerGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbLayerGeneratorClass()
{
    hkClass_ctor(hkbLayerGeneratorClass, "hkbLayerGenerator", hkbGeneratorClass, 184, 0, 0, hkbLayerGeneratorEnums, 1, hkbLayerGenerator_Members, 6, hkbLayerGenerator_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbLayerGeneratorClass

// @f4 0x142afd6a0
namespace ns_init_hkbLayerGeneratorLayerInternalStateClass {
extern unsigned char hkbLayerGeneratorLayerInternalStateEnums[];
extern unsigned char hkbLayerGenerator_LayerInternalStateClass_Members[];
extern unsigned char hkbLayerGeneratorLayerInternalStateClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLayerGeneratorLayerInternalStateClass()
{
    hkClass_ctor(hkbLayerGeneratorLayerInternalStateClass, "hkbLayerGeneratorLayerInternalState", 0, 16, 0, 0, hkbLayerGeneratorLayerInternalStateEnums, 1, hkbLayerGenerator_LayerInternalStateClass_Members, 7, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbLayerGeneratorLayerInternalStateClass

// @f4 0x142afd710
namespace ns_init_hkbLayerGeneratorTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbLayerGenerator();
void finishLoadedObjecthkbLayerGenerator();
void cleanupLoadedObjecthkbLayerGenerator();

extern uint64_t hkbLayerGeneratorTypeInfo_m_size;
extern const char* hkbLayerGeneratorTypeInfo;
extern const char* hkbLayerGeneratorTypeInfo_m_scopedName;
extern void (*hkbLayerGeneratorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbLayerGeneratorTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbLayerGeneratorTypeInfo_m_vtable;

void init_hkbLayerGeneratorTypeInfo()
{
    void* parent = getVtablehkbLayerGenerator();
    hkbLayerGeneratorTypeInfo_m_size = 0xb8;
    hkbLayerGeneratorTypeInfo = "hkbLayerGenerator";
    hkbLayerGeneratorTypeInfo_m_scopedName = "!hkbLayerGenerator";
    hkbLayerGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLayerGenerator;
    hkbLayerGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLayerGenerator;
    hkbLayerGeneratorTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbLayerGeneratorTypeInfo

// @f4 0x142afd770
namespace ns_init_hkbLayerGenerator_LayerInternalStateClass_Members {
extern uint64_t hkbLayerGeneratorLayerInternalStateFadingStateEnum;
extern uint64_t hkbLayerGenerator_LayerInternalStateClass_Members_3_m_enum;

void init_hkbLayerGenerator_LayerInternalStateClass_Members()
{
    hkbLayerGenerator_LayerInternalStateClass_Members_3_m_enum = hkbLayerGeneratorLayerInternalStateFadingStateEnum;
}
}   // namespace ns_init_hkbLayerGenerator_LayerInternalStateClass_Members
