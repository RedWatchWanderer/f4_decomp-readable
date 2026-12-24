// Functions of Havok/common/scenedata/classes/reflections/hkxSparselyAnimatedIntReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea750
namespace ns_init_hkxSparselyAnimatedIntClass {
// Registers the Havok "hkxSparselyAnimatedInt" type descriptor (src: the type-name
// string in the executable) by building the descriptor through the shared ctor.
extern "C" void hkClass_ctor(void* dest, const char* name, const void* data,
                              uint32_t size, uint64_t a5, uint32_t a6,
                              uint64_t a7, uint32_t a8, uint64_t a9,
                              uint32_t a10, uint64_t a11, uint64_t a12,
                              uint32_t a13, uint32_t a14);

extern char hkxSparselyAnimatedIntClass;
extern char hkReferencedObjectClass_2;
extern char hkxSparselyAnimatedIntClass_Members;

void RegisterHKXSparselyAnimatedInt()
{
    hkClass_ctor(&hkxSparselyAnimatedIntClass, "hkxSparselyAnimatedInt", &hkReferencedObjectClass_2,
                  0x30, 0, 0, 0, 0, (uint64_t)&hkxSparselyAnimatedIntClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxSparselyAnimatedIntClass

// @f4 0x142aea7c0
namespace ns_init_hkxSparselyAnimatedIntTypeInfo {
struct hkClass;

// Registration record of a Havok type.
struct hkTypeInfo
{
    const char* typeName;          // 0x00
    const char* scopedName;        // 0x08
    void (*finishLoadedObject)();  // 0x10
    void (*cleanupLoadedObject)(); // 0x18
    const hkClass* vtableClass;    // 0x20
    uint64_t size;                 // 0x28

    void Set(const char* name, const char* scoped, void (*finish)(), void (*cleanup)(), const hkClass* klass,
             uint64_t objectSize)
    {
        typeName = name;
        scopedName = scoped;
        finishLoadedObject = finish;
        cleanupLoadedObject = cleanup;
        vtableClass = klass;
        size = objectSize;
    }
};

extern hkTypeInfo hkxSparselyAnimatedIntTypeInfo;

const hkClass* getVtablehkxSparselyAnimatedInt();
void finishLoadedObjecthkxSparselyAnimatedInt();
void cleanupLoadedObjecthkxSparselyAnimatedInt();

// Registers hkxSparselyAnimatedInt at startup.
void init_hkxSparselyAnimatedIntTypeInfo()
{
    hkxSparselyAnimatedIntTypeInfo.Set("hkxSparselyAnimatedInt", "!hkxSparselyAnimatedInt", finishLoadedObjecthkxSparselyAnimatedInt, cleanupLoadedObjecthkxSparselyAnimatedInt, getVtablehkxSparselyAnimatedInt(),
                      0x30);
}
}   // namespace ns_init_hkxSparselyAnimatedIntTypeInfo
