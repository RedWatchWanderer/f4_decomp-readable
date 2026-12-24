// Functions of Havok/behavior/custom/classes/reflections/BSLookAtModifierBoneDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141df3310
namespace ns_finishLoadedObjectBSLookAtModifierBoneData {
void BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjectBSLookAtModifierBoneData(void* object)
{
    if (object != 0)
        BSLookAtModifierBoneData_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjectBSLookAtModifierBoneData

// @f4 0x141df3330
namespace ns_cleanupLoadedObjectBSLookAtModifierBoneData {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjectBSLookAtModifierBoneData() {
}
}   // namespace ns_cleanupLoadedObjectBSLookAtModifierBoneData

// @f4 0x141df3340
namespace ns_BSLookAtModifierBoneData_operator_new {
// src: PC_PDB_2019 0x141df3340
class BSLookAtModifierBoneData {
public:
    static void * operator new(unsigned __int64, void *);
};

void * BSLookAtModifierBoneData::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_BSLookAtModifierBoneData_operator_new

// @f4 0x142b095a0
namespace ns_init_BSLookAtModifierBoneDataClass {
extern unsigned char BSLookAtModifierBoneDataEnums[];
extern unsigned char BSLookAtModifierBoneData_Default[];
extern unsigned char BSLookAtModifierBoneDataClass_Members[];
extern unsigned char BSLookAtModifierBoneDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSLookAtModifierBoneDataClass()
{
    hkClass_ctor(BSLookAtModifierBoneDataClass, "BSLookAtModifierBoneData", 0, 528, 0, 0, BSLookAtModifierBoneDataEnums, 1, BSLookAtModifierBoneDataClass_Members, 36, BSLookAtModifierBoneData_Default, 0, 0, 2);
}
}   // namespace ns_init_BSLookAtModifierBoneDataClass

// @f4 0x142b09620
namespace ns_init_BSLookAtModifierBoneDataClass_Members {
extern void* BSLookAtModifierBoneDataAXIS_COLOREnum;
extern void* BSLookAtModifierBoneDataClass_Members_4_m_enum;
extern void* BSLookAtModifierBoneDataClass_Members_5_m_enum;

void* init_BSLookAtModifierBoneDataClass_Members()
{
    BSLookAtModifierBoneDataClass_Members_4_m_enum = BSLookAtModifierBoneDataAXIS_COLOREnum;
    BSLookAtModifierBoneDataClass_Members_5_m_enum = BSLookAtModifierBoneDataAXIS_COLOREnum;
    return BSLookAtModifierBoneDataAXIS_COLOREnum;
}
}   // namespace ns_init_BSLookAtModifierBoneDataClass_Members
