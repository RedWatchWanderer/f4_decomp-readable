// Functions of Havok/behavior/behavior/classes/reflections/hkbExtractRagdollPoseModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3520
namespace ns_finishLoadedObjecthkbExtractRagdollPoseModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apThis)
{
	if (apThis)
		hkbExtractRagdollPoseModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbExtractRagdollPoseModifier

// @f4 0x141de3540
namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtractRagdollPoseModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtractRagdollPoseModifier

// @f4 0x141de3550
namespace ns_getVtablehkbExtractRagdollPoseModifier {
// src: REASONED 0x141de3550

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbExtractRagdollPoseModifier
{
public:
    hkbExtractRagdollPoseModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[88];
};

void* getDefaulthkbExtractRagdollPoseModifierName()
{
    hkbExtractRagdollPoseModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbExtractRagdollPoseModifier

// @f4 0x142afc170
namespace ns_init_hkbExtractRagdollPoseModifierClass {
extern unsigned char hkbExtractRagdollPoseModifierClass_Members[];
extern unsigned char hkbExtractRagdollPoseModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbExtractRagdollPoseModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbExtractRagdollPoseModifierClass()
{
    hkClass_ctor(hkbExtractRagdollPoseModifierClass, "hkbExtractRagdollPoseModifier", hkbModifierClass, 96, 0, 0, 0, 0, hkbExtractRagdollPoseModifierClass_Members, 4, hkbExtractRagdollPoseModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbExtractRagdollPoseModifierClass

// @f4 0x142afc1e0
namespace ns_init_hkbExtractRagdollPoseModifierTypeInfo {
extern const char* hkbExtractRagdollPoseModifierTypeInfo;
extern const char* hkbExtractRagdollPoseModifierTypeInfo_m_scopedName;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtractRagdollPoseModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbExtractRagdollPoseModifierTypeInfo_m_size;
void* getVtablehkbExtractRagdollPoseModifier();
void finishLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);
void cleanupLoadedObjecthkbExtractRagdollPoseModifier(void* apObject);

void init_hkbExtractRagdollPoseModifierTypeInfo()
{
	void* pType = getVtablehkbExtractRagdollPoseModifier();
	hkbExtractRagdollPoseModifierTypeInfo = "hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_scopedName = "!hkbExtractRagdollPoseModifier";
	hkbExtractRagdollPoseModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtractRagdollPoseModifier;
	hkbExtractRagdollPoseModifierTypeInfo_m_vtable = pType;
	hkbExtractRagdollPoseModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbExtractRagdollPoseModifierTypeInfo
