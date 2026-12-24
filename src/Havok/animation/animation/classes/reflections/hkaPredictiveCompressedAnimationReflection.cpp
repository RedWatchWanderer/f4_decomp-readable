// Functions of Havok/animation/animation/classes/reflections/hkaPredictiveCompressedAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13960
namespace ns_cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams() {
}
}   // namespace ns_cleanupLoadedObjecthkaPredictiveCompressedAnimationTrackCompressionParams

// @f4 0x141e13990
namespace ns_cleanupLoadedObjecthkaPredictiveCompressedAnimation {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaPredictiveCompressedAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaPredictiveCompressedAnimation

// @f4 0x141e139a0
namespace ns_getVtablehkaPredictiveCompressedAnimation {
void hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag(void* out, int value);

void* getVtablehkaPredictiveCompressedAnimation()
{
    uint8_t buffer[0xb8];
    hkaPredictiveCompressedAnimation_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkaPredictiveCompressedAnimation

// @f4 0x142b14390
namespace ns_init_hkaPredictiveCompressedAnimationClass {
extern unsigned char hkaPredictiveCompressedAnimation_Members[];
extern unsigned char hkaPredictiveCompressedAnimationEnums[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaPredictiveCompressedAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkaPredictiveCompressedAnimationClass()
{
    hkClass_ctor(hkaPredictiveCompressedAnimationClass, "hkaPredictiveCompressedAnimation", hkaAnimationClass, 192, 0, 0, hkaPredictiveCompressedAnimationEnums, 3, hkaPredictiveCompressedAnimation_Members, 11, 0, 0, 0, 1);
}
}   // namespace ns_init_hkaPredictiveCompressedAnimationClass

// @f4 0x142b14410
namespace ns_init_hkaPredictiveCompressedAnimationTrackCompressionParamsClass {
extern unsigned char hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members[];
extern unsigned char hkaPredictiveCompressedAnimationTrackCompressionParamsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaPredictiveCompressedAnimationTrackCompressionParamsClass()
{
    hkClass_ctor(hkaPredictiveCompressedAnimationTrackCompressionParamsClass, "hkaPredictiveCompressedAnimationTrackCompressionParams", 0, 32, 0, 0, 0, 0, hkaPredictiveCompressedAnimation_TrackCompressionParamsClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaPredictiveCompressedAnimationTrackCompressionParamsClass

// @f4 0x142b14470
namespace ns_init_hkaPredictiveCompressedAnimationTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finish)(void* object, int finishing);
    void (*cleanup)(void* object);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkaPredictiveCompressedAnimationTypeInfo;
void finishLoadedObjecthkaPredictiveCompressedAnimation_hkaPredictiveCompressedAnimationReflecti(void* object, int finishing);
void cleanupLoadedObjecthkaPredictiveCompressedAnimation(void* object);
const void* getVtablehkaPredictiveCompressedAnimation();

void init_hkaPredictiveCompressedAnimationTypeInfo()
{
    const void* animationVtable = getVtablehkaPredictiveCompressedAnimation();
    hkaPredictiveCompressedAnimationTypeInfo.name = "hkaPredictiveCompressedAnimation";
    hkaPredictiveCompressedAnimationTypeInfo.scopedName = "!hkaPredictiveCompressedAnimation";
    hkaPredictiveCompressedAnimationTypeInfo.finish = finishLoadedObjecthkaPredictiveCompressedAnimation_hkaPredictiveCompressedAnimationReflecti;
    hkaPredictiveCompressedAnimationTypeInfo.cleanup = cleanupLoadedObjecthkaPredictiveCompressedAnimation;
    hkaPredictiveCompressedAnimationTypeInfo.vtable = animationVtable;
    hkaPredictiveCompressedAnimationTypeInfo.objectSize = 0xc0;
}
}   // namespace ns_init_hkaPredictiveCompressedAnimationTypeInfo
