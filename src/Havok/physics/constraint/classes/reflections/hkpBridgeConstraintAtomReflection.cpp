// Functions of Havok/physics/constraint/classes/reflections/hkpBridgeConstraintAtomReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141df4320
namespace ns_finishLoadedObjecthkpBridgeAtoms {
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is non-zero, hands the atom and its data (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeAtoms(char* atom, int count)
{
    if (atom && count) {
        hkpBridgeConstraintAtom_init(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace ns_finishLoadedObjecthkpBridgeAtoms

// @f4 0x141df4340
namespace ns_cleanupLoadedObjecthkpBridgeAtoms {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeAtoms()
{
}
}   // namespace ns_cleanupLoadedObjecthkpBridgeAtoms

// @f4 0x141df4350
namespace ns_finishLoadedObjecthkpBridgeConstraintAtom {
void hkpBridgeConstraintAtom_init(void* atom, void* data);

// When there is an atom and the count is not zero, passes the atom and its data pointer (+0x10) to hkpBridgeConstraintAtom_init.
void finishLoadedObjecthkpBridgeConstraintAtom(char* atom, int count)
{
    if (atom && count) {
        hkpBridgeConstraintAtom_init(atom, *reinterpret_cast<void**>(atom + 0x10));
    }
}
}   // namespace ns_finishLoadedObjecthkpBridgeConstraintAtom

// @f4 0x141df4370
namespace ns_cleanupLoadedObjecthkpBridgeConstraintAtom {
// Does nothing (an empty override or callback).
void cleanupLoadedObjecthkpBridgeConstraintAtom()
{
}
}   // namespace ns_cleanupLoadedObjecthkpBridgeConstraintAtom

// @f4 0x141df4380
namespace ns_hkpBridgeAtoms_operator_new {
void* hkpBridgeAtoms_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hkpBridgeAtoms_operator_new

// @f4 0x141df4390
namespace ns_hkpBridgeConstraintAtom_operator_new {
void* hkpBridgeConstraintAtom_operator_new(const void* context, void* value)
{
    return value;
}
}   // namespace ns_hkpBridgeConstraintAtom_operator_new

// @f4 0x142b0ab20
namespace ns_init_hkpBridgeAtomsClass {
extern unsigned char hkpBridgeAtomsClass_Members[];
extern unsigned char hkpBridgeAtomsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeAtomsClass()
{
    hkClass_ctor(hkpBridgeAtomsClass, "hkpBridgeAtoms", 0, 32, 0, 0, 0, 0, hkpBridgeAtomsClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpBridgeAtomsClass

// @f4 0x142b0ab80
namespace ns_init_hkpBridgeConstraintAtomClass {
extern unsigned char hkpBridgeConstraintAtomClass_Members[];
extern unsigned char hkpConstraintAtomClass[];
extern unsigned char hkpBridgeConstraintAtomClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkpBridgeConstraintAtomClass()
{
    hkClass_ctor(hkpBridgeConstraintAtomClass, "hkpBridgeConstraintAtom", hkpConstraintAtomClass, 32, 0, 0, 0, 0, hkpBridgeConstraintAtomClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkpBridgeConstraintAtomClass
