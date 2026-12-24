// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedBoolReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea680
namespace ns_init_hkxSparselyAnimatedBoolClass {
extern unsigned char hkxSparselyAnimatedBoolClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxSparselyAnimatedBoolClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedBoolClass()
{
    hkClass_ctor(hkxSparselyAnimatedBoolClass, "hkxSparselyAnimatedBool", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkxSparselyAnimatedBoolClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxSparselyAnimatedBoolClass

// @f4 0x142aea6f0
namespace ns_init_hkxSparselyAnimatedBoolTypeInfo {
// The class description a Havok serializer registers at start-up.
// src: STRING "hkxSparselyAnimatedBool" (class name in the executable)
struct hkClassDescription {
    const char* name;        // 0x00
    const char* typeName;    // 0x08
    void* first;             // 0x10
    void* second;            // 0x18
    void* registered;        // 0x20
    uint64_t objectSize;     // 0x28
};

extern hkClassDescription hkxSparselyAnimatedBoolTypeInfo;
extern "C" void* getVtablehkxSparselyAnimatedBool();
extern "C" unsigned char finishLoadedObjecthkxSparselyAnimatedBool[];
extern "C" unsigned char cleanupLoadedObjecthkxSparselyAnimatedBool[];

// src: STRING "hkxSparselyAnimatedBool"
void hkxSparselyAnimatedBool_Register()
{
    void* registered = getVtablehkxSparselyAnimatedBool();
    hkxSparselyAnimatedBoolTypeInfo.name = "hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo.typeName = "!hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo.first = finishLoadedObjecthkxSparselyAnimatedBool;
    hkxSparselyAnimatedBoolTypeInfo.second = cleanupLoadedObjecthkxSparselyAnimatedBool;
    hkxSparselyAnimatedBoolTypeInfo.registered = registered;
    hkxSparselyAnimatedBoolTypeInfo.objectSize = 0x30;
}
}   // namespace ns_init_hkxSparselyAnimatedBoolTypeInfo
