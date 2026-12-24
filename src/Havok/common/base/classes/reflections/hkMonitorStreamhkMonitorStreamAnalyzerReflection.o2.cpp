// Functions of Havok/common/base/classes/reflections/hkMonitorStreamhkMonitorStreamAnalyzerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142aea1d0
namespace ns_init_hkMonitorStreamColorTableClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkMonitorStreamColorTableClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkMonitorStreamColorTableClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkMonitorStreamColorTableClass()
{
    hkClass_ctor(hkMonitorStreamColorTableClass, "hkMonitorStreamColorTable", hkReferencedObjectClass_2, 40,
                  0, 0, 0, 0, hkMonitorStreamColorTableClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamColorTableClass

// @f4 0x142aea240
namespace ns_init_hkMonitorStreamColorTableColorPairClass {
extern unsigned char hkMonitorStreamColorTable_ColorPairClass_Members[];
extern unsigned char hkMonitorStreamColorTableColorPairClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamColorTableColorPairClass()
{
    hkClass_ctor(hkMonitorStreamColorTableColorPairClass, "hkMonitorStreamColorTableColorPair", 0, 16, 0, 0, 0, 0, hkMonitorStreamColorTable_ColorPairClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamColorTableColorPairClass

// @f4 0x142aea2a0
namespace ns_init_hkMonitorStreamColorTableTypeInfo {
// Havok's description of a serializable class.  src: Havok SDK naming (reasoned from the fields this code fills)
struct hkTypeInfo {
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void* object, int finishing);
    void (*m_cleanupLoadedObjectFunction)(void* object);
    const void* m_vtable;
    size_t m_size;
};

extern hkTypeInfo hkMonitorStreamColorTableTypeInfo;

void finishLoadedObjecthkMonitorStreamColorTable(void* object, int finishing);
void cleanupLoadedObjecthkMonitorStreamColorTable(void* object);
const void* getVtablehkMonitorStreamColorTable();

// Start-up construction of the type description of hkMonitorStreamColorTable.
// src: STRING "hkMonitorStreamColorTable"
void init_hkMonitorStreamColorTableTypeInfo()
{
    const void* vtable = getVtablehkMonitorStreamColorTable();
    hkMonitorStreamColorTableTypeInfo.m_typeName = "hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_scopedName = "!hkMonitorStreamColorTable";
    hkMonitorStreamColorTableTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkMonitorStreamColorTable;
    hkMonitorStreamColorTableTypeInfo.m_vtable = vtable;
    hkMonitorStreamColorTableTypeInfo.m_size = 0x28;
}
}   // namespace ns_init_hkMonitorStreamColorTableTypeInfo

// @f4 0x142aea300
namespace ns_init_hkMonitorStreamFrameInfoClass {
extern unsigned char hkMonitorStreamFrameInfoEnums[];
extern unsigned char hkMonitorStreamFrameInfoClass_Members[];
extern unsigned char hkMonitorStreamFrameInfoClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamFrameInfoClass()
{
    hkClass_ctor(hkMonitorStreamFrameInfoClass, "hkMonitorStreamFrameInfo", 0, 40, 0, 0, hkMonitorStreamFrameInfoEnums, 1, hkMonitorStreamFrameInfoClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamFrameInfoClass

// @f4 0x142aea370
namespace ns_init_hkMonitorStreamFrameInfoClass_Members {
extern uint64_t hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
extern uint64_t hkMonitorStreamFrameInfoClass_Members_3_m_enum;

void init_hkMonitorStreamFrameInfoClass_Members()
{
    hkMonitorStreamFrameInfoClass_Members_3_m_enum = hkMonitorStreamFrameInfoAbsoluteTimeCounterEnum;
}
}   // namespace ns_init_hkMonitorStreamFrameInfoClass_Members

// @f4 0x142aea380
namespace ns_init_hkMonitorStreamStringMapClass {
extern unsigned char hkMonitorStreamStringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapClass_2[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapClass_2, "hkMonitorStreamStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMapClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamStringMapClass

// @f4 0x142aea3e0
namespace ns_init_hkMonitorStreamStringMapStringMapClass {
extern unsigned char hkMonitorStreamStringMap_StringMapClass_Members[];
extern unsigned char hkMonitorStreamStringMapStringMapClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMonitorStreamStringMapStringMapClass()
{
    hkClass_ctor(hkMonitorStreamStringMapStringMapClass, "hkMonitorStreamStringMapStringMap", 0, 16, 0, 0, 0, 0, hkMonitorStreamStringMap_StringMapClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkMonitorStreamStringMapStringMapClass
