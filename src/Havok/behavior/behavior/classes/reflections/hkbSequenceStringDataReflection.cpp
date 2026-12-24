// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419cceb0
namespace ns_finishLoadedObjecthkbSequenceStringData {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbSequenceStringData_vftable;

void finishLoadedObjecthkbSequenceStringData(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbSequenceStringData_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbSequenceStringData

// @f4 0x1419cced0
namespace ns_cleanupLoadedObjecthkbSequenceStringData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbSequenceStringData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSequenceStringData

// @f4 0x1419ccee0
namespace ns_getVtablehkbSequenceStringData {
extern unsigned char hkbSequenceStringData_vftable[];

void* getVtablehkbSequenceStringData()
{
    return hkbSequenceStringData_vftable;
}
}   // namespace ns_getVtablehkbSequenceStringData

// @f4 0x1419ccef0
namespace ns_hkbSequenceStringData_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbSequenceStringData_vftable[];

Object* hkbSequenceStringData_ctor(Object* apArg1)
{
    apArg1->m0 = hkbSequenceStringData_vftable;
    return apArg1;
}
}   // namespace ns_hkbSequenceStringData_ctor

// @f4 0x1419ccf00
namespace ns_hkbSequenceStringData_dtor {
// src: PC_PDB_2019 0x1419ccf00

class __declspec(novtable) hkbSequenceStringData : public hkReferencedObject
{
public:
    hkArray<hkStringPtr> m_eventNames;      // +0x10
    hkArray<hkStringPtr> m_variableNames;   // +0x20
    virtual ~hkbSequenceStringData() throw();
};

hkbSequenceStringData::~hkbSequenceStringData() throw()
{
}
}   // namespace ns_hkbSequenceStringData_dtor
