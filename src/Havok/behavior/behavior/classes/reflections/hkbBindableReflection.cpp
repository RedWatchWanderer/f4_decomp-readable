// Functions of Havok/behavior/behavior/classes/reflections/hkbBindableReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"

// @f4 0x141a78980
namespace ns_finishLoadedObjecthkbBindable {
struct hkEmptyArray
{
    hkEmptyArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    void* m_data;               // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0c
};
class hkbBindable : public hkReferencedObject
{
public:
    explicit hkbBindable(hkFinishLoadedObjectFlag flag) : hkReferencedObject(flag) {}
    virtual ~hkbBindable();

    void* m_variableBindingSet;         // 0x10
    hkEmptyArray m_cachedBindables;     // 0x18
};

// src: STRING "!hkbBindable" (type registry entry: runs the constructor for an object that was loaded from a file)
void finishLoadedObjecthkbBindable(void* object, int finishing)
{
    hkFinishLoadedObjectFlag flag;
    flag.m_finishing = finishing;
    new (object) hkbBindable(flag);
}
}   // namespace ns_finishLoadedObjecthkbBindable

// @f4 0x141a789b0
namespace ns_cleanupLoadedObjecthkbBindable {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBindable(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBindable

// @f4 0x141a789c0
namespace ns_getVtablehkbBindable {
extern unsigned char hkbBindable_vftable[];

void* getVtablehkbBindable()
{
    return hkbBindable_vftable;
}
}   // namespace ns_getVtablehkbBindable

// @f4 0x141a789d0
namespace ns_hkbBindable_operator_new {
// src: PC_PDB_2019 0x141a789d0  static void* hkbBindable::operator new(unsigned __int64, void* p)
void* hkbBindable_operator_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace ns_hkbBindable_operator_new
