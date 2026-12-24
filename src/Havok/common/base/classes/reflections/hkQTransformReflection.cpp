// Functions of Havok/common/base/classes/reflections/hkQTransformReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141de8b90
namespace ns_hkQTransform_staticClass {
extern unsigned char hkQTransformClass[];

void* hkQTransform_staticClass()
{
    return hkQTransformClass;
}
}   // namespace ns_hkQTransform_staticClass

// @f4 0x141de8ba0
namespace ns_finishLoadedObjecthkQTransform {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkQTransform() {
}
}   // namespace ns_finishLoadedObjecthkQTransform

// @f4 0x141de8bb0
namespace ns_cleanupLoadedObjecthkQTransform {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkQTransform() {
}
}   // namespace ns_cleanupLoadedObjecthkQTransform

// @f4 0x141de8bc0
namespace ns_hkQTransform_ctor {
// src: PC_PDB_2019 0x141de8bc0
class hkFinishLoadedObjectFlag { public: int m_finishing; };
class hkQTransform {
public:
    hkQTransform(class hkFinishLoadedObjectFlag);
};

hkQTransform::hkQTransform(class hkFinishLoadedObjectFlag)
{
}
}   // namespace ns_hkQTransform_ctor

// @f4 0x141de8bd0
namespace ns_hkQTransformf_ctor {
struct Obj
{
    void* hkQTransformf_ctor();
};

void* Obj::hkQTransformf_ctor()
{
    return this;
}
}   // namespace ns_hkQTransformf_ctor

// @f4 0x141de8be0
namespace ns_hkQTransform_operator_new {
// src: PC_PDB_2019 0x141de8be0
class hkQTransform {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkQTransform::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace ns_hkQTransform_operator_new

// @f4 0x142b00970
namespace ns_init_hkQTransformClass {
void hkClass_ctor(void* record, const char* name, void* parent, uint32_t size, void* first, int firstCount, void* second, int secondCount, void* third, int thirdCount, void* fourth, void* fifth, int sixthCount, int flags);

extern char hkQTransformClass;
extern char hkQTransformfClass;

// Static initializer: registers the hkQTransform class description.
void init_hkQTransformClass()
{
    hkClass_ctor(&hkQTransformClass, "hkQTransform", &hkQTransformfClass, 0x20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace ns_init_hkQTransformClass
