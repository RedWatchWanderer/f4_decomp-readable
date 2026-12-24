// Functions of Havok/physics/physics/classes/reflections/hknpScaledConvexShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141defc20
namespace ns_finishLoadedObjecthknpScaledConvexShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpScaledConvexShape(void* apThis)
{
	if (apThis)
		hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpScaledConvexShape

// @f4 0x141defc40
namespace ns_cleanupLoadedObjecthknpScaledConvexShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpScaledConvexShape

// @f4 0x141defc50
namespace ns_getVtablehknpScaledConvexShape {
// src: PC_PDB_2019 0x141defc50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpScaledConvexShape
{
public:
	hknpScaledConvexShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpScaledConvexShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpScaledConvexShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehknpScaledConvexShape

// @f4 0x141defc80
namespace ns_finishLoadedObjecthknpScaledConvexShapeBase {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpScaledConvexShapeBase(void* apThis)
{
	if (apThis)
		hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpScaledConvexShapeBase

// @f4 0x141defca0
namespace ns_cleanupLoadedObjecthknpScaledConvexShapeBase {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShapeBase(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpScaledConvexShapeBase

// @f4 0x141defcb0
namespace ns_getVtablehknpScaledConvexShapeBase {
// src: PC_PDB_2019 0x141defcb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehknpScaledConvexShapeBase()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpScaledConvexShapeBase shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehknpScaledConvexShapeBase

// @f4 0x142b05630
namespace ns_init_hknpScaledConvexShapeBaseClass {
extern unsigned char hknpScaledConvexShapeBase_Members[];
extern unsigned char hknpScaledConvexShapeBaseClass[];
extern unsigned char hknpDecoratorShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpScaledConvexShapeBaseClass()
{
    hkClass_ctor(hknpScaledConvexShapeBaseClass, "hknpScaledConvexShapeBase", hknpDecoratorShapeClass, 96, 0, 0, 0, 0, hknpScaledConvexShapeBase_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hknpScaledConvexShapeBaseClass

// @f4 0x142b056a0
namespace ns_init_hknpScaledConvexShapeBaseTypeInfo {
extern const char* hknpScaledConvexShapeBaseTypeInfo;
extern const char* hknpScaledConvexShapeBaseTypeInfo_m_scopedName;
extern void* hknpScaledConvexShapeBaseTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpScaledConvexShapeBaseTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpScaledConvexShapeBaseTypeInfo_m_vtable;
extern unsigned __int64 hknpScaledConvexShapeBaseTypeInfo_m_size;
void* getVtablehknpScaledConvexShapeBase();
void finishLoadedObjecthknpScaledConvexShapeBase(void* apObject);
void cleanupLoadedObjecthknpScaledConvexShapeBase(void* apObject);

void init_hknpScaledConvexShapeBaseTypeInfo()
{
	void* pType = getVtablehknpScaledConvexShapeBase();
	hknpScaledConvexShapeBaseTypeInfo = "hknpScaledConvexShapeBase";
	hknpScaledConvexShapeBaseTypeInfo_m_scopedName = "!hknpScaledConvexShapeBase";
	hknpScaledConvexShapeBaseTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpScaledConvexShapeBase;
	hknpScaledConvexShapeBaseTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpScaledConvexShapeBase;
	hknpScaledConvexShapeBaseTypeInfo_m_vtable = pType;
	hknpScaledConvexShapeBaseTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hknpScaledConvexShapeBaseTypeInfo

// @f4 0x142b05700
namespace ns_init_hknpScaledConvexShapeClass {
struct HavokClass;
struct HavokMember;
struct HavokEnum;
struct HavokInterface;
struct HavokAttribute;

extern HavokClass hknpScaledConvexShapeClass;
extern HavokClass hknpScaledConvexShapeBaseClass;
extern const HavokMember hknpScaledConvexShape_Members;

void hkClass_ctor(HavokClass* descriptor, const char* name, const HavokClass* parent,
                   uint32_t objectSize, const HavokInterface* interfaces, uint32_t interfaceCount,
                   const HavokEnum* enums, uint32_t enumCount, const HavokMember* members,
                   uint32_t memberCount, const void* defaults, const HavokAttribute* attributes,
                   uint32_t flags, uint32_t version);

void init_hknpScaledConvexShapeClass()
{
    hkClass_ctor(&hknpScaledConvexShapeClass, "hknpScaledConvexShape", &hknpScaledConvexShapeBaseClass,
                   0x70, 0, 0, 0, 0, &hknpScaledConvexShape_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpScaledConvexShapeClass

// @f4 0x142b05770
namespace ns_init_hknpScaledConvexShapeTypeInfo {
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

extern hkTypeInfo hknpScaledConvexShapeTypeInfo;
const void* getVtablehknpScaledConvexShape();
void finishLoadedObjecthknpScaledConvexShape(void* object, int finishing);
void cleanupLoadedObjecthknpScaledConvexShape(void* object);

// src: string ("hknpScaledConvexShape" type info registration)
void InitTypeInfo_hknpScaledConvexShape()
{
    const void* vtable = getVtablehknpScaledConvexShape();
    hknpScaledConvexShapeTypeInfo.typeName = "hknpScaledConvexShape";
    hknpScaledConvexShapeTypeInfo.scopedName = "!hknpScaledConvexShape";
    hknpScaledConvexShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpScaledConvexShape;
    hknpScaledConvexShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpScaledConvexShape;
    hknpScaledConvexShapeTypeInfo.vtable = vtable;
    hknpScaledConvexShapeTypeInfo.size = 0x70;
}
}   // namespace ns_init_hknpScaledConvexShapeTypeInfo
