// Functions of bspathfinding/PathFollowerStateKeepLastDirection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <emmintrin.h>
#include <atomic>
#include <float.h>

// @f4 0x142568fe0
namespace ns_PathFollowerStateKeepLastDirection_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    float m10; // +0x10
    float m14; // +0x14
    float m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    uint8_t pad24[0x4];
    void* m28; // +0x28
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char PathFollowerStateKeepLastDirection_vftable[];
void IPathFollowerState_ctor(void*);

void* PathFollowerStateKeepLastDirection_ctor(Object* apArg1)
{
    IPathFollowerState_ctor(apArg1);
    apArg1->m0 = PathFollowerStateKeepLastDirection_vftable;
    apArg1->m10 = NiPoint3_ZERO;
    apArg1->m14 = NiPoint3_ZERO_y;
    (&apArg1->m18)[0] = NiPoint3_ZERO_z;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_ctor

// @f4 0x142569040
namespace ns_PathFollowerStateKeepLastDirection_dtor {
struct DispatchObject { const void* dispatch; };
extern const char PathFollowerStateKeepLastDirection_vftable[];
void IPathFollowerState_dtor(DispatchObject* self);

void PathFollowerStateKeepLastDirection_dtor(DispatchObject* self)
{
    self->dispatch = PathFollowerStateKeepLastDirection_vftable;
    IPathFollowerState_dtor(self);
}
}   // namespace ns_PathFollowerStateKeepLastDirection_dtor

// @f4 0x142569060
namespace ns_PathFollowerStateKeepLastDirection_Init_float {
struct QueryState
{
    void* owner;
    void* filter;
    __m128 direction;
    float distance;
    const void* context;

    void PathFollowerStateKeepLastDirection_Init_float(const __m128& direction, float distance, const void* context);
};

void QueryState::PathFollowerStateKeepLastDirection_Init_float(const __m128& queryDirection, float queryDistance,
                              const void* queryContext)
{
    _mm_store_ps(direction.m128_f32, _mm_load_ps(queryDirection.m128_f32));
    distance = queryDistance;
    context = queryContext;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_Init_float

// @f4 0x142569080
namespace ns_PathFollowerStateKeepLastDirection_Init {
// Stores a 16-byte vector into the object's member at offset 0x10.
void PathFollowerStateKeepLastDirection_Init(void* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(static_cast<char*>(object) + 0x10) = *value;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_Init

// @f4 0x142569210
namespace ns_PathFollowerStateKeepLastDirection_SaveGame {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, slot 4 a 32-bit value)
class KeepDirectionSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
};

// src: reasoned layout from this function: the ID map (slot 1 gives an object's saved ID)
class KeepDirectionIDMap {
public:
    virtual void v00();
    virtual uint32_t GetID(const void* object);
};

// src: RTTI (.?AVPathFollowerStateKeepLastDirection@@); fields from this function
struct PathFollowerStateKeepLastDirectionView {
    uint8_t unk00[0x10];
    float x;          // 10
    float y;          // 14
    float z;          // 18
    uint8_t unk1C[4];
    float unk20;      // 20
    uint8_t unk24[4];
    void* target;     // 28
};

// src: RTTI (slot 2 of PathFollowerStateKeepLastDirection's vtable); the function's name is not known. Saves the
// direction, the float at +0x20 and the saved ID of the object at +0x28.
void PathFollowerStateKeepLastDirection_SaveGame(PathFollowerStateKeepLastDirectionView* state, KeepDirectionSaveStream* stream, KeepDirectionIDMap* ids)
{
    stream->WriteFloat(state->x);
    stream->WriteFloat(state->y);
    stream->WriteFloat(state->z);
    stream->WriteFloat(state->unk20);
    uint32_t id = ids->GetID(state->target);
    stream->WriteUInt32(id);
}
}   // namespace ns_PathFollowerStateKeepLastDirection_SaveGame

// @f4 0x142569290
namespace ns_PathFollowerStateKeepLastDirection_LoadGame {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
    virtual bool Unknown10();
    virtual bool Unknown18();
    virtual bool ReadUInt32(uint32_t& arValue);
};

// Checks whether a path follower reached the end of its path.  src: RTTI (ICheckEndReachedFunctor)
struct ICheckEndReachedFunctor;

// Turns end-reached functors into ids for save games and back.  src: RTTI (ICheckEndReachedFunctorMapper)
struct ICheckEndReachedFunctorMapper {
    virtual ~ICheckEndReachedFunctorMapper();
    virtual uint32_t Unknown08(const ICheckEndReachedFunctor* apFunctor) const;
    virtual const ICheckEndReachedFunctor* Unknown10(uint32_t auiID) const;
};

// A 16-byte aligned point.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

// Reads and writes values on pathing streams.  src: f4decomp_symbols.json (BSPathingStream::Trait)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3A> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3A& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A state of a path follower.  src: PC_PDB_2019 IPathFollowerState
class IPathFollowerState {
public:
    virtual ~IPathFollowerState();
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);
};

// Keeps moving in the last direction.  src: PC_PDB_2019 PathFollowerStateKeepLastDirection
class PathFollowerStateKeepLastDirection : public IPathFollowerState {
public:
    virtual void LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper);

    NiPoint3A LastDirectionEuler;
    float fLastSpeed;
    const ICheckEndReachedFunctor* pCheckEndReachedFunctor;
};

// Reads the last direction and speed, then the end-reached functor by its id.  src: PC_PDB_2019 0x142569290
void PathFollowerStateKeepLastDirection::LoadGame(BSPathingStreamRead& arStream, const ICheckEndReachedFunctorMapper& arFunctorMapper)
{
    BSPathingStream::Trait<NiPoint3A>::Read(arStream, LastDirectionEuler);
    arStream.ReadFloat(fLastSpeed);
    uint32_t uiFunctorID = 0xffffffff;
    arStream.ReadUInt32(uiFunctorID);
    pCheckEndReachedFunctor = arFunctorMapper.Unknown10(uiFunctorID);
}
}   // namespace ns_PathFollowerStateKeepLastDirection_LoadGame

// @f4 0x142569320
namespace ns_PathFollowerStateKeepLastDirection_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IPathFollowerState_dtor(void* object);

// src: RTTI (PathFollowerStateKeepLastDirection, vtable slot 0 is its scalar deleting destructor)
class PathFollowerStateKeepLastDirection
{
public:
	virtual ~PathFollowerStateKeepLastDirection() { IPathFollowerState_dtor(this); }

	void* PathFollowerStateKeepLastDirection_scalar_deleting_dtor(unsigned int flags);
};

void* PathFollowerStateKeepLastDirection::PathFollowerStateKeepLastDirection_scalar_deleting_dtor(unsigned int flags)
{
	this->PathFollowerStateKeepLastDirection::~PathFollowerStateKeepLastDirection();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_PathFollowerStateKeepLastDirection_scalar_deleting_dtor

// @f4 0x142b408e0
namespace ns_init_DEG_15_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float DEG_15_PathFollowerStateKeepLastDirection;

// Derives one global setting from another at startup.
void init_DEG_15_PathFollowerStateKeepLastDirection()
{
    DEG_15_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection * 15.0f;
}
}   // namespace ns_init_DEG_15_PathFollowerStateKeepLastDirection

// @f4 0x142b40900
namespace ns_init_DEG_1_PathFollowerStateKeepLastDirection {
extern float DEG_TO_RAD_PathFollowerStateKeepLastDirection;
extern float DEG_1_PathFollowerStateKeepLastDirection;

void init_DEG_1_PathFollowerStateKeepLastDirection()
{
    DEG_1_PathFollowerStateKeepLastDirection = DEG_TO_RAD_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_DEG_1_PathFollowerStateKeepLastDirection

// @f4 0x142b40920
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection {
extern float DEG_15_PathFollowerStateKeepLastDirection;
extern float fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection()
{
    fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection = DEG_15_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathFollowerStateKeepLastDirection

// @f4 0x142b40940
namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathFollowerStateKeepLastDirection

// @f4 0x142b40960
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection {
extern float DEG_1_PathFollowerStateKeepLastDirection;
extern float fSmallAngleSpeedS_PathFollowerStateKeepLastDirection;

void init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection()
{
    fSmallAngleSpeedS_PathFollowerStateKeepLastDirection = DEG_1_PathFollowerStateKeepLastDirection;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathFollowerStateKeepLastDirection
