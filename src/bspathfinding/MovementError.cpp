// Functions of bspathfinding/MovementError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>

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
namespace ns_BSTArray_ConstructItems_u_int_u_int_MovementErrorFrame {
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
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_MovementErrorFrame

// @f4 0x14256b370
namespace ns_BSPathingStreamRead_Read_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls {
    void* vtable;
};

struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStreamRead_Read_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator(Cls* self, Arr* arr)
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
}   // namespace ns_BSPathingStreamRead_Read_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator

// @f4 0x14256b3d0
namespace ns_BSPathingStreamWrite_Write_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator {
extern "C" void MovementErrorFrame_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator(void* dst, uint8_t* arr)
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
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator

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
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_MovementError {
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
uint32_t BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_MovementError(Item34Array* array, const Item34& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Item34));
    Item34* slot = static_cast<Item34*>(array->allocator.data) + index;
    new (slot) Item34(item);
    return index;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_MovementError

// @f4 0x14256b760
namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_MovementError_2 {
extern void BSTArray_ConstructItems_u_int_u_int_MovementErrorFrame(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize34(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x34);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_u_int_u_int_MovementErrorFrame(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_Add_MovementError_2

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
namespace ns_BSPathingStream_Trait_Read_MovementError {
extern "C" void BSTArray_MovementErrorFrame_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void MovementErrorFrame_Read(void* item, void* arg);

struct Cls {
    void* vtable;
};

struct Arr {
    void* data;
    uint32_t size;
};

extern "C" bool BSPathingStream_Trait_Read_MovementError(Cls* self, Arr* arr)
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
}   // namespace ns_BSPathingStream_Trait_Read_MovementError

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
namespace ns_BSPathingStream_Trait_Write_MovementError {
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
bool BSPathingStream_Trait_Write_MovementError(FloatSink* sink, RecordList* list) {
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
}   // namespace ns_BSPathingStream_Trait_Write_MovementError
