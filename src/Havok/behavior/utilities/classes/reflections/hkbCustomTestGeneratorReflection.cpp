// Functions of Havok/behavior/utilities/classes/reflections/hkbCustomTestGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dedf30
namespace ns_finishLoadedObjecthkbCustomTestGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGenerator(void* apThis)
{
	if (apThis)
		hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGenerator

// @f4 0x141dedf50
namespace ns_cleanupLoadedObjecthkbCustomTestGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGenerator

// @f4 0x141dedf60
namespace ns_getVtablehkbCustomTestGenerator {
void hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t value);

uint64_t getVtablehkbCustomTestGenerator()
{
    uint8_t buffer[0x690];
    hkbCustomTestGenerator_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *reinterpret_cast<uint64_t*>(buffer);
}
}   // namespace ns_getVtablehkbCustomTestGenerator

// @f4 0x141dedf90
namespace ns_finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorAnnotatedTypes

// @f4 0x141dedfb0
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorAnnotatedTypes

// @f4 0x141dedfc0
namespace ns_getVtablehkbCustomTestGeneratorAnnotatedTypes {
// src: PC_PDB_2019 0x141dedfc0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hkbCustomTestGeneratorAnnotatedTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
    void* m_unknown140;
    void* m_unknown148;
    void* m_unknown150;
    void* m_unknown158;
    void* m_unknown160;
    void* m_unknown168;
    void* m_unknown170;
    void* m_unknown178;
    void* m_unknown180;
    void* m_unknown188;
    void* m_unknown190;
    void* m_unknown198;
    void* m_unknown1a0;
    void* m_unknown1a8;
    void* m_unknown1b0;
    void* m_unknown1b8;
    void* m_unknown1c0;
    void* m_unknown1c8;
    void* m_unknown1d0;
    void* m_unknown1d8;
    void* m_unknown1e0;
    void* m_unknown1e8;
    void* m_unknown1f0;
    void* m_unknown1f8;
    void* m_unknown200;
    void* m_unknown208;
    void* m_unknown210;
    void* m_unknown218;
    void* m_unknown220;
    void* m_unknown228;
    void* m_unknown230;
    void* m_unknown238;
    void* m_unknown240;
    void* m_unknown248;
    void* m_unknown250;
    void* m_unknown258;
    void* m_unknown260;
    void* m_unknown268;
    void* m_unknown270;
    void* m_unknown278;
    void* m_unknown280;
    void* m_unknown288;
    void* m_unknown290;
    void* m_unknown298;
    void* m_unknown2a0;
    void* m_unknown2a8;
    void* m_unknown2b0;
    void* m_unknown2b8;
    void* m_unknown2c0;
    void* m_unknown2c8;
    void* m_unknown2d0;
    void* m_unknown2d8;
    void* m_unknown2e0;
    void* m_unknown2e8;
    void* m_unknown2f0;
    void* m_unknown2f8;
    void* m_unknown300;
    void* m_unknown308;
    void* m_unknown310;
    void* m_unknown318;
    void* m_unknown320;
    void* m_unknown328;
    void* m_unknown330;
    void* m_unknown338;
    void* m_unknown340;
    void* m_unknown348;
    void* m_unknown350;
    void* m_unknown358;
    void* m_unknown360;
    void* m_unknown368;
    void* m_unknown370;
    void* m_unknown378;
    void* m_unknown380;
    void* m_unknown388;
    void* m_unknown390;
    void* m_unknown398;
    void* m_unknown3a0;
    void* m_unknown3a8;
    void* m_unknown3b0;
    void* m_unknown3b8;
    void* m_unknown3c0;
    void* m_unknown3c8;
    void* m_unknown3d0;
    void* m_unknown3d8;
    void* m_unknown3e0;
    void* m_unknown3e8;
    void* m_unknown3f0;
    void* m_unknown3f8;
    void* m_unknown400;
    void* m_unknown408;
    void* m_unknown410;
    void* m_unknown418;
    void* m_unknown420;
    void* m_unknown428;
    void* m_unknown430;
    void* m_unknown438;
    void* m_unknown440;
    void* m_unknown448;
    void* m_unknown450;
    void* m_unknown458;
    void* m_unknown460;
    void* m_unknown468;
    void* m_unknown470;
    void* m_unknown478;
    void* m_unknown480;
    void* m_unknown488;
    void* m_unknown490;
    void* m_unknown498;
    void* m_unknown4a0;
    void* m_unknown4a8;
    void* m_unknown4b0;
    void* m_unknown4b8;
    void* m_unknown4c0;
    void* m_unknown4c8;
    void* m_unknown4d0;
    void* m_unknown4d8;
    void* m_unknown4e0;
    void* m_unknown4e8;
    void* m_unknown4f0;
    void* m_unknown4f8;
    void* m_unknown500;
    void* m_unknown508;
    void* m_unknown510;
    void* m_unknown518;
    void* m_unknown520;
    void* m_unknown528;
    void* m_unknown530;
    void* m_unknown538;
    void* m_unknown540;
    void* m_unknown548;
    void* m_unknown550;
    void* m_unknown558;
    void* m_unknown560;
    void* m_unknown568;
    void* m_unknown570;
    void* m_unknown578;
    void* m_unknown580;
    void* m_unknown588;
    void* m_unknown590;
    void* m_unknown598;
    void* m_unknown5a0;
    void* m_unknown5a8;
    void* m_unknown5b0;
    void* m_unknown5b8;
    void* m_unknown5c0;
    void* m_unknown5c8;
    void* m_unknown5d0;
    void* m_unknown5d8;
    void* m_unknown5e0;
    void* m_unknown5e8;
    void* m_unknown5f0;
    void* m_unknown5f8;
    void* m_unknown600;
    void* m_unknown608;
    void* m_unknown610;
    void* m_unknown618;
    void* m_unknown620;
    void* m_unknown628;
    void* m_unknown630;
    void* m_unknown638;
    void* m_unknown640;
    void* m_unknown648;
    void* m_unknown650;
    void* m_unknown658;
    void* m_unknown660;
    void* m_unknown668;
    void* m_unknown670;
    void* m_unknown678;
};

void* getVtablehkbCustomTestGeneratorAnnotatedTypes()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hkbCustomTestGeneratorAnnotatedTypes local(flag);
    return local.m_unknown00;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorAnnotatedTypes

// @f4 0x141dedff0
namespace ns_finishLoadedObjecthkbCustomTestGeneratorBoneTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorBoneTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorBoneTypes

// @f4 0x141dee010
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorBoneTypes

// @f4 0x141dee020
namespace ns_getVtablehkbCustomTestGeneratorBoneTypes {
void hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t zero);

void* getVtablehkbCustomTestGeneratorBoneTypes()
{
    uint8_t buffer[0x5b8];
    hkbCustomTestGeneratorBoneTypes_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorBoneTypes

// @f4 0x141dee050
namespace ns_finishLoadedObjecthkbCustomTestGeneratorComplexTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorComplexTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorComplexTypes

// @f4 0x141dee070
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes

// @f4 0x141dee080
namespace ns_getVtablehkbCustomTestGeneratorComplexTypes {
void hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(void* buffer, int value);

void* getVtablehkbCustomTestGeneratorComplexTypes()
{
    uint8_t buffer[0x178];
    hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorComplexTypes

// @f4 0x141dee0b0
namespace ns_finishLoadedObjecthkbCustomTestGeneratorHiddenTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorHiddenTypes

// @f4 0x141dee0d0
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes

// @f4 0x141dee0e0
namespace ns_getVtablehkbCustomTestGeneratorHiddenTypes {
// src: REASONED - constructs an hkbCustomTestGeneratorHiddenTypes on the stack (zeroed finish flag)
// and returns the pointer-sized field at its start. Its constructor is not named in the shared map.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbCustomTestGeneratorHiddenTypes
{
public:
    void *m_first;          // 0x00
    __int64 m_rest[0x12];   // 0x08
};

void hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(void *pThis, hkFinishLoadedObjectFlag flag);

void *getVtablehkbCustomTestGeneratorHiddenTypes()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbCustomTestGeneratorHiddenTypes tmp;
    hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(&tmp, flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorHiddenTypes

// @f4 0x141dee110
namespace ns_finishLoadedObjecthkbCustomTestGeneratorNestedTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorNestedTypes_ctor(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorNestedTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorNestedTypes_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorNestedTypes

// @f4 0x141dee130
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorNestedTypes

// @f4 0x141dee140
namespace ns_getVtablehkbCustomTestGeneratorNestedTypes {
void hkbCustomTestGeneratorNestedTypes_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCustomTestGeneratorNestedTypes()
{
    uint8_t buffer[0x590];
    hkbCustomTestGeneratorNestedTypes_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorNestedTypes

// @f4 0x141dee170
namespace ns_finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorNestedTypesBase

// @f4 0x141dee190
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorNestedTypesBase

// @f4 0x141dee1a0
namespace ns_getVtablehkbCustomTestGeneratorNestedTypesBase {
void hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(void* out, uint32_t flags);

void* getVtablehkbCustomTestGeneratorNestedTypesBase()
{
    uint8_t buffer[0x2b8];
    hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorNestedTypesBase

// @f4 0x141dee1d0
namespace ns_finishLoadedObjecthkbCustomTestGeneratorSimpleTypes {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes(void* apThis)
{
	if (apThis)
		hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbCustomTestGeneratorSimpleTypes

// @f4 0x141dee1f0
namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes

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
extern char str_hkbCustomTestGeneratorComplexTypes[];
extern char str_hkbCustomTestGeneratorComplexTypes_2[];
void* getVtablehkbCustomTestGeneratorComplexTypes();
void finishLoadedObjecthkbCustomTestGeneratorComplexTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorComplexTypes();

void init_hkbCustomTestGeneratorComplexTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorComplexTypes();
	hkbCustomTestGeneratorComplexTypesTypeInfo = str_hkbCustomTestGeneratorComplexTypes;
	hkbCustomTestGeneratorComplexTypesTypeInfo_m_scopedName = str_hkbCustomTestGeneratorComplexTypes_2;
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
extern char str_hkbCustomTestGeneratorHiddenTypes[];
extern char str_hkbCustomTestGeneratorHiddenTypes_2[];
void* getVtablehkbCustomTestGeneratorHiddenTypes();
void finishLoadedObjecthkbCustomTestGeneratorHiddenTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorHiddenTypes();

void init_hkbCustomTestGeneratorHiddenTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorHiddenTypes();
	hkbCustomTestGeneratorHiddenTypesTypeInfo = str_hkbCustomTestGeneratorHiddenTypes;
	hkbCustomTestGeneratorHiddenTypesTypeInfo_m_scopedName = str_hkbCustomTestGeneratorHiddenTypes_2;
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
extern char str_hkbCustomTestGeneratorSimpleTypes[];
extern char str_hkbCustomTestGeneratorSimpleTypes_2[];
void* getVtablehkbCustomTestGeneratorSimpleTypes();
void finishLoadedObjecthkbCustomTestGeneratorSimpleTypes();
void cleanupLoadedObjecthkbCustomTestGeneratorSimpleTypes();

void init_hkbCustomTestGeneratorSimpleTypesTypeInfo()
{
	void* pResult = getVtablehkbCustomTestGeneratorSimpleTypes();
	hkbCustomTestGeneratorSimpleTypesTypeInfo = str_hkbCustomTestGeneratorSimpleTypes;
	hkbCustomTestGeneratorSimpleTypesTypeInfo_m_scopedName = str_hkbCustomTestGeneratorSimpleTypes_2;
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
