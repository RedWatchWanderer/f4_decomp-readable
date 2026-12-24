// Functions of Havok/behavior/behavior/classes/reflections/hkbAttributeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfcf0
namespace ns_cleanupLoadedObjecthkbAttributeModifierAssignment {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbAttributeModifierAssignment() {
}
}   // namespace ns_cleanupLoadedObjecthkbAttributeModifierAssignment

// @f4 0x141ddfd00
namespace ns_finishLoadedObjecthkbAttributeModifier {
void hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbAttributeModifier(void* object)
{
    if (object != 0)
        hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbAttributeModifier

// @f4 0x141ddfd20
namespace ns_cleanupLoadedObjecthkbAttributeModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttributeModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAttributeModifier

// @f4 0x141ddfd30
namespace ns_getVtablehkbAttributeModifier {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph attribute modifier: the first member is its table pointer.
class hkbAttributeModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141ddfd30
void* getVtablehkbAttributeModifier()
{
    hkbAttributeModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace ns_getVtablehkbAttributeModifier

// @f4 0x142af9ab0
namespace ns_init_hkbAttributeModifierAssignmentClass {
extern unsigned char hkbAttributeModifierAssignment_Default[];
extern unsigned char hkbAttributeModifier_AssignmentClass_Members[];
extern unsigned char hkbAttributeModifierAssignmentClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbAttributeModifierAssignmentClass()
{
    hkClass_ctor(hkbAttributeModifierAssignmentClass, "hkbAttributeModifierAssignment", 0, 8, 0, 0, 0, 0, hkbAttributeModifier_AssignmentClass_Members, 2, hkbAttributeModifierAssignment_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbAttributeModifierAssignmentClass

// @f4 0x142af9b20
namespace ns_init_hkbAttributeModifierClass {
extern unsigned char hkbAttributeModifierClass_Members[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbAttributeModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbAttributeModifierClass()
{
    hkClass_ctor(hkbAttributeModifierClass, "hkbAttributeModifier", hkbModifierClass_2, 104, 0, 0, 0, 0, hkbAttributeModifierClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbAttributeModifierClass

// @f4 0x142af9b90
namespace ns_init_hkbAttributeModifierTypeInfo {
extern const char* hkbAttributeModifierTypeInfo;
extern const char* hkbAttributeModifierTypeInfo_m_scopedName;
extern void* hkbAttributeModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAttributeModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAttributeModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAttributeModifierTypeInfo_m_size;
void* getVtablehkbAttributeModifier();
void finishLoadedObjecthkbAttributeModifier(void* apObject);
void cleanupLoadedObjecthkbAttributeModifier(void* apObject);

void init_hkbAttributeModifierTypeInfo()
{
	void* pType = getVtablehkbAttributeModifier();
	hkbAttributeModifierTypeInfo = "hkbAttributeModifier";
	hkbAttributeModifierTypeInfo_m_scopedName = "!hkbAttributeModifier";
	hkbAttributeModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAttributeModifier;
	hkbAttributeModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAttributeModifier;
	hkbAttributeModifierTypeInfo_m_vtable = pType;
	hkbAttributeModifierTypeInfo_m_size = 0x68;
}
}   // namespace ns_init_hkbAttributeModifierTypeInfo
