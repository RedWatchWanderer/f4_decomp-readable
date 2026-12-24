// Functions of Havok/physics/physics/classes/reflections/hknpBreakableConstraintDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x141e03cd0
namespace ns_finishLoadedObjecthknpBreakableConstraintData {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpBreakableConstraintData(void* apThis)
{
	if (apThis)
		hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpBreakableConstraintData

// @f4 0x141e03cf0
namespace ns_cleanupLoadedObjecthknpBreakableConstraintData {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpBreakableConstraintData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpBreakableConstraintData

// @f4 0x141e03d00
namespace ns_getVtablehknpBreakableConstraintData {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpBreakableConstraintData()
{
    Result result;
    hknpBreakableConstraintData_ctor_hkFinishLoadedObjectFlag(&result, 0);
    return result.value;
}
}   // namespace ns_getVtablehknpBreakableConstraintData

// @f4 0x142b0f900
namespace ns_init_hknpBreakableConstraintDataClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpBreakableConstraintData_Members[];
extern unsigned char hkpWrappedConstraintDataClass[];
extern unsigned char hknpBreakableConstraintDataClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpBreakableConstraintDataClass()
{
    hkClass_ctor(hknpBreakableConstraintDataClass, "hknpBreakableConstraintData", hkpWrappedConstraintDataClass, 40,
                  0, 0, 0, 0, hknpBreakableConstraintData_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpBreakableConstraintDataClass

// @f4 0x142b0f970
namespace ns_init_hknpBreakableConstraintDataTypeInfo {
extern uint64_t hknpBreakableConstraintDataTypeInfo_m_size;
extern const char* hknpBreakableConstraintDataTypeInfo;
extern void* hknpBreakableConstraintDataTypeInfo_m_vtable;
extern const char* hknpBreakableConstraintDataTypeInfo_m_scopedName;
extern void (*hknpBreakableConstraintDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpBreakableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpBreakableConstraintData();
void finishLoadedObjecthknpBreakableConstraintData();
void cleanupLoadedObjecthknpBreakableConstraintData();

// Fills a global class descriptor record.
void init_hknpBreakableConstraintDataTypeInfo()
{
    void* parent = getVtablehknpBreakableConstraintData();
    hknpBreakableConstraintDataTypeInfo_m_size = 0x28;
    hknpBreakableConstraintDataTypeInfo = "hknpBreakableConstraintData";
    hknpBreakableConstraintDataTypeInfo_m_scopedName = "!hknpBreakableConstraintData";
    hknpBreakableConstraintDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpBreakableConstraintData;
    hknpBreakableConstraintDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpBreakableConstraintData;
    hknpBreakableConstraintDataTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpBreakableConstraintDataTypeInfo
