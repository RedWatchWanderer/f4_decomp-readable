// Functions of bspathfinding/PathFollowerStateTurnToAngle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <atomic>
#include <float.h>
#include "BSTArray.h"

// @f4 0x142569f40
namespace ns_PathFollowerStateTurnToAngle_ctor {
class NiPoint3
{
public:
    NiPoint3() throw() {}
    NiPoint3(const NiPoint3& src) throw() : x(src.x), y(src.y), z(src.z) {}
    float x, y, z;
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;


class IPathFollowerState
{
public:
    IPathFollowerState() throw();
    virtual ~IPathFollowerState();
};

struct BSPathingFaceTarget
{
    BSPathingFaceTarget() throw()
        : eType(0)
        , Direction(NiPoint3_INFINITY_POINT3)
    {
        fAngle = 0.0f;
        fMin = FLT_MAX;
        fMax = FLT_MAX;
    }

    uint32_t eType;     // 0x00
    NiPoint3 Direction; // 0x04
    float fAngle;       // 0x10
    float fMin;         // 0x14
    float fMax;         // 0x18
};

// src: RTTI
class PathFollowerStateTurnToAngle : public IPathFollowerState
{
public:
    PathFollowerStateTurnToAngle() throw();
    virtual ~PathFollowerStateTurnToAngle();

    BSPathingFaceTarget FaceTarget;     // 0x08
};

// src: PC_PDB_2019 0x142569f40
PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle() throw()
{
}
}   // namespace ns_PathFollowerStateTurnToAngle_ctor

// @f4 0x142569fb0
namespace ns_PathFollowerStateTurnToAngle_dtor {
struct DispatchObject { const void* dispatch; };
extern const char PathFollowerStateTurnToAngle_vftable[];
void IPathFollowerState_dtor(DispatchObject* self);

void PathFollowerStateTurnToAngle_dtor(DispatchObject* self)
{
    self->dispatch = PathFollowerStateTurnToAngle_vftable;
    IPathFollowerState_dtor(self);
}
}   // namespace ns_PathFollowerStateTurnToAngle_dtor

// @f4 0x142569fd0
namespace ns_PathFollowerStateTurnToAngle_Init {
// Copies the seven 32-bit values of the source record into the target from offset 0x8 on.
void PathFollowerStateTurnToAngle_Init(char* target, const uint32_t* source)
{
    uint32_t* fields = reinterpret_cast<uint32_t*>(target + 8);
    fields[0] = source[0];
    fields[4] = source[4];
    fields[1] = source[1];
    fields[2] = source[2];
    fields[3] = source[3];
    fields[5] = source[5];
    fields[6] = source[6];
}
}   // namespace ns_PathFollowerStateTurnToAngle_Init

// @f4 0x14256a1e0
namespace ns_PathFollowerStateTurnToAngle_SaveGame {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Write(void*);

void PathFollowerStateTurnToAngle_SaveGame(Object* apArg1)
{
    BSPathingFaceTarget_Write(&apArg1->m8);
}
}   // namespace ns_PathFollowerStateTurnToAngle_SaveGame

// @f4 0x14256a1f0
namespace ns_PathFollowerStateTurnToAngle_LoadGame {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSPathingFaceTarget_Read(void*);

void PathFollowerStateTurnToAngle_LoadGame(Object* apArg1)
{
    BSPathingFaceTarget_Read(&apArg1->m8);
}
}   // namespace ns_PathFollowerStateTurnToAngle_LoadGame

// @f4 0x14256a200
namespace ns_BSPathingStreamRead_Read_BSPathingFaceTarget {
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStreamRead_Read_BSPathingFaceTarget(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_BSPathingFaceTarget

// @f4 0x14256a220
namespace ns_BSPathingStreamWrite_Write_BSPathingFaceTarget {
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStreamWrite_Write_BSPathingFaceTarget(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSPathingFaceTarget

// @f4 0x14256a240
namespace ns_PathFollowerStateTurnToAngle_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IPathFollowerState_dtor(void* object);

// src: RTTI (PathFollowerStateTurnToAngle, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateTurnToAngle
{
public:
	virtual ~PathFollowerStateTurnToAngle() { IPathFollowerState_dtor(this); }

	void* PathFollowerStateTurnToAngle_scalar_deleting_dtor(unsigned int flags);
};

void* PathFollowerStateTurnToAngle::PathFollowerStateTurnToAngle_scalar_deleting_dtor(unsigned int flags)
{
	this->PathFollowerStateTurnToAngle::~PathFollowerStateTurnToAngle();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathFollowerStateTurnToAngle_scalar_deleting_dtor

// @f4 0x14256a2a0
namespace ns_BSPathingStream_Trait_BSPathingFaceTarget_Read {
// src: reasoned name

void BSPathingFaceTarget_Read(void*, void*);

bool BSPathingStream_Trait_BSPathingFaceTarget_Read(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingFaceTarget_Read

// @f4 0x14256a2c0
namespace ns_BSPathingStream_Trait_BSPathingFaceTarget_Write {
// src: reasoned name

void BSPathingFaceTarget_Write(void*, void*);

bool BSPathingStream_Trait_BSPathingFaceTarget_Write(char* rcx, char* rdx)
{
    BSPathingFaceTarget_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingFaceTarget_Write
