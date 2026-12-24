// Functions of Havok/physics/physics/classes/reflections/hknpBroadPhaseConfigReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <type_traits>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141dfffc0
namespace ns_cleanupLoadedObjecthknpBroadPhaseConfigLayer {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthknpBroadPhaseConfigLayer()
{
}
}   // namespace ns_cleanupLoadedObjecthknpBroadPhaseConfigLayer

// @f4 0x141dfffd0
namespace ns_finishLoadedObjecthknpDefaultBroadPhaseConfig {
void hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(void* object);

// Hands the object to hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag unless it is null.
void finishLoadedObjecthknpDefaultBroadPhaseConfig(void* object)
{
    if (object) {
        hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(object);
    }
}
}   // namespace ns_finishLoadedObjecthknpDefaultBroadPhaseConfig

// @f4 0x141dffff0
namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjecthknpDefaultBroadPhaseConfig();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjecthknpDefaultBroadPhaseConfig()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDefaultBroadPhaseConfig

// @f4 0x141e00000
namespace ns_getVtablehknpDefaultBroadPhaseConfig {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpDefaultBroadPhaseConfig()
{
    Result result;
    hknpDefaultBroadPhaseConfig_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpDefaultBroadPhaseConfig

// @f4 0x142b0db70
namespace ns_init_hknpBroadPhaseConfigClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hknpBroadPhaseConfigClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigClass()
{
    hkClass_ctor(hknpBroadPhaseConfigClass, "hknpBroadPhaseConfig", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBroadPhaseConfigClass

// @f4 0x142b0dbd0
namespace ns_init_hknpBroadPhaseConfigLayerClass {
extern const char hknpBroadPhaseConfig_LayerClass_Members[];
extern unsigned char hknpBroadPhaseConfigLayerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hknpBroadPhaseConfigLayerClass()
{
    hkClass_ctor(hknpBroadPhaseConfigLayerClass, "hknpBroadPhaseConfigLayer", 0, 8, 0, 0, 0, 0, hknpBroadPhaseConfig_LayerClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBroadPhaseConfigLayerClass

// @f4 0x142b0dc30
namespace ns_init_hknpDefaultBroadPhaseConfigClass {
extern unsigned char hknpDefaultBroadPhaseConfig_Members[];
extern unsigned char hknpDefaultBroadPhaseConfigClass[];
extern unsigned char hknpBroadPhaseConfigClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDefaultBroadPhaseConfigClass()
{
    hkClass_ctor(hknpDefaultBroadPhaseConfigClass, "hknpDefaultBroadPhaseConfig", hknpBroadPhaseConfigClass, 48, 0, 0, 0, 0, hknpDefaultBroadPhaseConfig_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDefaultBroadPhaseConfigClass

// @f4 0x142b0dca0
namespace ns_init_hknpDefaultBroadPhaseConfigTypeInfo {
extern const char* hknpDefaultBroadPhaseConfigTypeInfo;
extern const char* hknpDefaultBroadPhaseConfigTypeInfo_m_scopedName;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDefaultBroadPhaseConfigTypeInfo_m_vtable;
extern unsigned __int64 hknpDefaultBroadPhaseConfigTypeInfo_m_size;
void* getVtablehknpDefaultBroadPhaseConfig();
void finishLoadedObjecthknpDefaultBroadPhaseConfig(void* apObject);
void cleanupLoadedObjecthknpDefaultBroadPhaseConfig(void* apObject);

void init_hknpDefaultBroadPhaseConfigTypeInfo()
{
	void* pType = getVtablehknpDefaultBroadPhaseConfig();
	hknpDefaultBroadPhaseConfigTypeInfo = "hknpDefaultBroadPhaseConfig";
	hknpDefaultBroadPhaseConfigTypeInfo_m_scopedName = "!hknpDefaultBroadPhaseConfig";
	hknpDefaultBroadPhaseConfigTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDefaultBroadPhaseConfig;
	hknpDefaultBroadPhaseConfigTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDefaultBroadPhaseConfig;
	hknpDefaultBroadPhaseConfigTypeInfo_m_vtable = pType;
	hknpDefaultBroadPhaseConfigTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hknpDefaultBroadPhaseConfigTypeInfo
