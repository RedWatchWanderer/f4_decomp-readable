// Functions of Havok/behavior/utilities/classes/reflections/hkbCustomTestGeneratorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141dee200
namespace ns_getVtablehkbCustomTestGeneratorSimpleTypes {
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing;
};

struct hkbCustomTestGeneratorSimpleTypes
{
    hkbCustomTestGeneratorSimpleTypes(hkFinishLoadedObjectFlag flag);
    unsigned char m_data[256];
};

// src: PC_PDB_2019 0x141dee200
const void* getVtablehkbCustomTestGeneratorSimpleTypes()
{
    union
    {
        void* ptr;
        char buf[sizeof(hkbCustomTestGeneratorSimpleTypes)];
    } u;
    hkFinishLoadedObjectFlag f;
    new (u.buf) hkbCustomTestGeneratorSimpleTypes(f);
    return u.ptr;
}
}   // namespace ns_getVtablehkbCustomTestGeneratorSimpleTypes
