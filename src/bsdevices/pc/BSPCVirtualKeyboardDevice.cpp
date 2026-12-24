// Functions of bsdevices/pc/BSPCVirtualKeyboardDevice in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b31990
namespace ns_BSPCVirtualKeyboardDevice_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void BSVirtualKeyboardDevice_ctor(ConstructedObject* object);

extern const char BSPCVirtualKeyboardDevice_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSPCVirtualKeyboardDevice_ctor(ConstructedObject* object)
{
    BSVirtualKeyboardDevice_ctor(object);
    object->vtable = &BSPCVirtualKeyboardDevice_vftable;
    return object;
}
}   // namespace ns_BSPCVirtualKeyboardDevice_ctor

// @f4 0x141b319c0
namespace ns_BSPCVirtualKeyboardDevice_dtor {
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* apThis);
void BSTScatterTableBase_dtor_BSInputDevice(void* apThis);

void BSPCVirtualKeyboardDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSFixedStringCS_uint(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSInputDevice(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace ns_BSPCVirtualKeyboardDevice_dtor

// @f4 0x141b31a00
namespace ns_BSPCVirtualKeyboardDevice_Initialize {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Initialize(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_Initialize

// @f4 0x141b31a10
namespace ns_BSPCVirtualKeyboardDevice_Shutdown {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Shutdown(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_Shutdown

// @f4 0x141b31a20
namespace ns_BSPCVirtualKeyboardDevice_ClearInputState {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_ClearInputState(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_ClearInputState

// @f4 0x141b31a30
namespace ns_BSPCVirtualKeyboardDevice_Poll {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Poll(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_Poll

// @f4 0x141b31a40
namespace ns_BSPCVirtualKeyboardDevice_Start {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Start(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_Start

// @f4 0x141b31a50
namespace ns_BSPCVirtualKeyboardDevice_Stop {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_Stop(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_Stop

// @f4 0x141b31a60
namespace ns_BSPCVirtualKeyboardDevice_UserCancelled {
class BSPCVirtualKeyboardDevice;

void BSPCVirtualKeyboardDevice_UserCancelled(BSPCVirtualKeyboardDevice*)
{
}
}   // namespace ns_BSPCVirtualKeyboardDevice_UserCancelled

// @f4 0x141b31a70
namespace ns_BSVirtualKeyboardDevice_dtor {
struct Member
{
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(); // destructor of the member at 0x48
    void BSTScatterTableBase_dtor_BSInputDevice(); // destructor of the member at 0x18

    uint8_t unk00[0x30];
};

// src: RTTI
class BSInputDevice
{
public:
    BSInputDevice() {}
    virtual ~BSInputDevice() {}

    void BSVirtualKeyboardDevice_dtor();
    void BSInputDevice_ClearButtonMap(); // releases the device's bindings

    uint8_t          unk08[0x10];
    Member first;  // 0x18
    Member second; // 0x48
};

// Destructor.
void BSInputDevice::BSVirtualKeyboardDevice_dtor()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->BSInputDevice::BSInputDevice();
    BSInputDevice_ClearButtonMap();
    second.BSTScatterTableBase_dtor_BSFixedStringCS_uint();
    first.BSTScatterTableBase_dtor_BSInputDevice();
}
}   // namespace ns_BSVirtualKeyboardDevice_dtor

// @f4 0x141b31aa0
namespace ns_BSPCVirtualKeyboardDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSFixedStringCS_uint(void* p);
    void BSTScatterTableBase_dtor_BSInputDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSPCVirtualKeyboardDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSFixedStringCS_uint(&self->m48);
    BSTScatterTableBase_dtor_BSInputDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPCVirtualKeyboardDevice_scalar_deleting_dtor
