// Functions of bspathfinding/BSVirtualPathingNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424fb4c0
namespace ns_BSVirtualPathingNode_ctor_void {
void BSPathingLocation_ctor_void(void* object);

// Runs BSPathingLocation_ctor_void on the object, then clears its pointer at +0x30 and its flags byte at +0x2B; returns the object.
char* BSVirtualPathingNode_ctor_void(char* object)
{
    BSPathingLocation_ctor_void(object);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = 0;
    return object;
}
}   // namespace ns_BSVirtualPathingNode_ctor_void

// @f4 0x1424fb4f0
namespace ns_BSVirtualPathingNode_dtor {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSVirtualPathingNode_dtor();
};

void BSPathingLocation_dtor(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::BSVirtualPathingNode_dtor()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    BSPathingLocation_dtor(this);
}
}   // namespace ns_BSVirtualPathingNode_dtor

// @f4 0x1424fb530
namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode {
struct Counted {
    void* vtable;
    volatile long refCount;
};

void BSPathingLocation_ctor_BSPathingLocation(void* object, const void* source);

// Copies the common part (BSPathingLocation_ctor_BSPathingLocation) and the reference-counted pointer at +0x30, adding a reference; returns the
// object.
char* BSVirtualPathingNode_ctor_BSVirtualPathingNode(char* object, const char* source)
{
    BSPathingLocation_ctor_BSPathingLocation(object, source);
    *reinterpret_cast<Counted**>(object + 0x30) = *reinterpret_cast<Counted* const*>(source + 0x30);
    if (*reinterpret_cast<Counted* const*>(source + 0x30)) {
        _InterlockedIncrement(&(*reinterpret_cast<Counted* const*>(source + 0x30))->refCount);
    }
    return object;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode

// @f4 0x1424fb570
namespace ns_BSVirtualPathingNode_ctor_BSPathingLocation {
extern "C" void BSPathingLocation_ctor_BSPathingLocation(void* self);
extern "C" bool BSPathingLocation_ResolveNavMeshInfo_void(void* self);

extern "C" void* BSVirtualPathingNode_ctor_BSPathingLocation(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_ctor_BSPathingLocation(p);
    *reinterpret_cast<uint64_t*>(p + 0x30) = 0;
    uint8_t value = 2;
    bool result = BSPathingLocation_ResolveNavMeshInfo_void(p);
    if (result) {
        value = 3;
    }
    p[0x2b] = value;
    return self;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSPathingLocation

// @f4 0x1424fb5c0
namespace ns_BSVirtualPathingNode_ctor_BSNavmeshInfo {
extern "C" void BSPathingLocation_ctor_void(void* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(void* self, void* src);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint8_t unk0c[0x1f];
    uint8_t unk2b;
    uint8_t unk2c[0x4];
    void* unk30;
};

extern "C" Cls* BSVirtualPathingNode_ctor_BSNavmeshInfo(Cls* self, void* src)
{
    BSPathingLocation_ctor_void(self);
    self->unk30 = nullptr;
    if (src != nullptr) {
        self->unk2b = 1;
        BSPathingLocation_SetNavMeshInfo(self, src);
        self->unk00 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 4);
        self->unk04 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 8);
        self->unk08 = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0xc);
    }
    return self;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSNavmeshInfo

// @f4 0x1424fb620
namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode_2 {
extern "C" {
void BSPathingLocation_ctor_BSPathingLocation(void* object, const void* location, const void* door);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_Allocate(void* pool, uint64_t size, uint32_t flags, bool clear);
bool BSPathingLocation_ResolveNavMeshInfo_void(void* object);
void* MovementMessageActivateDoor_ctor(void* block, const void* door);
}

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

class BSPathingDoor;

template<class T, class R>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BSPathingLocation
{
public:
    uint8_t pad00[40];
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

class MovementMessage;

class BSVirtualPathingNode
{
public:
    BSPathingLocation Location;
    uint8_t pad30[8];
    BSTSmartPointer<MovementMessage, int> spActionAtNode;

    BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor);
};

// src: PC_PDB_2019 0x1424fb620
BSVirtualPathingNode::BSVirtualPathingNode(const BSPathingLocation& arLocation, const BSTSmartPointer<BSPathingDoor, int>& aspDoor)
{
    BSPathingLocation_ctor_BSPathingLocation(this, &arLocation, &aspDoor);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, false);
    if (block)
        block = MovementMessageActivateDoor_ctor(block, &aspDoor);
    *(void**)((uint8_t*)this + 0x30) = block;
    if (block)
        _InterlockedIncrement((long*)((uint8_t*)block + 8));
    bool resolved = BSPathingLocation_ResolveNavMeshInfo_void(this);
    uint8_t flags = 6;
    if (resolved)
        flags = 7;
    Location.uiClientData = flags;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode_2

// @f4 0x1424fb6c0
namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode_3 {
struct MemoryManager;
struct Door;
struct DoorHandle;

struct DoorMessage
{
    const void* dispatchTable;
    volatile long references;
    void* door;
    const char* command;
};

struct Position
{
    float x;
    float y;
    float z;

    void CopyFrom(const Position& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct DoorRequest
{
    Position position;
    Door* target;
    void* targetNode;
    void* targetReference;
    uint16_t targetIndex;
    uint8_t flags;
    uint8_t mode;
    DoorMessage* message;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
DoorMessage* MovementMessageActivateDoor_ctor(void* storage, const DoorHandle* handle);
DoorRequest* BSPathingLocation_ctor_void(DoorRequest* request);
void BSPathingLocation_SetNavMeshInfo(DoorRequest* request, Door* target);

inline void* AllocateDoorMessage()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(DoorMessage), 0, false);
}

DoorRequest* BSVirtualPathingNode_ctor_BSVirtualPathingNode_2(DoorRequest* request, Door* target,
                           const Position* position, const DoorHandle* handle)
{
    BSPathingLocation_ctor_void(request);
    void* storage = AllocateDoorMessage();
    DoorMessage* message = storage ? MovementMessageActivateDoor_ctor(storage, handle) : 0;
    request->message = message;
    if (message)
        _InterlockedIncrement(&message->references);

    uint8_t mode = 6;
    if (target)
    {
        mode = 7;
        BSPathingLocation_SetNavMeshInfo(request, target);
    }
    request->position.CopyFrom(*position);
    request->mode = mode;
    return request;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSVirtualPathingNode_3

// @f4 0x1424fb780
namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo {
// A position in the world.  src: reasoned name
struct Vec3 {
    int32_t x;  // +0x00
    int32_t y;  // +0x04
    int32_t z;  // +0x08
};

// An entry that keeps a position, a state code and an optional link.  src: reasoned name
struct Entry {
    Vec3 position;          // +0x00
    char pad0c[0x2b - 0x0c];
    volatile uint8_t state; // +0x2b
    char pad2c[0x30 - 0x2c];
    void* link;             // +0x30
};

extern "C" void BSPathingLocation_ctor_void(Entry* self);
extern "C" void BSPathingLocation_SetNavMeshInfo(Entry* self, void* target);

// Builds an entry from a position and an optional link.  src: reasoned name
Entry* BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo(Entry* self, const Vec3* position, void* target)
{
    BSPathingLocation_ctor_void(self);

    self->link = NULL;

    uint8_t state = 2;
    if (target != NULL) {
        state = 3;
        BSPathingLocation_SetNavMeshInfo(self, target);
    }

    self->position.x = position->x;
    self->position.y = position->y;
    self->position.z = position->z;
    self->state = state;

    return self;
}
}   // namespace ns_BSVirtualPathingNode_ctor_NiPoint3_BSNavmeshInfo

// @f4 0x1424fb800
namespace ns_BSVirtualPathingNode_ctor_BSPathingLocation_u_char {
void BSPathingLocation_ctor_BSPathingLocation(void* object, const void* source);

// Copies the common part from the source with BSPathingLocation_ctor_BSPathingLocation, clears the pointer at +0x30 and stores the flags byte at
// +0x2B; returns the object.
char* BSVirtualPathingNode_ctor_BSPathingLocation_u_char(char* object, const void* source, char flags)
{
    BSPathingLocation_ctor_BSPathingLocation(object, source);
    *reinterpret_cast<void**>(object + 0x30) = 0;
    object[0x2B] = flags;
    return object;
}
}   // namespace ns_BSVirtualPathingNode_ctor_BSPathingLocation_u_char

// @f4 0x1424fb840
namespace ns_BSVirtualPathingNode_Read {
void BSPathingLocation_Read(void* object, void* target);
void BSTPathingFactoryManager_Read_MovementControllerNPC(void* target, void* member);

// Runs BSPathingLocation_Read for the object and the target, then BSTPathingFactoryManager_Read_MovementControllerNPC on the target with the object's member at +0x30.
void BSVirtualPathingNode_Read(char* object, void* target)
{
    BSPathingLocation_Read(object, target);
    BSTPathingFactoryManager_Read_MovementControllerNPC(target, object + 0x30);
}
}   // namespace ns_BSVirtualPathingNode_Read

// @f4 0x1424fb880
namespace ns_BSVirtualPathingNode_Write {
// Runs the setup step shared by both paths.  src: reasoned name
extern "C" void BSPathingLocation_Write(void* self, void* object);

// The table of the object being configured.  src: reasoned name
struct ObjectVTable {
    void* unknown[4];
    void (*SetValue)(void* object, int32_t value);  // 0x20
};

// The object being configured.  src: reasoned name
struct ConfigObject {
    ObjectVTable* vtable;  // 0x00
};

// The optional helper object.  src: reasoned name
struct HelperVTable {
    void* unknown[2];
    int32_t (*GetValue)(void* helper);          // 0x10
    void (*Apply)(void* helper, void* object);  // 0x18
};

// The helper object.  src: reasoned name
struct Helper {
    HelperVTable* vtable;  // 0x00
};

// The owner of the optional helper.  src: reasoned name
struct Owner {
    uint8_t pad00[0x30];
    Helper* helper;  // 0x30
};

// Configures the object from the helper when one is present.
// src: reasoned name
void Owner_Configure(Owner* self, ConfigObject* object)
{
    BSPathingLocation_Write(self, object);

    if (self->helper != NULL) {
        int32_t value = self->helper->vtable->GetValue(self->helper);
        object->vtable->SetValue(object, value);
        self->helper->vtable->Apply(self->helper, object);
    } else {
        object->vtable->SetValue(object, 0);
    }
}
}   // namespace ns_BSVirtualPathingNode_Write

// @f4 0x1424fb8f0
namespace ns_BSVirtualPathingNode_Copy {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object2
{
    uint8_t pad0[0x30];
    Object3* spActionAtNode;
};

struct Object3
{
    uint8_t pad0[0x8];
    int refCount;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
Object2* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_ctor_BSPathingLocation(Object2*, Object*);
__forceinline void Help_1(Object2*& result2, Object3*& action)
{
    (&result2->spActionAtNode)[0] = action;
    if (0 != action)
    {
        _InterlockedIncrement((long*)&action->refCount);
    }
}

Object2* BSVirtualPathingNode_Copy(Object* apArg1)
{
    Object2* ret_p2;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Object2* result2 = (Object2*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (result2 != 0)
    {
        BSPathingLocation_ctor_BSPathingLocation(result2, apArg1);
        Help_1(result2, ((&apArg1->spActionAtNode)[0]));
        { ret_p2 = result2; goto exit_p2;
        }
        return result2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSVirtualPathingNode_Copy

// @f4 0x1424fb990
namespace ns_BSVirtualPathingNode_SetLocation {
void BSPathingLocation_operator_assign(void* object);
bool BSPathingLocation_ResolveNavMeshInfo_void(void* object);

// Runs BSPathingLocation_operator_assign, then rebuilds the flags byte at +0x2B: bit 1 always, bit 0 when BSPathingLocation_ResolveNavMeshInfo_void answers true.
void BSVirtualPathingNode_SetLocation(char* object)
{
    char flags = object[0x2B];
    BSPathingLocation_operator_assign(object);
    flags |= 2;
    if (BSPathingLocation_ResolveNavMeshInfo_void(object)) {
        flags |= 1;
    }
    object[0x2B] = flags;
}
}   // namespace ns_BSVirtualPathingNode_SetLocation

// @f4 0x1424fb9d0
namespace ns_BSVirtualPathingNode_UpdateNode {
bool BSPathingLocation_ResolveNavMeshInfo_void(void* object);

// Sets bit 0 of the byte at +0x2B once BSPathingLocation_ResolveNavMeshInfo_void answers true for the object; skips the test when it is set.
void BSVirtualPathingNode_UpdateNode(char* object)
{
    if (!(object[0x2B] & 1) && BSPathingLocation_ResolveNavMeshInfo_void(object)) {
        object[0x2B] |= 1;
    }
}
}   // namespace ns_BSVirtualPathingNode_UpdateNode

// @f4 0x1424fba00
namespace ns_BSVirtualPathingNode_IsVirtualTeleportDoorNode {
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual uint32_t GetId();
};

uint32_t MovementMessageActivateDoor_GetClassType();

// Answers whether the source held at +0x30 reports the same id as MovementMessageActivateDoor_GetClassType.
bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(char* object)
{
    Source* source = *reinterpret_cast<Source**>(object + 0x30);
    if (source) {
        uint32_t id = source->GetId();
        if (id == MovementMessageActivateDoor_GetClassType()) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSVirtualPathingNode_IsVirtualTeleportDoorNode

// @f4 0x1424fba40
namespace ns_BSVirtualPathingNode_GetActionAtNode_BSVirtualPathingNode {
struct Counted {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x30: assigns it to *out (a reference taken, the old one released)
// and answers true; answers false when there is none.
bool BSVirtualPathingNode_GetActionAtNode_BSVirtualPathingNode(char* object, Counted** out)
{
    Counted* held = *reinterpret_cast<Counted**>(object + 0x30);
    if (held) {
        Counted* old = *out;
        if (held != old) {
            _InterlockedIncrement(&held->refCount);
            *out = held;
            if (old && _InterlockedExchangeAdd(&old->refCount, -1) - 1 == 0) {
                old->DeletingDestructor(1);
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSVirtualPathingNode_GetActionAtNode_BSVirtualPathingNode
