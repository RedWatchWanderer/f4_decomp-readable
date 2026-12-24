// Functions of Havok/animation/animation/classes/reflections/hkaDirectionalReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12af0
namespace ns_finishLoadedObjecthkaDirectionalReferenceFrame {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkaDirectionalReferenceFrame_ctor(void* apThis);

void finishLoadedObjecthkaDirectionalReferenceFrame(void* apThis)
{
	if (apThis)
		hkaDirectionalReferenceFrame_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkaDirectionalReferenceFrame

// @f4 0x141e12b10
namespace ns_cleanupLoadedObjecthkaDirectionalReferenceFrame {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaDirectionalReferenceFrame(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaDirectionalReferenceFrame

// @f4 0x141e12b20
namespace ns_getVtablehkaDirectionalReferenceFrame {
// src: REASONED 0x141e12b20
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkaDirectionalReferenceFrame
{
public:
	hkaDirectionalReferenceFrame(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehkaDirectionalReferenceFrame()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkaDirectionalReferenceFrame obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkaDirectionalReferenceFrame

// @f4 0x142b13eb0
namespace ns_init_hkaDirectionalReferenceFrameClass {
extern unsigned char hkaDirectionalReferenceFrameClass_Members[];
extern unsigned char hkaParameterizedReferenceFrameClass[];
extern unsigned char hkaDirectionalReferenceFrameClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaDirectionalReferenceFrameClass()
{
    hkClass_ctor(hkaDirectionalReferenceFrameClass, "hkaDirectionalReferenceFrame", hkaParameterizedReferenceFrameClass, 112, 0, 0, 0, 0, hkaDirectionalReferenceFrameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaDirectionalReferenceFrameClass

// @f4 0x142b13f20
namespace ns_init_hkaDirectionalReferenceFrameTypeInfo {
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

extern hkTypeInfo hkaDirectionalReferenceFrameTypeInfo;
const void* getVtablehkaDirectionalReferenceFrame();
void finishLoadedObjecthkaDirectionalReferenceFrame(void* object, int finishing);
void cleanupLoadedObjecthkaDirectionalReferenceFrame(void* object);

// src: string ("hkaDirectionalReferenceFrame" type info registration)
void InitTypeInfo_hkaDirectionalReferenceFrame()
{
    const void* vtable = getVtablehkaDirectionalReferenceFrame();
    hkaDirectionalReferenceFrameTypeInfo.typeName = "hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo.scopedName = "!hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo.finishLoadedObject = finishLoadedObjecthkaDirectionalReferenceFrame;
    hkaDirectionalReferenceFrameTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkaDirectionalReferenceFrame;
    hkaDirectionalReferenceFrameTypeInfo.vtable = vtable;
    hkaDirectionalReferenceFrameTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkaDirectionalReferenceFrameTypeInfo
