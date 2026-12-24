// Functions of Havok/behavior/behavior/classes/reflections/hkbMoveBoneAttachmentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5a00
namespace ns_finishLoadedObjecthkbMoveBoneAttachmentModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbMoveBoneAttachmentModifier(void* apThis)
{
	if (apThis)
		hkbMoveBoneAttachmentModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbMoveBoneAttachmentModifier

// @f4 0x141de5a20
namespace ns_cleanupLoadedObjecthkbMoveBoneAttachmentModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveBoneAttachmentModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMoveBoneAttachmentModifier

// @f4 0x141de5a30
namespace ns_getVtablehkbMoveBoneAttachmentModifier {
// src: PC_PDB_2019 0x141de5a30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbMoveBoneAttachmentModifier
{
public:
    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbMoveBoneAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMoveBoneAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbMoveBoneAttachmentModifier

// @f4 0x142afe080
namespace ns_init_hkbMoveBoneAttachmentModifierClass {
extern unsigned char hkbMoveBoneAttachmentModifierClass_Members[];
extern unsigned char hkbMoveBoneAttachmentModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbMoveBoneAttachmentModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMoveBoneAttachmentModifierClass()
{
    hkClass_ctor(hkbMoveBoneAttachmentModifierClass, "hkbMoveBoneAttachmentModifier", hkbModifierClass_2, 112, 0, 0, 0, 0, hkbMoveBoneAttachmentModifierClass_Members, 3, hkbMoveBoneAttachmentModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbMoveBoneAttachmentModifierClass

// @f4 0x142afe0f0
namespace ns_init_hkbMoveBoneAttachmentModifierTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbMoveBoneAttachmentModifierTypeInfo;
const void* getVtablehkbMoveBoneAttachmentModifier_hkbMoveBoneAttachmentModifierReflection();
void finishLoadedObjecthkbMoveBoneAttachmentModifier(void* object, int finishing);
void cleanupLoadedObjecthkbMoveBoneAttachmentModifier(void* object);

// src: string ("hkbMoveBoneAttachmentModifier" type info registration)
void InitTypeInfo_hkbMoveBoneAttachmentModifier()
{
    const void* vtable = getVtablehkbMoveBoneAttachmentModifier_hkbMoveBoneAttachmentModifierReflection();
    hkbMoveBoneAttachmentModifierTypeInfo.typeName = "hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo.scopedName = "!hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbMoveBoneAttachmentModifier;
    hkbMoveBoneAttachmentModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbMoveBoneAttachmentModifier;
    hkbMoveBoneAttachmentModifierTypeInfo.vtable = vtable;
    hkbMoveBoneAttachmentModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbMoveBoneAttachmentModifierTypeInfo
