// Functions of Havok/behavior/behavior/classes/reflections/hkbAttachmentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ddfb20
namespace ns_hkbAttachmentModifier_staticClass {
extern unsigned char hkbAttachmentModifierClass_2[];

void* hkbAttachmentModifier_staticClass()
{
    return hkbAttachmentModifierClass_2;
}
}   // namespace ns_hkbAttachmentModifier_staticClass

// @f4 0x141ddfb30
namespace ns_finishLoadedObjecthkbAttachmentModifier {
void hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbAttachmentModifier(void* object)
{
    if (object != 0)
        hkbAttachmentModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbAttachmentModifier

// @f4 0x141ddfb50
namespace ns_cleanupLoadedObjecthkbAttachmentModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbAttachmentModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAttachmentModifier

// @f4 0x141ddfb60
namespace ns_getVtablehkbAttachmentModifier {
// src: PC_PDB_2019 0x141ddfb60

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbAttachmentModifier
{
public:
    hkbAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehkbAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkbAttachmentModifier

// @f4 0x142af98f0
namespace ns_init_hkbAttachmentModifierClass {
// dynamic initializer for 'hkbAttachmentModifierClass'  // src: PDB 1.10.155

extern const char string_1578[];        // "hkbAttachmentModifier"
extern const unsigned char hkbAttachmentModifier_Members[];
extern const unsigned char hkbAttachmentModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbAttachmentModifierClass_2[];

// hkClass constructor, 14-argument form.
extern void* hkClass_ctor(void* object, const char* className,
                           const void* parentClass, int objectSize,
                           const void* implementedInterfaces,
                           int numImplementedInterfaces, const void* declaredEnums,
                           int numDeclaredEnums, const void* members,
                           int numMembers, const void* defaults,
                           const void* attributes, unsigned int flags,
                           unsigned int version);

void* init_hkbAttachmentModifierClass()
{
    return hkClass_ctor(
        hkbAttachmentModifierClass_2,   // object being constructed
        string_1578,   // class name
        hkbModifierClass_2,   // parent class (hkbModifierClass)
        208,             // object size in bytes
        nullptr,         // implemented interfaces
        0,               // number of implemented interfaces
        nullptr,         // declared enums
        0,               // number of declared enums
        hkbAttachmentModifier_Members,   // member descriptors
        12,              // member count
        hkbAttachmentModifier_Default,   // default object data
        nullptr,         // custom attributes
        0,               // flags
        1);              // version
}
}   // namespace ns_init_hkbAttachmentModifierClass

// @f4 0x142af9960
namespace ns_init_hkbAttachmentModifierTypeInfo {
extern const char* hkbAttachmentModifierTypeInfo;
extern const char* hkbAttachmentModifierTypeInfo_m_scopedName;
extern void* hkbAttachmentModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbAttachmentModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbAttachmentModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbAttachmentModifierTypeInfo_m_size;
void* getVtablehkbAttachmentModifier_hkbAttachmentModifierReflection();
void finishLoadedObjecthkbAttachmentModifier(void* apObject);
void cleanupLoadedObjecthkbAttachmentModifier(void* apObject);

void init_hkbAttachmentModifierTypeInfo()
{
	void* pType = getVtablehkbAttachmentModifier_hkbAttachmentModifierReflection();
	hkbAttachmentModifierTypeInfo = "hkbAttachmentModifier";
	hkbAttachmentModifierTypeInfo_m_scopedName = "!hkbAttachmentModifier";
	hkbAttachmentModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbAttachmentModifier;
	hkbAttachmentModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbAttachmentModifier;
	hkbAttachmentModifierTypeInfo_m_vtable = pType;
	hkbAttachmentModifierTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hkbAttachmentModifierTypeInfo
