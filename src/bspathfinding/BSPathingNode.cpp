// Functions of bspathfinding/BSPathingNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1424cac60
namespace ns_BSPathingNode_ctor_void {
extern void BSPathingLocation_ctor_void(void*);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[0x2B];        // Q4 debt (0x00-0x2A)
    uint8_t f2b;            // +0x2b
    char pad2[4];           // Q4 debt (0x2c-0x2f)
    uint64_t f30;           // +0x30

    Cls* BSPathingNode_ctor_void();
};

Cls* Cls::BSPathingNode_ctor_void()
{
    BSPathingLocation_ctor_void(this);
    f30 = 0;
    f2b = 0;
    return this;
}
}   // namespace ns_BSPathingNode_ctor_void

// @f4 0x1424cac90
namespace ns_BSPathingNode_ctor_BSPathingNode {
extern "C" void BSPathingLocation_ctor_BSPathingLocation(void* self, void* other);

struct RefCounted {
    uint32_t unk00;
    uint32_t unk04;
    volatile long refCount;
};

struct Obj {
    uint8_t unk00[0x30];
    RefCounted* ptr30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Obj* BSPathingNode_ctor_BSPathingNode(Obj* self, Obj* other)
{
    BSPathingLocation_ctor_BSPathingLocation(self, other);
    self->ptr30 = other->ptr30;
    if (other->ptr30 != nullptr) {
        _InterlockedIncrement(&other->ptr30->refCount);
    }
    self->unk38 = other->unk38;
    self->unk3c = other->unk3c;
    self->unk40 = other->unk40;
    return self;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingNode

// @f4 0x1424cace0
namespace ns_BSPathingNode_ctor_BSPathingLocation_NiPoint3 {
extern "C" void BSPathingLocation_ctor_BSPathingLocation(void* self);

struct Sub {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Cls {
    uint8_t unk00[0x2B];
    uint8_t unk2b;
    uint8_t unk2c[0x04];
    void* unk30;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

extern "C" Cls* BSPathingNode_ctor_BSPathingLocation_NiPoint3(Cls* self, void* a2, Sub* src)
{
    BSPathingLocation_ctor_BSPathingLocation(self);
    uint32_t v0 = src->unk00;
    self->unk30 = nullptr;
    self->unk38 = v0;
    uint32_t v1 = src->unk04;
    self->unk3c = v1;
    uint32_t v2 = src->unk08;
    self->unk40 = v2;
    self->unk2b = 0;
    return self;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingLocation_NiPoint3

// @f4 0x1424cad30
namespace ns_BSPathingNode_ctor_BSPathingNode_2 {
struct Object {
    uint8_t field00[0x30];
};

struct Object2 {
    virtual void unk00();
    virtual void unk08();
    uint32_t refCount;
};

struct RefCountedPtr {
    Object2* object;
};

struct Message {
    uint8_t field00[0x2b];
    uint8_t unk2b;
    uint8_t unk2c[4];
    RefCountedPtr door;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
};

struct Vec3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

void BSPathingLocation_ctor_BSPathingLocation(Object* self, const Object* other);
void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object2* MovementMessageActivateDoor_ctor(Object2* self, const RefCountedPtr* source);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

Message* BSPathingNode_ctor_BSPathingNode_2(Message* self, const Object* location, const RefCountedPtr* door, const Vec3* position)
{
    BSPathingLocation_ctor_BSPathingLocation(reinterpret_cast<Object*>(self), location);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* owner = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    Object2* created = owner ? MovementMessageActivateDoor_ctor(reinterpret_cast<Object2*>(owner), door) : 0;

    self->door.object = created;
    if (created)
        _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));

    self->unk38 = position->x;
    self->unk3c = position->y;
    self->unk40 = position->z;

    uint8_t* flagSlot = &self->unk2b;
    *flagSlot = 0;

    return self;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingNode_2

// @f4 0x1424cadd0
namespace ns_BSPathingNode_ctor_BSPathingNode_3 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;  // 08
};

struct ObjectPointer
{
    NiRefObject* object;
};

struct RecordBase
{
    uint32_t unk00;          // 00
    uint32_t unk04;          // 04
    uint32_t unk08;          // 08
    uint64_t unk10;          // 10
    uint64_t unk18;          // 18
    ObjectPointer unk20;     // 20
    uint16_t unk28;          // 28
    uint8_t unk2A;           // 2A
    uint8_t unk2B;           // 2B
};

// Copy constructor of the base record.
RecordBase* BSPathingLocation_ctor_BSPathingLocation(RecordBase* self, const RecordBase& other);

struct PlacedRecord : RecordBase
{
    ObjectPointer object;  // 30
    NiPoint3 position;     // 38

    PlacedRecord* BSPathingNode_ctor_BSPathingNode_3(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point);
};

// Builds the record from a base record, a counted object reference and a position.
PlacedRecord* PlacedRecord::BSPathingNode_ctor_BSPathingNode_3(const RecordBase& base, const ObjectPointer& source, const NiPoint3& point)
{
    BSPathingLocation_ctor_BSPathingLocation(this, base);
    object.object = source.object;
    if (source.object)
        _InterlockedIncrement(&source.object->refCount);
    position.x = point.x;
    position.y = point.y;
    position.z = point.z;
    unk2B = 0;
    return this;
}
}   // namespace ns_BSPathingNode_ctor_BSPathingNode_3

// @f4 0x1424cae30
namespace ns_BSPathingNode_dtor {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSPathingNode_dtor();
};

void BSPathingLocation_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSPathingNode_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSPathingLocation_dtor(this);
}
}   // namespace ns_BSPathingNode_dtor

// @f4 0x1424cae70
namespace ns_BSPathingNode_Read {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* data);
};

struct NiPoint3
{
    float x; // +0x38
    float y; // +0x3c
    float z; // +0x40

    void Read(BSPathingStreamRead& arStream)
    {
        arStream.Read(&x);
        arStream.Read(&y);
        arStream.Read(&z);
    }
};

struct BSPathingNode
{
    char pad0[0x30];
    void* spActionAtNode; // +0x30
    NiPoint3 Tangent; // +0x38

    void Read(BSPathingStreamRead& arStream);
};

void BSPathingLocation_Read(BSPathingNode* self, BSPathingStreamRead& arStream);
void BSTPathingFactoryManager_Read_MovementControllerNPC(BSPathingStreamRead& arStream, void*& spActionAtNode);

void BSPathingNode::Read(BSPathingStreamRead& arStream)
{
    BSPathingLocation_Read(this, arStream);
    Tangent.Read(arStream);
    return BSTPathingFactoryManager_Read_MovementControllerNPC(arStream, spActionAtNode);
}
}   // namespace ns_BSPathingNode_Read

// @f4 0x1424caee0
namespace ns_BSPathingNode_Write {
class SaveStream {
public:
    virtual void Unk00();
    virtual void WriteFloat(float value);
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteUInt32(uint32_t value);
};

class SavedChild {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual uint32_t GetSaveType();
    virtual void Save(SaveStream* stream);
};

struct SavedVector {
    void BSPathingNode_Write(SaveStream* stream);

    uint8_t unk00[0x30];
    SavedChild* child;
    float x;
    float y;
    float z;
};

void BSPathingLocation_Write(SavedVector* object, SaveStream* stream);

// Saves the base part, the three components, then the child's type and data (type 0 when there is none).
void SavedVector::BSPathingNode_Write(SaveStream* stream) {
    BSPathingLocation_Write(this, stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    if (child) {
        uint32_t type = child->GetSaveType();
        stream->WriteUInt32(type);
        child->Save(stream);
    } else {
        stream->WriteUInt32(0);
    }
}
}   // namespace ns_BSPathingNode_Write

// @f4 0x1424caf70
namespace ns_BSPathingNode_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

struct MovementMessage
{
    virtual ~MovementMessage();
    volatile long uiRefCount;       // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aOther) : pPtr(aOther.pPtr)
    {
        if (aOther.pPtr)
            _InterlockedIncrement(&aOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& aOther) throw();
    char pad[0x30];
};

class BSPathingNode
{
public:
    BSPathingNode* Copy() const;

    static void* operator new(size_t aSize) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, aSize, 0, false);
    }

    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage> spActionAtNode;
    NiPoint3 Tangent;
};

// src: PC_PDB_2019 0x1424caf70
BSPathingNode* BSPathingNode::Copy() const
{
    return new BSPathingNode(*this);
}
}   // namespace ns_BSPathingNode_Copy

// @f4 0x142b39120
namespace ns_init_DEG_15_BSPathingNode {
extern float DEG_1_BSPathingNode;
extern float real_41700000;
extern float DEG_15_BSPathingNode;

void init_DEG_15_BSPathingNode()
{
	DEG_15_BSPathingNode = real_41700000 * DEG_1_BSPathingNode;
}
}   // namespace ns_init_DEG_15_BSPathingNode

// @f4 0x142b39140
namespace ns_init_DEG_1_BSPathingNode {
extern float DEG_TO_RAD_BSPathingNode;
extern float DEG_1_BSPathingNode;

void init_DEG_1_BSPathingNode()
{
    DEG_1_BSPathingNode = DEG_TO_RAD_BSPathingNode;
}
}   // namespace ns_init_DEG_1_BSPathingNode

// @f4 0x142b39160
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNode {
extern float DEG_15_BSPathingNode;
extern float fMaxAngleToConsiderForwardC_BSPathingNode;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNode()
{
    fMaxAngleToConsiderForwardC_BSPathingNode = DEG_15_BSPathingNode;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathingNode

// @f4 0x142b39180
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingNode {
extern float DEG_1_BSPathingNode;
extern float fSmallAngleS_BSPathingNode;

void init_Movement_Constants_fSmallAngleS_BSPathingNode()
{
    fSmallAngleS_BSPathingNode = DEG_1_BSPathingNode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathingNode

// @f4 0x142b391a0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingNode {
extern float DEG_1_BSPathingNode;
extern float fSmallAngleSpeedS_BSPathingNode;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathingNode()
{
    fSmallAngleSpeedS_BSPathingNode = DEG_1_BSPathingNode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathingNode
