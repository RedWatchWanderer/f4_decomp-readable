// Functions of Havok/behavior/utilities/classes/reflections/hkbCameraShakeEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03c70
namespace ns_init_hkbCameraShakeEventPayloadClass {
extern char hkbCameraShakeEventPayloadClass;
extern char hkbEventPayloadClass;
extern char hkbCameraShakeEventPayloadClass_Members;
extern char hkbCameraShakeEventPayload_Default;

extern void hkClass_ctor(char*, const char*, char*, int,
                           void*, int, void*, int, void*, int,
                           void*, void*, int, int);

void init_hkbCameraShakeEventPayloadClass()
{
    hkClass_ctor(&hkbCameraShakeEventPayloadClass, "hkbCameraShakeEventPayload", &hkbEventPayloadClass, 0x18,
                  0, 0, 0, 0,
                  &hkbCameraShakeEventPayloadClass_Members, 2,
                  &hkbCameraShakeEventPayload_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbCameraShakeEventPayloadClass

// @f4 0x142b03ce0
namespace ns_init_hkbCameraShakeEventPayloadTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbCameraShakeEventPayloadTypeInfo;
void finishLoadedObjecthkbCameraShakeEventPayload(void* object, int finishing);
void cleanupLoadedObjecthkbCameraShakeEventPayload(void* object);
const void* getVtablehkbCameraShakeEventPayload();

void init_hkbCameraShakeEventPayloadTypeInfo()
{
    const void* payloadVtable = getVtablehkbCameraShakeEventPayload();
    hkbCameraShakeEventPayloadTypeInfo.name = "hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo.scopedName = "!hkbCameraShakeEventPayload";
    hkbCameraShakeEventPayloadTypeInfo.finish = finishLoadedObjecthkbCameraShakeEventPayload;
    hkbCameraShakeEventPayloadTypeInfo.cleanup = cleanupLoadedObjecthkbCameraShakeEventPayload;
    hkbCameraShakeEventPayloadTypeInfo.vtable = payloadVtable;
    hkbCameraShakeEventPayloadTypeInfo.objectSize = 0x18;
}
}   // namespace ns_init_hkbCameraShakeEventPayloadTypeInfo
