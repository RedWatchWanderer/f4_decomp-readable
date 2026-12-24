// Functions of Havok/animation/animation/classes/reflections/hkaAngularReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12690
namespace ns_hkaAngularReferenceFrame_staticClass {
extern unsigned char hkaAngularReferenceFrameClass[];

void* hkaAngularReferenceFrame_staticClass()
{
    return hkaAngularReferenceFrameClass;
}
}   // namespace ns_hkaAngularReferenceFrame_staticClass

// @f4 0x141e126a0
namespace ns_finishLoadedObjecthkaAngularReferenceFrame {
void hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaAngularReferenceFrame(void* object)
{
    if (object != 0)
        hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkaAngularReferenceFrame

// @f4 0x141e126c0
namespace ns_cleanupLoadedObjecthkaAngularReferenceFrame {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaAngularReferenceFrame(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAngularReferenceFrame

// @f4 0x141e126d0
namespace ns_getVtablehkaAngularReferenceFrame {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkaAngularReferenceFrame {
public:
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag flag);
    char m_pad[0x70];
};

// src: PC_PDB_2019 0x141e126d0
const void* getVtablehkaAngularReferenceFrame() {
    hkFinishLoadedObjectFlag flag;
    hkaAngularReferenceFrame u(flag);
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkaAngularReferenceFrame
