// Functions of bspathfinding/PathFollowerStatePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>

// @f4 0x142568010
namespace ns_BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle {
// Counted-pointer assignment: when the object changes, adds a reference to the new one (count at +0x00), stores it
// and releases the old one.

struct CountedData
{
	long refCount;  // 00
};

void BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(CountedData* a_object);

struct CountedDataPtr
{
	CountedDataPtr* BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle(const CountedDataPtr& a_rhs);

	CountedData* ptr;  // 00
};

CountedDataPtr* CountedDataPtr::BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle(const CountedDataPtr& a_rhs)
{
	CountedData* object = a_rhs.ptr;
	CountedData* old = ptr;
	if (object != old) {
		if (object)
			_InterlockedIncrement(&object->refCount);
		ptr = object;
		BSTSmartPointerIntrusiveRefCount_PathIdleData_Release(old);
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathFollowerStatePlayIdle

// @f4 0x142568040
namespace ns_PathFollowerStatePlayIdle_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void PathFollowerStatePlayIdle_dtor(void*, int);

void* PathFollowerStatePlayIdle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathFollowerStatePlayIdle_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_PathFollowerStatePlayIdle_scalar_deleting_dtor
