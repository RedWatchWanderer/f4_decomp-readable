// Functions of Havok/physics/physics/classes/reflections/hknpBallGunReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b0efa0
namespace ns_init_hknpBallGunClass {
extern unsigned char hknpBallGun_Members[];
extern const char hknpBallGun_Default[];
extern unsigned char hknpBallGunClass[];
extern unsigned char hknpFirstPersonGunClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hknpBallGunClass()
{
    hkClass_ctor(hknpBallGunClass, "hknpBallGun", hknpFirstPersonGunClass, 144, 0, 0, 0, 0, hknpBallGun_Members, 11, hknpBallGun_Default, 0, 0, 0);
}
}   // namespace ns_init_hknpBallGunClass

// @f4 0x142b0f010
namespace ns_init_hknpBallGunTypeInfo {
void finishLoadedObjecthknpBallGun(void* object);
void cleanupLoadedObjecthknpBallGun(void* object);
void* getVtablehknpBallGun();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hknpBallGunTypeInfo;

// Registers the Havok type info for hknpBallGun (src: STRING "hknpBallGun").
void init_hknpBallGunTypeInfo()
{
    void* classInfo = getVtablehknpBallGun();
    hknpBallGunTypeInfo.name = "hknpBallGun";
    hknpBallGunTypeInfo.scopedName = "!hknpBallGun";
    hknpBallGunTypeInfo.finishLoaded = finishLoadedObjecthknpBallGun;
    hknpBallGunTypeInfo.cleanupLoaded = cleanupLoadedObjecthknpBallGun;
    hknpBallGunTypeInfo.classInfo = classInfo;
    hknpBallGunTypeInfo.size = 0x90;
}
}   // namespace ns_init_hknpBallGunTypeInfo
