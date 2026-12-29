// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include "fields/MovementErrorTracker.h"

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

// @f4 0x14256a760
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_MovementErrorTracker_Reset {
#define NIPOINT3_SPECIAL_MEMBERS

struct MovementErrorFrame {
    // Q14: Construct both positions from their components rather than copying the point.
    explicit MovementErrorFrame(const NiPoint3& location)
        : PredictedLocation(location.x, location.y, location.z),
          ActualLocation(location.x, location.y, location.z),
          PredictedDisplacement(0.0f, 0.0f, 0.0f),
          ActualDisplacement(0.0f, 0.0f, 0.0f), fFrameDelta(0.0f) {}

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
    void Reserve(uint32_t count) {
        SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, count, sizeof(T));
    }
};

class MovementErrorTracker {
public:
    void Reset(const NiPoint3& arCurrentLocation, float afTimeWindow);

    BSTArray<MovementErrorFrame, BSTArrayHeapAllocator> Frames;
    float fTimeWindow, fTotalTime, fTotalError, fTotalErrorXY;
    float fTotalPredictedDisplacement, fTotalActualDisplacement;
    uint16_t ErrorBufferSize, ErrorFrameCurrentIndex;
    bool Buffering;
};

// src: PC_PDB_2019 0x14256a760
void MovementErrorTracker::Reset(const NiPoint3& arCurrentLocation, float afTimeWindow)
{
    if (Frames.data)
        Frames.size = 0;
    fTimeWindow = afTimeWindow > 2.0f ? afTimeWindow : 2.0f;
    const uint16_t frameCount = static_cast<uint16_t>(fTimeWindow * 30.0f);
    Frames.Reserve(frameCount);
    ErrorBufferSize = frameCount;
    Buffering = false;
    ErrorFrameCurrentIndex = 0;

    Frames.Add(MovementErrorFrame(arCurrentLocation));
    fTotalTime = 0.0f;
    fTotalError = 0.0f;
    fTotalErrorXY = 0.0f;
    fTotalPredictedDisplacement = 0.0f;
    fTotalActualDisplacement = 0.0f;
}
}   // namespace ns_MovementErrorTracker_Reset
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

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

void MovementErrorTracker_Read(int64_t *self,int64_t *arStream)
{
  uint32_t u1;
  bool b2;
  uint32_t h8 [2];

  (**(code_t **)(*arStream + 8))(arStream,self + 3);
  (**(code_t **)(*arStream + 0x20))(arStream,h8);
  BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(self,h8[0]);
  u1 = 0;
  for (; u1 < h8[0]; u1++)
  {
    MovementErrorFrame_Read((uint64_t)u1 * 0x34 + *self,(uint64_t)(arStream));
  }
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x1c);
  (**(code_t **)(*arStream + 8))(arStream,self + 4);
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x24);
  (**(code_t **)(*arStream + 8))(arStream,self + 5);
  (**(code_t **)(*arStream + 8))(arStream,(int64_t)self + 0x2c);
  *(short *)(self + 6) = (short)(int64_t)(*(float *)(self + 3) * 30.0f);
  b2 = ((uint32_t)(int64_t)(*(float *)(self + 3) * 30.0f) & 0xffff) == *(uint32_t *)(self + 2);
  ((fields::MovementErrorTracker *)self)->Buffering = b2;
  ((fields::MovementErrorTracker *)self)->ErrorFrameCurrentIndex = b2 ? 0 : (uint16_t)(*(uint32_t *)(self + 2) - 1);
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

// @f4 0x14256b040
namespace ns_MovementErrorFrame_Read {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void Read(float& arValue);

    void Read(NiPoint3& arPoint)
    {
        Read(arPoint.x);
        Read(arPoint.y);
        Read(arPoint.z);
    }
};

struct MovementErrorFrame
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 PredictedLocation;
    NiPoint3 ActualLocation;
    NiPoint3 PredictedDisplacement;
    NiPoint3 ActualDisplacement;
    float fFrameDelta;
};

// Reads the four position/displacement vectors and frame delta from the pathing stream.
// src: PC_PDB_2019 0x14256b040
void MovementErrorFrame::Read(BSPathingStreamRead& arStream)
{
    arStream.Read(PredictedLocation);
    arStream.Read(ActualLocation);
    arStream.Read(PredictedDisplacement);
    arStream.Read(ActualDisplacement);
    arStream.Read(fFrameDelta);
}
}   // namespace ns_MovementErrorFrame_Read

// @f4 0x14256b110
namespace ns_BSTArray_ConstructItems_MovementErrorFrame {
struct Vector3 {
    float x, y, z;
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct MovementSample {
    Vector3 start, end;
    Vector3 linearMotion, angularMotion;
    float duration;
};

// src: reasoned from the movement history buffer that appends a sample
void ConstructMovementHistorySamples(BSTArrayHeapAllocator* storage, unsigned first, unsigned count,
                   const MovementSample& value)
{
    MovementSample* next = static_cast<MovementSample*>(storage->data) + first;
    for (unsigned index = 0; index < count; ++index, ++next)
        new (next) MovementSample(value);
}
}   // namespace ns_BSTArray_ConstructItems_MovementErrorFrame

// @f4 0x14256b370
namespace ns_BSPathingStreamRead_Read_MovementErrorFrame {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls {
    void* vtable;
};

struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read_MovementErrorFrame(Cls* self, Arr* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_MovementErrorFrame

// @f4 0x14256b3d0
namespace ns_BSPathingStreamWrite_Write_MovementErrorFrame {
extern "C" void MovementErrorFrame_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_MovementErrorFrame(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            MovementErrorFrame_Write(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 52;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_MovementErrorFrame

// @f4 0x14256b440
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray: the shared heap block followed by the element count.
struct GenericArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;  // 0x10

    GenericArray* BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor();
};

// Constructor: an empty array.
GenericArray* GenericArray::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    return this;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ctor

// @f4 0x14256b600
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MovementErrorFrameArray::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_dtor

// @f4 0x14256b6b0
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add {
// A 52-byte array element; its fields are copied as 13 dwords.  src: reasoned (layout from the copy)
struct Item34 {
    uint32_t field00;
    uint32_t field04;
    uint32_t field08;
    uint32_t field0C;
    uint32_t field10;
    uint32_t field14;
    uint32_t field18;
    uint32_t field1C;
    uint32_t field20;
    uint32_t field24;
    uint32_t field28;
    uint32_t field2C;
    uint32_t field30;
};

// A BSTArray of Item34 with the heap allocator: the block, then the element count.  src: reasoned (BSTArray layout)
struct Item34Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of item and returns its index.  src: reasoned (BSTArray push_back for 0x34-byte items)
uint32_t BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add(Item34Array* array, const Item34& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Item34));
    Item34* slot = static_cast<Item34*>(array->allocator.data) + index;
    new (slot) Item34(item);
    return index;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add

// @f4 0x14256b760
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_2 {
extern void BSTArray_ConstructItems_MovementErrorFrame(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize34(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x34);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_MovementErrorFrame(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_2

// @f4 0x14256b7d0
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_AddUninitialized {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementErrorFrameArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 52  /* sizeof(MovementErrorFrame) */);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14256b810
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Clear {
struct MovementErrorFrame;  // MovementErrorFrame

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void MovementErrorFrameArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Clear

// @f4 0x14256b840
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

struct MovementErrorFrame {
    NiPoint3 PredictedLocation, ActualLocation, PredictedDisplacement, ActualDisplacement;
    float fFrameDelta;

    MovementErrorFrame()
        : PredictedLocation(NiPoint3_INFINITY_POINT3), ActualLocation(NiPoint3_INFINITY_POINT3),
          PredictedDisplacement(NiPoint3_INFINITY_POINT3), ActualDisplacement(NiPoint3_INFINITY_POINT3), fFrameDelta(FLT_MAX) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x14256b840
void BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    MovementErrorFrame* next = static_cast<MovementErrorFrame*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) MovementErrorFrame;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14256b920
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_DestructItems

// @f4 0x14256b9a0
namespace ns_MovementErrorFrame_GetErrorDelta {
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Src {
    Vec3 pos;
    Vec3 offset;
};

extern "C" void MovementErrorFrame_GetErrorDelta(Src* self, Vec3* out)
{
    out->x = self->pos.x;
    out->y = self->pos.y;
    out->z = self->pos.z;
    out->x -= self->offset.x;
    out->y -= self->offset.y;
    out->z -= self->offset.z;
}
}   // namespace ns_MovementErrorFrame_GetErrorDelta

// @f4 0x14256b9e0
namespace ns_BSPathingStream_Trait_MovementErrorFrame_Read {
// src: reasoned name

void MovementErrorFrame_Read(void*, void*);

bool BSPathingStream_Trait_MovementErrorFrame_Read(char* rcx, char* rdx)
{
    MovementErrorFrame_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_MovementErrorFrame_Read

// @f4 0x14256ba00
namespace ns_BSPathingStream_Trait_Read_MovementErrorFrame {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls {
    void* vtable;
};

struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStream_Trait_Read_MovementErrorFrame(Cls* self, Arr* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*GetCountFn)(Cls*, uint32_t*);
    GetCountFn fn = reinterpret_cast<GetCountFn>(vtbl[4]);
    fn(self, &count);
    BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x34;
            MovementErrorFrame_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_MovementErrorFrame

// @f4 0x14256ba60
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 52);
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14256baa0
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize {
struct MovementErrorFrame;  // MovementErrorFrame
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<MovementErrorFrame, BSTArrayHeapAllocator>
struct MovementErrorFrameArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool MovementErrorFrameArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 52  /* sizeof(MovementErrorFrame) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 52  /* sizeof(MovementErrorFrame) */);
        }
        if (result) {
            BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize

// @f4 0x14256bb40
namespace ns_BSPathingStream_Trait_MovementErrorFrame_Write {
// src: reasoned name

void MovementErrorFrame_Write(void*, void*);

bool BSPathingStream_Trait_MovementErrorFrame_Write(char* rcx, char* rdx)
{
    MovementErrorFrame_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_MovementErrorFrame_Write

// @f4 0x14256bb60
namespace ns_BSPathingStream_Trait_Write_MovementErrorFrame {
// A 52-byte record holding thirteen floating-point channel values.
struct ChannelRecord {
    float channel[13];
};

// A list of records, with the data buffer and the number of valid entries.
struct RecordList {
    ChannelRecord* data; // 0x00
    uint32_t unk08;      // 0x08
    uint32_t unk0c;      // 0x0c
    uint32_t count;      // 0x10
};

// A destination that receives the channel values through a virtual interface.
struct FloatSink {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void prepare(uint32_t count) = 0;
};

void MovementErrorFrame_Write(ChannelRecord* record, FloatSink* sink);

// Copies every record of the list into the sink.
bool BSPathingStream_Trait_Write_MovementErrorFrame(FloatSink* sink, RecordList* list) {
    uint32_t count = list->count;
    sink->prepare(count);
    if (count == 0) {
        return true;
    }
    for (uint32_t i = 0; i < count; ++i) {
        MovementErrorFrame_Write(&list->data[i], sink);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_MovementErrorFrame
