// Functions of Havok/geometry/collide/datastructures/planar/csg/hkcdPlanarGeometryBooleanUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141feb810
namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};


void hkcdPlanarSolid_collapseIdenticalLabels(void*);
void hkcdPlanarSolid_optimizeStorage(void*);
void hkcdPlanarSolid_collapseUnknownLabels(void*, void*, unsigned char);
void hkcdConvexCellsTree3D_removeCellsOfType(void*, int);
void hkcdPlanarCsgOperand_operator_assign(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkcdBspBooleanImpl_finalizeInPlaceMerge(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    void* value5 = apArg1->m20->m20;
    if (apArg3 != 0)
    {
        void* value = value5;
        hkcdPlanarSolid_collapseUnknownLabels(value5, apArg2, apArg3);
        hkcdPlanarSolid_collapseIdenticalLabels(value);
        hkcdPlanarSolid_optimizeStorage(value);
        value5 = value;
    }
    if (apArg1->m8 != 0)
    {
        hkcdConvexCellsTree3D_removeCellsOfType(apArg1->m8, 0);
        HkRemoveReference(apArg1->m8);
        apArg1->m8 = 0;
    }
    hkcdPlanarCsgOperand_operator_assign(apArg2, apArg1->m20);
}
}   // namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge

// @f4 0x141feba80
namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge2d {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void hkcdPlanarGeometryPrimitives_Collection_28_clear(uint64_t);
extern void hkcdPlanarSolid_collapseIdenticalLabels(uint64_t);
extern void hkcdPlanarSolid_optimizeStorage(uint64_t);
extern void hkcdPlanarSolid_collapseUnknownLabels(uint64_t);
extern void hkcdPlanarCsgOperand_operator_assign(uint64_t, uint64_t);

void hkcdBspBooleanImpl_finalizeInPlaceMerge2d(int64_t argument1,uint64_t argument2,char argument3)
{
  uint64_t value1;
  uint64_t *value2;

  value1 = *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + 0x20);
  if (argument3 != '\0') {
    hkcdPlanarSolid_collapseUnknownLabels((uint64_t)(value1));
    hkcdPlanarSolid_collapseIdenticalLabels((uint64_t)(value1));
    hkcdPlanarSolid_optimizeStorage((uint64_t)(value1));
  }
  if (*(int64_t *)(argument1 + 0x10) != 0) {
    hkcdPlanarGeometryPrimitives_Collection_28_clear((uint64_t)(*(uint64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x10) + 0x18) + 0x20)));
    value2 = *(uint64_t **)(argument1 + 0x10);
    if (value2 != (uint64_t *)0x0) {
      ((Callback2V)(*(uint64_t *)*value2))((uint64_t)(value2), (uint64_t)(1));
    }
    *(uint64_t *)(argument1 + 0x10) = 0;
  }
  hkcdPlanarCsgOperand_operator_assign((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(argument1 + 0x20)));
  return;
}
}   // namespace ns_hkcdBspBooleanImpl_finalizeInPlaceMerge2d
