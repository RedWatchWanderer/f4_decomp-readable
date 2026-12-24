// Functions of Havok/behavior/utilities/classes/reflections/hkbAnimatedSkeletonGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x141dedc40
namespace ns_finishLoadedObjecthkbAnimatedSkeletonGenerator {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbAnimatedSkeletonGenerator(void* apThis)
{
	if (apThis)
		hkbAnimatedSkeletonGenerator_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbAnimatedSkeletonGenerator

// @f4 0x141dedc60
namespace ns_cleanupLoadedObjecthkbAnimatedSkeletonGenerator {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbAnimatedSkeletonGenerator(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbAnimatedSkeletonGenerator

// @f4 0x141dedc70
namespace ns_getVtablehkbAnimatedSkeletonGenerator {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbAnimatedSkeletonGenerator
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;

    hkbAnimatedSkeletonGenerator(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141dedc70
void* getVtablehkbAnimatedSkeletonGenerator()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbAnimatedSkeletonGenerator u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbAnimatedSkeletonGenerator
