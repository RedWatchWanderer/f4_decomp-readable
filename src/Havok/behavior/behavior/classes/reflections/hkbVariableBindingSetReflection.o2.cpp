// Functions of Havok/behavior/behavior/classes/reflections/hkbVariableBindingSetReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae9370
namespace ns_init_hkbVariableBindingSet_Binding_Members {
extern uint64_t hkbVariableBindingSetBindingBindingTypeEnum;
extern uint64_t hkbVariableBindingSet_Binding_Members_7_m_enum;

void init_hkbVariableBindingSet_Binding_Members()
{
    hkbVariableBindingSet_Binding_Members_7_m_enum = hkbVariableBindingSetBindingBindingTypeEnum;
}
}   // namespace ns_init_hkbVariableBindingSet_Binding_Members

// @f4 0x142ae9380
namespace ns_init_hkbVariableBindingSetBindingClass {
extern unsigned char hkbVariableBindingSetBindingEnums[];
extern unsigned char hkbVariableBindingSetBinding_Default[];
extern unsigned char hkbVariableBindingSet_Binding_Members[];
extern unsigned char hkbVariableBindingSetBindingClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetBindingClass()
{
    hkClass_ctor(hkbVariableBindingSetBindingClass, "hkbVariableBindingSetBinding", 0, 40, 0, 0, hkbVariableBindingSetBindingEnums, 2, hkbVariableBindingSet_Binding_Members, 11, hkbVariableBindingSetBinding_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbVariableBindingSetBindingClass

// @f4 0x142ae9400
namespace ns_init_hkbVariableBindingSetClass {
extern unsigned char hkbVariableBindingSet_Default[];
extern unsigned char hkbVariableBindingSet_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbVariableBindingSetClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetClass()
{
    hkClass_ctor(hkbVariableBindingSetClass, "hkbVariableBindingSet", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbVariableBindingSet_Members, 4, hkbVariableBindingSet_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbVariableBindingSetClass

// @f4 0x142ae9470
namespace ns_init_hkbVariableBindingSetTypeInfo {
extern uint64_t hkbVariableBindingSetTypeInfo_m_size;
extern const char* hkbVariableBindingSetTypeInfo;
extern void* hkbVariableBindingSetTypeInfo_m_vtable;
extern const char* hkbVariableBindingSetTypeInfo_m_scopedName;
extern void (*hkbVariableBindingSetTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbVariableBindingSetTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbVariableBindingSet();
void finishLoadedObjecthkbVariableBindingSet();
void cleanupLoadedObjecthkbVariableBindingSet();

// Fills a global class descriptor record.
void init_hkbVariableBindingSetTypeInfo()
{
    void* parent = getVtablehkbVariableBindingSet();
    hkbVariableBindingSetTypeInfo_m_size = 0x28;
    hkbVariableBindingSetTypeInfo = "hkbVariableBindingSet";
    hkbVariableBindingSetTypeInfo_m_scopedName = "!hkbVariableBindingSet";
    hkbVariableBindingSetTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbVariableBindingSet;
    hkbVariableBindingSetTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbVariableBindingSet;
    hkbVariableBindingSetTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbVariableBindingSetTypeInfo
