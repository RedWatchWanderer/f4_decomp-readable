// Functions of Havok/physics/physics/classes/reflections/hknpMaskedShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141e06590
namespace ns_finishLoadedObjecthknpMaskedShapeMaskWrapper {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpMaskedShapeMaskWrapper(void* apThis)
{
	if (apThis)
		hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpMaskedShapeMaskWrapper

// @f4 0x141e065b0
namespace ns_cleanupLoadedObjecthknpMaskedShapeMaskWrapper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShapeMaskWrapper(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaskedShapeMaskWrapper

// @f4 0x141e065c0
namespace ns_getVtablehknpMaskedShapeMaskWrapper {
// src: PC_PDB_2019 0x141e065c0
// getVtablehknpMaskedShapeMaskWrapper
// Returns the vtable pointer a freshly constructed masked shape wrapper carries in
// its first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hknpMaskedShape
{
public:
    class MaskWrapper
    {
    public:
        void* m_vtable;              // 0x00, set by the constructor
        unsigned char m_data[0x8];   // 0x08
    };
};

void hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(hknpMaskedShape::MaskWrapper* wrapper, hkFinishLoadedObjectFlag flag);

void* getVtablehknpMaskedShapeMaskWrapper()
{
    hknpMaskedShape::MaskWrapper u;
    hknpMaskedShape_MaskWrapper_ctor_hkFinishLoadedObjectFlag(&u, hkFinishLoadedObjectFlag());
    return u.m_vtable;
}
}   // namespace ns_getVtablehknpMaskedShapeMaskWrapper

// @f4 0x141e065e0
namespace ns_finishLoadedObjecthknpMaskedShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpMaskedShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpMaskedShape(void* apThis)
{
	if (apThis)
		hknpMaskedShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpMaskedShape

// @f4 0x141e06600
namespace ns_cleanupLoadedObjecthknpMaskedShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpMaskedShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpMaskedShape

// @f4 0x141e06610
namespace ns_getVtablehknpMaskedShape {
// src: REASONED 0x141e06610
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpMaskedShape
{
public:
	hknpMaskedShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpMaskedShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpMaskedShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehknpMaskedShape

// @f4 0x142b11230
namespace ns_init_hknpMaskedShapeClass {
extern unsigned char hknpMaskedShape_Attributes[];
extern unsigned char hknpMaskedShape_Members[];
extern unsigned char hknpDecoratorShapeClass[];
extern unsigned char hknpMaskedShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, void*, int, int);

void init_hknpMaskedShapeClass()
{
    hkClass_ctor(hknpMaskedShapeClass, "hknpMaskedShape", hknpDecoratorShapeClass, 112, 0, 0, 0, 0, hknpMaskedShape_Members, 4, 0, hknpMaskedShape_Attributes, 0, 0);
}
}   // namespace ns_init_hknpMaskedShapeClass

// @f4 0x142b112a0
namespace ns_init_hknpMaskedShapeMaskWrapperClass {
extern unsigned char hknpMaskedShape_MaskWrapperClass_Members[];
extern unsigned char hknpMaskedShapeMaskWrapperClass[];
extern unsigned char hknpShapeKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMaskedShapeMaskWrapperClass()
{
    hkClass_ctor(hknpMaskedShapeMaskWrapperClass, "hknpMaskedShapeMaskWrapper", hknpShapeKeyMaskClass, 16, 0, 0, 0, 0, hknpMaskedShape_MaskWrapperClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMaskedShapeMaskWrapperClass

// @f4 0x142b11310
namespace ns_init_hknpMaskedShapeMaskWrapperTypeInfo {
extern const void* hknpMaskedShapeMaskWrapperTypeInfo;
extern const void* hknpMaskedShapeMaskWrapperTypeInfo_m_scopedName;
extern void (*hknpMaskedShapeMaskWrapperTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpMaskedShapeMaskWrapperTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpMaskedShapeMaskWrapperTypeInfo_m_vtable;
extern unsigned __int64 hknpMaskedShapeMaskWrapperTypeInfo_m_size;
extern char string_2260[];
extern char string_2261[];
void* getVtablehknpMaskedShapeMaskWrapper_hknpMaskedShapeReflection();
void finishLoadedObjecthknpMaskedShapeMaskWrapper();
void cleanupLoadedObjecthknpMaskedShapeMaskWrapper();

void init_hknpMaskedShapeMaskWrapperTypeInfo()
{
	void* pResult = getVtablehknpMaskedShapeMaskWrapper_hknpMaskedShapeReflection();
	hknpMaskedShapeMaskWrapperTypeInfo = string_2260;
	hknpMaskedShapeMaskWrapperTypeInfo_m_scopedName = string_2261;
	hknpMaskedShapeMaskWrapperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpMaskedShapeMaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpMaskedShapeMaskWrapper;
	hknpMaskedShapeMaskWrapperTypeInfo_m_vtable = pResult;
	hknpMaskedShapeMaskWrapperTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hknpMaskedShapeMaskWrapperTypeInfo

// @f4 0x142b11370
namespace ns_init_hknpMaskedShapeTypeInfo {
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

extern hkTypeInfo hknpMaskedShapeTypeInfo;
const void* getVtablehknpMaskedShape_hknpMaskedShapeReflection();
void finishLoadedObjecthknpMaskedShape(void* object, int finishing);
void cleanupLoadedObjecthknpMaskedShape(void* object);

// src: string ("hknpMaskedShape" type info registration)
void InitTypeInfo_hknpMaskedShape()
{
    const void* vtable = getVtablehknpMaskedShape_hknpMaskedShapeReflection();
    hknpMaskedShapeTypeInfo.typeName = "hknpMaskedShape";
    hknpMaskedShapeTypeInfo.scopedName = "!hknpMaskedShape";
    hknpMaskedShapeTypeInfo.finishLoadedObject = finishLoadedObjecthknpMaskedShape;
    hknpMaskedShapeTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthknpMaskedShape;
    hknpMaskedShapeTypeInfo.vtable = vtable;
    hknpMaskedShapeTypeInfo.size = 0x70;
}
}   // namespace ns_init_hknpMaskedShapeTypeInfo
