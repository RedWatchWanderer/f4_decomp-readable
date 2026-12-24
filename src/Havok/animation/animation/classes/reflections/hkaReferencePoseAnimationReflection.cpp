// Functions of Havok/animation/animation/classes/reflections/hkaReferencePoseAnimationReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141e13b40
namespace ns_finishLoadedObjecthkaReferencePoseAnimation {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkaReferencePoseAnimation_vftable;

void finishLoadedObjecthkaReferencePoseAnimation(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkaReferencePoseAnimation_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkaReferencePoseAnimation

// @f4 0x141e13b60
namespace ns_cleanupLoadedObjecthkaReferencePoseAnimation {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkaReferencePoseAnimation(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaReferencePoseAnimation

// @f4 0x141e13b70
namespace ns_getVtablehkaReferencePoseAnimation {
extern unsigned char hkaReferencePoseAnimation_vftable[];

void* getVtablehkaReferencePoseAnimation()
{
    return hkaReferencePoseAnimation_vftable;
}
}   // namespace ns_getVtablehkaReferencePoseAnimation

// @f4 0x141e13b80
namespace ns_hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkaReferencePoseAnimation_vftable[];

Object* hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkaReferencePoseAnimation_vftable;
    return apArg1;
}
}   // namespace ns_hkaReferencePoseAnimation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e13b90
namespace ns_hkaReferencePoseAnimation_operator_new_hkaReferencePoseAnimationReflection {
// src: PC_PDB_2019 0x141e13b90
class hkaReferencePoseAnimation {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkaReferencePoseAnimation::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkaReferencePoseAnimation_operator_new_hkaReferencePoseAnimationReflection

// @f4 0x142b14600
namespace ns_init_hkaReferencePoseAnimationClass {
extern unsigned char hkaReferencePoseAnimation_Members[];
extern unsigned char hkaAnimationClass[];
extern unsigned char hkaReferencePoseAnimationClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaReferencePoseAnimationClass()
{
    hkClass_ctor(hkaReferencePoseAnimationClass, "hkaReferencePoseAnimation", hkaAnimationClass, 64, 0, 0, 0, 0, hkaReferencePoseAnimation_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaReferencePoseAnimationClass

// @f4 0x142b14670
namespace ns_init_hkaReferencePoseAnimationTypeInfo {
extern const char* hkaReferencePoseAnimationTypeInfo;
extern const char* hkaReferencePoseAnimationTypeInfo_m_scopedName;
extern void* hkaReferencePoseAnimationTypeInfo_m_finishLoadedObjectFunction;
extern void* hkaReferencePoseAnimationTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkaReferencePoseAnimationTypeInfo_m_vtable;
extern unsigned __int64 hkaReferencePoseAnimationTypeInfo_m_size;
void* getVtablehkaReferencePoseAnimation();
void finishLoadedObjecthkaReferencePoseAnimation(void* apObject);
void cleanupLoadedObjecthkaReferencePoseAnimation(void* apObject);

void init_hkaReferencePoseAnimationTypeInfo()
{
	void* pType = getVtablehkaReferencePoseAnimation();
	hkaReferencePoseAnimationTypeInfo = "hkaReferencePoseAnimation";
	hkaReferencePoseAnimationTypeInfo_m_scopedName = "!hkaReferencePoseAnimation";
	hkaReferencePoseAnimationTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkaReferencePoseAnimation;
	hkaReferencePoseAnimationTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkaReferencePoseAnimation;
	hkaReferencePoseAnimationTypeInfo_m_vtable = pType;
	hkaReferencePoseAnimationTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkaReferencePoseAnimationTypeInfo
