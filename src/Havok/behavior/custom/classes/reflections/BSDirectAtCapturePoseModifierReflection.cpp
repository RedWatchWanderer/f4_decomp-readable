// Functions of Havok/behavior/custom/classes/reflections/BSDirectAtCapturePoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141df1080
namespace ns_BSDirectAtCapturePoseModifier_staticClass {
extern char BSDirectAtCapturePoseModifierClass;

class BGSProcedureRangeExecState
{
public:
    const void* BSDirectAtCapturePoseModifier_staticClass() const;
};

const void* BGSProcedureRangeExecState::BSDirectAtCapturePoseModifier_staticClass() const
{
    return &BSDirectAtCapturePoseModifierClass;
}
}   // namespace ns_BSDirectAtCapturePoseModifier_staticClass

// @f4 0x141df1090
namespace ns_finishLoadedObjectBSDirectAtCapturePoseModifier {
void BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjectBSDirectAtCapturePoseModifier(void* apThis)
{
	if (apThis)
		BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjectBSDirectAtCapturePoseModifier

// @f4 0x141df10b0
namespace ns_cleanupLoadedObjectBSDirectAtCapturePoseModifier {
struct Object
{
    virtual void Call(uint32_t flags); // slot 0

    void cleanupLoadedObjectBSDirectAtCapturePoseModifier();
};

// Calls virtual function 0 with 0.
void Object::cleanupLoadedObjectBSDirectAtCapturePoseModifier()
{
    Call(0);
}
}   // namespace ns_cleanupLoadedObjectBSDirectAtCapturePoseModifier

// @f4 0x141df10c0
namespace ns_getVtableBSDirectAtCapturePoseModifier {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x58];
};

void BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtableBSDirectAtCapturePoseModifier()
{
    Result result;
    BSDirectAtCapturePoseModifier_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtableBSDirectAtCapturePoseModifier

// @f4 0x142b06bf0
namespace ns_init_BSDirectAtCapturePoseModifierClass {
// Registers the BSDirectAtCapturePoseModifier type with the pose-modifier registry.
extern "C" {
extern char BSDirectAtCapturePoseModifierClass[];
extern char hkbModifierClass_2[];
extern char BSDirectAtCapturePoseModifier_Members[];
extern char BSDirectAtCapturePoseModifier_Default[];
void hkClass_ctor(void*, const char*, void*, int,
                   void*, int, void*, int, void*, int, void*, void*, int, int);
}

void init_BSDirectAtCapturePoseModifierClass()
{
    hkClass_ctor(BSDirectAtCapturePoseModifierClass, "BSDirectAtCapturePoseModifier", hkbModifierClass_2, 0x60,
                  nullptr, 0, nullptr, 0, BSDirectAtCapturePoseModifier_Members, 3, BSDirectAtCapturePoseModifier_Default, nullptr, 0, 0);
}
}   // namespace ns_init_BSDirectAtCapturePoseModifierClass

// @f4 0x142b06c60
namespace ns_init_BSDirectAtCapturePoseModifierTypeInfo {
// init_BSDirectAtCapturePoseModifierTypeInfo: static initialiser of the BSDirectAtCapturePoseModifier type info: records the
// type name, the scoped name, the finish/clean-up callbacks, the vtable and the object size.

struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    unsigned long long size;
};

const void* getVtableBSDirectAtCapturePoseModifier();
void finishLoadedObjectBSDirectAtCapturePoseModifier(void* a_object, int a_finishing);
void cleanupLoadedObjectBSDirectAtCapturePoseModifier(void* a_object);

extern hkTypeInfo BSDirectAtCapturePoseModifierTypeInfo;

void init_BSDirectAtCapturePoseModifierTypeInfo()
{
    const void* vtable = getVtableBSDirectAtCapturePoseModifier();
    BSDirectAtCapturePoseModifierTypeInfo.typeName = "BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo.scopedName = "!BSDirectAtCapturePoseModifier";
    BSDirectAtCapturePoseModifierTypeInfo.finishLoadedObject = finishLoadedObjectBSDirectAtCapturePoseModifier;
    BSDirectAtCapturePoseModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjectBSDirectAtCapturePoseModifier;
    BSDirectAtCapturePoseModifierTypeInfo.vtable = vtable;
    BSDirectAtCapturePoseModifierTypeInfo.size = 0x60;
}
}   // namespace ns_init_BSDirectAtCapturePoseModifierTypeInfo
