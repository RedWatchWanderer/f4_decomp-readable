// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"

// @f4 0x14256a6c0
namespace ns_MovementErrorTracker_ctor {
struct Member10
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x10];
	Member10 k10;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned __int64 u2c;
	unsigned char u34;
};
#pragma pack(pop)
void BSTArrayHeapAllocator_ctor(Object* apThis);
void BSTArrayBase_ctor(void* apThis);

Object* MovementErrorTracker_ctor(Object* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = 0x40000000;
	apThis->u1c = 0x7f7fffff;
	apThis->u20 = 0x7f7fffff;
	apThis->u24 = 0x7f7fffff;
	apThis->u28 = 0x7f7fffff;
	apThis->u2c = 0x7f7fffff;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace ns_MovementErrorTracker_ctor

// @f4 0x14256a720
namespace ns_MovementErrorTracker_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MovementErrorTracker_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::MovementErrorTracker_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_MovementErrorTracker_dtor

// @f4 0x14256aa60
namespace ns_MovementErrorTracker_IsActorStuck {
// src: PC_PDB_2019 0x14256aa60


__declspec(align(16)) struct NiPoint3A
{
	float x, y, z, w;
};

struct MovementFrame
{
	uint8_t pad0[0x0c];
	float locX;	// 0x0c
	float locY;	// 0x10
	float locZ;	// 0x14
	uint8_t pad1[0x34 - 0x18];
};

class MovementErrorTracker
{
public:
	const MovementFrame* movementFrames;	// 0x00
	uint8_t pad8[0x2c - 0x08];
	float actorDimensionsRadius;	// 0x2c
	unsigned short frameCount;	// 0x30
	unsigned short headIndex;	// 0x32
	bool hasWrapped;	// 0x34

	bool IsActorStuck() const;
};

extern const float real_3e800000;

bool MovementErrorTracker::IsActorStuck() const
{
	if (hasWrapped)													// 106
	{
		unsigned short nextIndex = headIndex + 1;						// 108
		if (nextIndex >= frameCount)									// 109
			nextIndex = 0;											// 110

		NiPoint3A tailFrameLoc;
		NiPoint3A headFrameLoc;
		headFrameLoc.x = movementFrames[headIndex].locX;				// 112
		headFrameLoc.y = movementFrames[headIndex].locY;
		headFrameLoc.z = movementFrames[headIndex].locZ;
		tailFrameLoc.x = movementFrames[nextIndex].locX;				// 113
		tailFrameLoc.y = movementFrames[nextIndex].locY;
		tailFrameLoc.z = movementFrames[nextIndex].locZ;

		__m128 sum = _mm_load_ps(&tailFrameLoc.x);				// 114
		sum = _mm_sub_ps(sum, _mm_load_ps(&headFrameLoc.x));
		sum = _mm_mul_ps(sum, sum);
		__m128 shuf = _mm_shuffle_ps(sum, sum, 0x99);
		sum = _mm_add_ss(sum, shuf);
		shuf = _mm_shuffle_ps(shuf, shuf, 0x55);
		sum = _mm_add_ss(sum, shuf);
		const float sqDist = _mm_cvtss_f32(sum);

		const float radius = actorDimensionsRadius;					// 117
		const bool bStuck = radius * radius * real_3e800000 > sqDist;	// 117
		return bStuck;									// 121
	}
	return false;													// 120
}
}   // namespace ns_MovementErrorTracker_IsActorStuck

// @f4 0x14256ab30
namespace ns_MovementErrorTracker_Write {
class Stream
{
public:
    virtual void Dummy0();
    virtual void WriteFloat(float value);
};

class Object
{
public:
    void MovementErrorTracker_WriteFrameBuffer(Stream* stream);
    void MovementErrorTracker_Write(Stream* stream);

    char pad[0x18];
    float f18, f1c, f20, f24, f28, f2c;
};

void Object::MovementErrorTracker_Write(Stream* stream)
{
    stream->WriteFloat(f18);
    MovementErrorTracker_WriteFrameBuffer(stream);
    stream->WriteFloat(f1c);
    stream->WriteFloat(f20);
    stream->WriteFloat(f24);
    stream->WriteFloat(f28);
    stream->WriteFloat(f2c);
}
}   // namespace ns_MovementErrorTracker_Write

// @f4 0x14256abb0
namespace ns_MovementErrorTracker_Read {
typedef uint64_t code_t(...);

void MovementErrorFrame_Read(uint64_t, uint64_t);
char BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(int64_t *a1,uint32_t a2);

void MovementErrorTracker_Read(int64_t *a1,int64_t *a2)
{
  uint32_t u1;
  bool b2;
  uint32_t h8 [2];

  (**(code_t **)(*a2 + 8))(a2,a1 + 3);
  (**(code_t **)(*a2 + 0x20))(a2,h8);
  BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(a1,h8[0]);
  u1 = 0;
  for (; u1 < h8[0]; u1++)
  {
    MovementErrorFrame_Read((uint64_t)u1 * 0x34 + *a1,(uint64_t)(a2));
  }
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x1c);
  (**(code_t **)(*a2 + 8))(a2,a1 + 4);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x24);
  (**(code_t **)(*a2 + 8))(a2,a1 + 5);
  (**(code_t **)(*a2 + 8))(a2,(int64_t)a1 + 0x2c);
  *(short *)(a1 + 6) = (short)(int64_t)(*(float *)(a1 + 3) * 30.0f);
  b2 = ((uint32_t)(int64_t)(*(float *)(a1 + 3) * 30.0f) & 0xffff) == *(uint32_t *)(a1 + 2);
  *(bool *)((int64_t)a1 + 0x34) = b2;
  *(uint16_t *)((int64_t)a1 + 0x32) = b2 ? 0 : (uint16_t)(*(uint32_t *)(a1 + 2) - 1);
  return;
}
}   // namespace ns_MovementErrorTracker_Read

// @f4 0x14256ae30
namespace ns_MovementErrorTracker_IncrementCurrentIndex {
// Advances the 16-bit counter at +0x32; when it reaches the limit at +0x30 it wraps to 0 and sets the flag at +0x34.
void MovementErrorTracker_IncrementCurrentIndex(char* object)
{
    uint16_t& counter = *reinterpret_cast<uint16_t*>(object + 0x32);
    ++counter;
    if (counter >= *reinterpret_cast<uint16_t*>(object + 0x30)) {
        object[0x34] = 1;
        counter = 0;
    }
}
}   // namespace ns_MovementErrorTracker_IncrementCurrentIndex

// @f4 0x14256ae50
namespace ns_MovementErrorTracker_WriteFrameBuffer {
class SaveStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

struct RingItem {
    uint8_t unk00[0x34];
};

void MovementErrorFrame_Write(RingItem* item, SaveStream* stream);

struct RingBuffer {
    void MovementErrorTracker_WriteFrameBuffer(SaveStream* stream);

    RingItem* items;
    uint64_t unk08;
    uint32_t count;
    uint8_t unk14[0x1c];
    uint16_t capacity;
    uint16_t start;
    bool wrapped;
};

// Saves the items in order (from the ring start when wrapped).
void RingBuffer::MovementErrorTracker_WriteFrameBuffer(SaveStream* stream) {
    if (wrapped) {
        stream->WriteCount(count);
        uint16_t first = start;
        uint16_t index = first;
        do {
            MovementErrorFrame_Write(&items[index], stream);
            if (++index >= capacity) {
                index = 0;
            }
        } while (index != first);
    } else {
        uint32_t total = count;
        stream->WriteCount(total);
        for (uint32_t i = 0; i < total; ++i) {
            MovementErrorFrame_Write(&items[i], stream);
        }
    }
}
}   // namespace ns_MovementErrorTracker_WriteFrameBuffer

// @f4 0x14256af60
namespace ns_MovementErrorFrame_Write {
class Stream_MovementErrorFrame_Write
{
public:
    virtual void v0();
    virtual void WriteFloat(float value);
};

struct Floats13_MovementErrorFrame_Write
{
    float v[13];

    void MovementErrorFrame_Write(Stream_MovementErrorFrame_Write* s);
};

void Floats13_MovementErrorFrame_Write::MovementErrorFrame_Write(Stream_MovementErrorFrame_Write* s)
{
    s->WriteFloat(v[0]);
    s->WriteFloat(v[1]);
    s->WriteFloat(v[2]);
    s->WriteFloat(v[3]);
    s->WriteFloat(v[4]);
    s->WriteFloat(v[5]);
    s->WriteFloat(v[6]);
    s->WriteFloat(v[7]);
    s->WriteFloat(v[8]);
    s->WriteFloat(v[9]);
    s->WriteFloat(v[10]);
    s->WriteFloat(v[11]);
    s->WriteFloat(v[12]);
}
}   // namespace ns_MovementErrorFrame_Write
