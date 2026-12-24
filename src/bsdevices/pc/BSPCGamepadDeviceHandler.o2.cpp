// Functions of bsdevices/pc/BSPCGamepadDeviceHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

// @f4 0x141b31b20
namespace ns_BSPCGamepadDeviceHandler_ctor {
struct Object
{
	void** pVtable;
	char pad08[0xa8];
	unsigned __int64 uiValue;
};
extern void* BSPCGamepadDeviceHandler_vftable[];
void BSGamepadDevice_ctor(Object* apThis);

Object* BSPCGamepadDeviceHandler_ctor(Object* apThis)
{
	BSGamepadDevice_ctor(apThis);
	apThis->pVtable = BSPCGamepadDeviceHandler_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_BSPCGamepadDeviceHandler_ctor

// @f4 0x141b31b60
namespace ns_BSPCGamepadDeviceHandler_dtor {
// Vtables of the handler and its base class.  src: RTTI (class keys)
extern "C" char BSPCGamepadDeviceHandler_vftable[];   // ??_7BSPCGamepadDeviceHandler@@6B@
extern "C" char BSInputDevice_vftable[];   // ??_7BSInputDevice@@6B@

// Releases the gamepad device at +0xb0.  src: reasoned name
struct Device;

struct DeviceVtbl {
    void* pad000[4];                       // +0x00 .. +0x1f
    void (*release)(Device* self, int mode);   // +0x20
};

struct Device {
    DeviceVtbl* vtable;
};

// Destroys the object's base state.  src: reasoned name
void BSInputDevice_ClearButtonMap(void* self);

// Destroys the member at +0x48.  src: reasoned name
void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* member);

// Destroys the member at +0x18.  src: reasoned name
void BSTScatterTableBase_dtor_BSGamepadDevice(void* member);

// Gamepad device handler object.  src: reasoned name
struct GamepadHandler {
    void** vtable;          // +0
    char pad008[0xa8];
    Device* device;         // +0xb0
};

// Tears the gamepad handler down.  src: reasoned name
void BSPCGamepadDeviceHandler_dtor(GamepadHandler* self)
{
    self->vtable = (void**)BSPCGamepadDeviceHandler_vftable;

    Device* device = self->device;
    if (device)
        device->vtable->release(device, 1);

    self->vtable = (void**)BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSGamepadDevice_2((char*)self + 0x48);
    BSTScatterTableBase_dtor_BSGamepadDevice((char*)self + 0x18);
}
}   // namespace ns_BSPCGamepadDeviceHandler_dtor

// @f4 0x141b31bc0
namespace ns_BSPCGamepadDeviceHandler_Initialize {
class Object {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
};

void scePadInit(Object* object);

// src: reasoned; scePadInit, then vtable slot 14. Name unknown.
void BSPCGamepadDeviceHandler_Initialize(Object* object)
{
    scePadInit(object);
    object->Slot14();
}
}   // namespace ns_BSPCGamepadDeviceHandler_Initialize

// @f4 0x141b31bf0
namespace ns_BSPCGamepadDeviceHandler_Poll {
// src: reasoned layout from this function: the gamepad device (slot 3 says it is connected, slot 1 polls it)
class GamepadDevice {
public:
    virtual void v00();
    virtual void v01(float time);
    virtual void v02();
    virtual bool v03();

    uint32_t unk08;
    int32_t userIndex;   // 0C
    uint8_t unk10[0x9c];
    bool enabled;        // AC
};

// src: RTTI (.?AVBSPCGamepadDeviceHandler@@, a BSInputDevice); fields from this function; slot 14 resets it
class BSPCGamepadDeviceHandlerView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();

    uint32_t unk08;
    int32_t userIndex;      // 0C
    uint8_t unk10[0x9c];
    bool enabled;           // AC
    uint8_t unkAD[3];
    GamepadDevice* device;  // B0
};

extern bool bGamepadEnable_G_uValue_str;   // whether gamepad input is allowed

// src: RTTI (slot 1 of BSPCGamepadDeviceHandler's vtable); the function's name is not known. Copies the enabled flag
// and user index to the device, resets the handler (slot 14) unless it is enabled with a user and input is allowed,
// and polls a connected device with the frame time.
void BSPCGamepadDeviceHandler_Poll(BSPCGamepadDeviceHandlerView* handler, float time)
{
    if (handler->device) {
        handler->device->enabled = handler->enabled;
        handler->device->userIndex = handler->userIndex;
    }
    if (!handler->enabled || handler->userIndex == -1 || !bGamepadEnable_G_uValue_str) {
        handler->v14();
    }
    if (handler->device && handler->device->v03() && bGamepadEnable_G_uValue_str) {
        handler->device->v01(time);
    }
}
}   // namespace ns_BSPCGamepadDeviceHandler_Poll

// @f4 0x141b31c90
namespace ns_BSPCGamepadDeviceHandler_Shutdown {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x10
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_Shutdown(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_Shutdown(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_Shutdown

// @f4 0x141b31cb0
namespace ns_BSPCGamepadDeviceHandler_ClearInputState {
// src: RTTI — BSPCGamepadDeviceHandler, virtual function slot 5.
// The forwarded object's slot at vtable +0x28 is modelled as onDeviceChange.
class GamepadForwardTarget {
public:
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void onDeviceChange() {}
};

// src: RTTI — BSPCGamepadDeviceHandler stand-in (only the fields this function needs).
class BSPCGamepadDeviceHandler {
public:
    char unk00[0xb0];
    GamepadForwardTarget* target;   // +0xb0

    void ClearInputState();
};

void BSPCGamepadDeviceHandler::ClearInputState() {
    if (target)
        target->onDeviceChange();
}
}   // namespace ns_BSPCGamepadDeviceHandler_ClearInputState

// @f4 0x141b31cd0
namespace ns_BSPCGamepadDeviceHandler_SetVibration {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x30
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetVibration(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetVibration(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetVibration

// @f4 0x141b31f20
namespace ns_BSPCGamepadDeviceHandler_SetDirectionRepeatRates {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x38
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetDirectionRepeatRates(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetDirectionRepeatRates

// @f4 0x141b31f40
namespace ns_BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x40
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_RestoreDirectionRepeatRates

// @f4 0x141b31f60
namespace ns_BSPCGamepadDeviceHandler_SetDeviceLight {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x48
};

// An object with an optional part at +0xb0.  src: reasoned name
struct Owner {
    char unknown000[0xb0];
    Part* part;

    void BSPCGamepadDeviceHandler_SetDeviceLight(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::BSPCGamepadDeviceHandler_SetDeviceLight(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_BSPCGamepadDeviceHandler_SetDeviceLight

// @f4 0x141b31f80
namespace ns_BSPCGamepadDeviceHandler_ResetDeviceLight {
// Real name: BSPCGamepadDeviceHandler::ResetDeviceLight  // src: PDB 1.10.155
class BSPCGamepadDeviceDelegate
{
public:
    virtual void Initialize() {}
    virtual void Poll(float) {}
    virtual void Shutdown() {}
    virtual bool IsConnected() { return false; }
    virtual void dtr_BSInputDevice() {}
    virtual void ClearInputState() {}
    virtual void SetVibration(float, float) {}
    virtual void SetDirectionRepeatRates(float, float, bool) {}
    virtual void RestoreDirectionRepeatRates(bool) {}
    virtual void SetDeviceLight(const unsigned int (*)[3]) {}
    virtual void ResetDeviceLight() {}
};

class BSPCGamepadDeviceHandler
{
public:
    unsigned char basePadding[0xb0];
    BSPCGamepadDeviceDelegate* pCurrentPCGamePadDelegate;
};

void BSPCGamepadDeviceHandler_ResetDeviceLight(BSPCGamepadDeviceHandler* handler)
{
    BSPCGamepadDeviceDelegate* delegate = handler->pCurrentPCGamePadDelegate;
    if (delegate != nullptr)
        delegate->ResetDeviceLight();
}
}   // namespace ns_BSPCGamepadDeviceHandler_ResetDeviceLight

// @f4 0x141b31fa0
namespace ns_BSPCGamepadDevice_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPCGamepadDevice_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = BSPCGamepadDevice_vftable;
    return this;
}
}   // namespace ns_BSPCGamepadDevice_ctor

// @f4 0x141b31fd0
namespace ns_BSPCGamepadDeviceDelegate_ctor {
struct DispatchObject { const void* dispatch; };
extern const char BSPCGamepadDeviceDelegate_vftable[];
void BSGamepadDevice_ctor(DispatchObject* self);

DispatchObject* BSPCGamepadDeviceDelegate_ctor(DispatchObject* self)
{
    BSGamepadDevice_ctor(self);
    self->dispatch = BSPCGamepadDeviceDelegate_vftable;
    return self;
}
}   // namespace ns_BSPCGamepadDeviceDelegate_ctor
