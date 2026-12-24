// Functions of Havok/behavior/utilities/classes/reflections/hkbCustomTestGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142b03ee0
namespace ns_init_hkbCustomTestGeneratorAnnotatedTypesClass {
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass[];
extern unsigned char hkbCustomTestGeneratorBoneTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorAnnotatedTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorAnnotatedTypesClass, "hkbCustomTestGeneratorAnnotatedTypes", hkbCustomTestGeneratorBoneTypesClass, 1664, 0, 0, 0, 0, hkbCustomTestGeneratorAnnotatedTypesClass_Members, 44, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorAnnotatedTypesClass

// @f4 0x142b03f50
namespace ns_init_hkbCustomTestGeneratorAnnotatedTypesTypeInfo {
extern const char* hkbCustomTestGeneratorAnnotatedTypesTypeInfo;
extern const char* hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_scopedName;
extern void* hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_size;
void* getVtablehkbCustomTestGeneratorAnnotatedTypes();
void finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(void* apObject);

void init_hkbCustomTestGeneratorAnnotatedTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorAnnotatedTypes();
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo = "hkbCustomTestGeneratorAnnotatedTypes";
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_scopedName = "!hkbCustomTestGeneratorAnnotatedTypes";
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes;
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes;
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_vtable = pType;
	hkbCustomTestGeneratorAnnotatedTypesTypeInfo_m_size = 0x680;
}
}   // namespace ns_init_hkbCustomTestGeneratorAnnotatedTypesTypeInfo

// @f4 0x142b03fb0
namespace ns_init_hkbCustomTestGeneratorBoneTypesClass {
extern unsigned char hkbCustomTestGeneratorBoneTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorBoneTypesClass[];
extern unsigned char hkbCustomTestGeneratorNestedTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorBoneTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorBoneTypesClass, "hkbCustomTestGeneratorBoneTypes", hkbCustomTestGeneratorNestedTypesClass, 1472, 0, 0, 0, 0, hkbCustomTestGeneratorBoneTypesClass_Members, 14, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorBoneTypesClass

// @f4 0x142b04020
namespace ns_init_hkbCustomTestGeneratorBoneTypesTypeInfo {
extern const char* hkbCustomTestGeneratorBoneTypesTypeInfo;
extern const char* hkbCustomTestGeneratorBoneTypesTypeInfo_m_scopedName;
extern void* hkbCustomTestGeneratorBoneTypesTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCustomTestGeneratorBoneTypesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCustomTestGeneratorBoneTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorBoneTypesTypeInfo_m_size;
void* getVtablehkbCustomTestGeneratorBoneTypes();
void finishLoadedObjecthkbCustomTestGeneratorBoneTypes(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes(void* apObject);

void init_hkbCustomTestGeneratorBoneTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorBoneTypes();
	hkbCustomTestGeneratorBoneTypesTypeInfo = "hkbCustomTestGeneratorBoneTypes";
	hkbCustomTestGeneratorBoneTypesTypeInfo_m_scopedName = "!hkbCustomTestGeneratorBoneTypes";
	hkbCustomTestGeneratorBoneTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorBoneTypes;
	hkbCustomTestGeneratorBoneTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes;
	hkbCustomTestGeneratorBoneTypesTypeInfo_m_vtable = pType;
	hkbCustomTestGeneratorBoneTypesTypeInfo_m_size = 0x5c0;
}
}   // namespace ns_init_hkbCustomTestGeneratorBoneTypesTypeInfo

// @f4 0x142b04080
namespace ns_init_hkbCustomTestGeneratorClass {
extern unsigned char hkbCustomTestGenerator_Members[];
extern unsigned char hkbCustomTestGenerator_Attributes[];
extern unsigned char hkbCustomTestGeneratorClass[];
extern unsigned char hkbCustomTestGeneratorAnnotatedTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, uint32_t);

void init_hkbCustomTestGeneratorClass()
{
    hkClass_ctor(hkbCustomTestGeneratorClass, "hkbCustomTestGenerator", hkbCustomTestGeneratorAnnotatedTypesClass, 1680, 0, 0, 0, 0, hkbCustomTestGenerator_Members, 2, 0, hkbCustomTestGenerator_Attributes, 0, 4);
}
}   // namespace ns_init_hkbCustomTestGeneratorClass

// @f4 0x142b040f0
namespace ns_init_hkbCustomTestGeneratorComplexTypesClass {
extern unsigned char hkbCustomTestGeneratorComplexTypesEnums[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass[];
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorComplexTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorComplexTypesClass, "hkbCustomTestGeneratorComplexTypes", hkbCustomTestGeneratorSimpleTypesClass, 384, 0, 0, hkbCustomTestGeneratorComplexTypesEnums, 2, hkbCustomTestGeneratorComplexTypesClass_Members, 29, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorComplexTypesClass

// @f4 0x142b04160
namespace ns_init_hkbCustomTestGeneratorComplexTypesClass_Members {
extern void* hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
extern void* hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_4_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_5_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_6_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_7_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_8_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_9_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_10_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_11_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_12_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_13_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_14_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_15_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_16_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_17_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_18_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_19_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_20_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_21_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_22_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_23_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_24_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_25_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_26_m_enum;
extern void* hkbCustomTestGeneratorComplexTypesClass_Members_27_m_enum;

void* init_hkbCustomTestGeneratorComplexTypesClass_Members()
{
    hkbCustomTestGeneratorComplexTypesClass_Members_4_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_5_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_6_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_7_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_8_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_9_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_10_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_11_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_12_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_13_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_14_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_15_m_enum = hkbCustomTestGeneratorComplexTypesCustomEnumEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_16_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_17_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_18_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_19_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_20_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_21_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_22_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_23_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_24_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_25_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_26_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    hkbCustomTestGeneratorComplexTypesClass_Members_27_m_enum = hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
    return hkbCustomTestGeneratorComplexTypesCustomFlagEnum;
}
}   // namespace ns_init_hkbCustomTestGeneratorComplexTypesClass_Members

// @f4 0x142b04220
namespace ns_init_hkbCustomTestGeneratorComplexTypesTypeInfo {
extern const void* hkbCustomTestGeneratorComplexTypesTypeInfo;
extern const void* hkbCustomTestGeneratorComplexTypesTypeInfo_m_scopedName;
extern void (*hkbCustomTestGeneratorComplexTypesTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCustomTestGeneratorComplexTypesTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCustomTestGeneratorComplexTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorComplexTypesTypeInfo_m_size;
extern char string_2081[];
extern char string_2082[];
void* getVtablehkbCustomTestGeneratorComplexTypes();
void finishLoadedObjecthkbCustomTestGeneratorComplexTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes();

void init_hkbCustomTestGeneratorComplexTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorComplexTypes();
	hkbCustomTestGeneratorComplexTypesTypeInfo = string_2081;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_scopedName = string_2082;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorComplexTypes;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_vtable = pResult;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_size = 0x180;
}
}   // namespace ns_init_hkbCustomTestGeneratorComplexTypesTypeInfo

// @f4 0x142b04280
namespace ns_init_hkbCustomTestGeneratorHiddenTypesClass {
extern unsigned char hkbCustomTestGeneratorHiddenTypes_Members[];
extern unsigned char hkbReferencePoseGeneratorClass[];
extern unsigned char hkbCustomTestGeneratorHiddenTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorHiddenTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorHiddenTypesClass, "hkbCustomTestGeneratorHiddenTypes", hkbReferencePoseGeneratorClass, 152, 0, 0, 0, 0, hkbCustomTestGeneratorHiddenTypes_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorHiddenTypesClass

// @f4 0x142b042f0
namespace ns_init_hkbCustomTestGeneratorHiddenTypesTypeInfo {
extern const void* hkbCustomTestGeneratorHiddenTypesTypeInfo;
extern const void* hkbCustomTestGeneratorHiddenTypesTypeInfo_m_scopedName;
extern void (*hkbCustomTestGeneratorHiddenTypesTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCustomTestGeneratorHiddenTypesTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCustomTestGeneratorHiddenTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorHiddenTypesTypeInfo_m_size;
extern char string_2083[];
extern char string_2084[];
void* getVtablehkbCustomTestGeneratorHiddenTypes();
void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes();

void init_hkbCustomTestGeneratorHiddenTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorHiddenTypes();
	hkbCustomTestGeneratorHiddenTypesTypeInfo = string_2083;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_scopedName = string_2084;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorHiddenTypes;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_vtable = pResult;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_size = 0x98;
}
}   // namespace ns_init_hkbCustomTestGeneratorHiddenTypesTypeInfo

// @f4 0x142b04350
namespace ns_init_hkbCustomTestGeneratorNestedTypesBaseClass {
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass_Members[];
extern unsigned char hkbCustomTestGeneratorComplexTypesClass[];
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorNestedTypesBaseClass()
{
    hkClass_ctor(hkbCustomTestGeneratorNestedTypesBaseClass, "hkbCustomTestGeneratorNestedTypesBase", hkbCustomTestGeneratorComplexTypesClass, 704, 0, 0, 0, 0, hkbCustomTestGeneratorNestedTypesBaseClass_Members, 23, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorNestedTypesBaseClass

// @f4 0x142b043c0
namespace ns_init_hkbCustomTestGeneratorNestedTypesBaseTypeInfo {
extern const char* hkbCustomTestGeneratorNestedTypesBaseTypeInfo;
extern const char* hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_scopedName;
extern void* hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_size;
void* getVtablehkbCustomTestGeneratorNestedTypesBase();
void finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase(void* apObject);

void init_hkbCustomTestGeneratorNestedTypesBaseTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorNestedTypesBase();
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo = "hkbCustomTestGeneratorNestedTypesBase";
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_scopedName = "!hkbCustomTestGeneratorNestedTypesBase";
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase;
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase;
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_vtable = pType;
	hkbCustomTestGeneratorNestedTypesBaseTypeInfo_m_size = 0x2c0;
}
}   // namespace ns_init_hkbCustomTestGeneratorNestedTypesBaseTypeInfo

// @f4 0x142b04420
namespace ns_init_hkbCustomTestGeneratorNestedTypesClass {
extern unsigned char hkbCustomTestGeneratorNestedTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorNestedTypesClass[];
extern unsigned char hkbCustomTestGeneratorNestedTypesBaseClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbCustomTestGeneratorNestedTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorNestedTypesClass, "hkbCustomTestGeneratorNestedTypes", hkbCustomTestGeneratorNestedTypesBaseClass, 1424, 0, 0, 0, 0, hkbCustomTestGeneratorNestedTypesClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorNestedTypesClass

// @f4 0x142b04490
namespace ns_init_hkbCustomTestGeneratorNestedTypesTypeInfo {
extern const char* hkbCustomTestGeneratorNestedTypesTypeInfo;
extern const char* hkbCustomTestGeneratorNestedTypesTypeInfo_m_scopedName;
extern void* hkbCustomTestGeneratorNestedTypesTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCustomTestGeneratorNestedTypesTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCustomTestGeneratorNestedTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorNestedTypesTypeInfo_m_size;
void* getVtablehkbCustomTestGeneratorNestedTypes();
void finishLoadedObjecthkbCustomTestGeneratorNestedTypes(void* apObject);
void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes(void* apObject);

void init_hkbCustomTestGeneratorNestedTypesTypeInfo()
{
	void* pType = getVtablehkbCustomTestGeneratorNestedTypes();
	hkbCustomTestGeneratorNestedTypesTypeInfo = "hkbCustomTestGeneratorNestedTypes";
	hkbCustomTestGeneratorNestedTypesTypeInfo_m_scopedName = "!hkbCustomTestGeneratorNestedTypes";
	hkbCustomTestGeneratorNestedTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorNestedTypes;
	hkbCustomTestGeneratorNestedTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes;
	hkbCustomTestGeneratorNestedTypesTypeInfo_m_vtable = pType;
	hkbCustomTestGeneratorNestedTypesTypeInfo_m_size = 0x590;
}
}   // namespace ns_init_hkbCustomTestGeneratorNestedTypesTypeInfo

// @f4 0x142b044f0
namespace ns_init_hkbCustomTestGeneratorSimpleTypesClass {
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass_Members[];
extern unsigned char hkbCustomTestGeneratorSimpleTypes_Default[];
extern unsigned char hkbCustomTestGeneratorHiddenTypesClass[];
extern unsigned char hkbCustomTestGeneratorSimpleTypesClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbCustomTestGeneratorSimpleTypesClass()
{
    hkClass_ctor(hkbCustomTestGeneratorSimpleTypesClass, "hkbCustomTestGeneratorSimpleTypes", hkbCustomTestGeneratorHiddenTypesClass, 256, 0, 0, 0, 0, hkbCustomTestGeneratorSimpleTypesClass_Members, 29, hkbCustomTestGeneratorSimpleTypes_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbCustomTestGeneratorSimpleTypesClass

// @f4 0x142b04560
namespace ns_init_hkbCustomTestGeneratorSimpleTypesTypeInfo {
extern const void* hkbCustomTestGeneratorSimpleTypesTypeInfo;
extern const void* hkbCustomTestGeneratorSimpleTypesTypeInfo_m_scopedName;
extern void (*hkbCustomTestGeneratorSimpleTypesTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCustomTestGeneratorSimpleTypesTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCustomTestGeneratorSimpleTypesTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorSimpleTypesTypeInfo_m_size;
extern char string_2085[];
extern char string_2086[];
void* getVtablehkbCustomTestGeneratorSimpleTypes_hkbCustomTestGeneratorReflection();
void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes();

void init_hkbCustomTestGeneratorSimpleTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorSimpleTypes_hkbCustomTestGeneratorReflection();
	hkbCustomTestGeneratorSimpleTypesTypeInfo = string_2085;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_scopedName = string_2086;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGeneratorSimpleTypes;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_vtable = pResult;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_size = 0x100;
}
}   // namespace ns_init_hkbCustomTestGeneratorSimpleTypesTypeInfo

// @f4 0x142b045c0
namespace ns_init_hkbCustomTestGeneratorTypeInfo {
extern const char* hkbCustomTestGeneratorTypeInfo;
extern const char* hkbCustomTestGeneratorTypeInfo_m_scopedName;
extern void* hkbCustomTestGeneratorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbCustomTestGeneratorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbCustomTestGeneratorTypeInfo_m_vtable;
extern unsigned __int64 hkbCustomTestGeneratorTypeInfo_m_size;
void* getVtablehkbCustomTestGenerator();
void finishLoadedObjecthkbCustomTestGenerator(void* apObject);
void cleanupLoadedObjecthkbCustomTestGenerator(void* apObject);

void init_hkbCustomTestGeneratorTypeInfo()
{
	void* pType = getVtablehkbCustomTestGenerator();
	hkbCustomTestGeneratorTypeInfo = "hkbCustomTestGenerator";
	hkbCustomTestGeneratorTypeInfo_m_scopedName = "!hkbCustomTestGenerator";
	hkbCustomTestGeneratorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCustomTestGenerator;
	hkbCustomTestGeneratorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCustomTestGenerator;
	hkbCustomTestGeneratorTypeInfo_m_vtable = pType;
	hkbCustomTestGeneratorTypeInfo_m_size = 0x690;
}
}   // namespace ns_init_hkbCustomTestGeneratorTypeInfo
