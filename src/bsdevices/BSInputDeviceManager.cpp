// Functions of bsdevices/BSInputDeviceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <type_traits>
#include "MemoryManager.h"

// @f4 0x141b2bd10
namespace ns_BSInputDeviceManager_ctor {
struct Dev {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual bool Check();
};
#pragma pack(push,1)
struct Obj {
    char pad0[8];
    uint64_t f8, f10;
    Dev* dev;
    uint64_t f20, f28;
    char pad30[3];
    uint8_t b33;
    uint8_t b34;
    uint8_t b35;
};
#pragma pack(pop)
struct Flags {
    char pad[0x141];
    uint8_t flag;
};

extern Obj* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer;
extern Flags* BSTSingletonSDMBase_pinstanceS_ControlMap;
void* BSInputEventQueue_ctor(void* p);
void BSInputDeviceManager_CreateInputDevices(Obj* self);

Obj* BSInputDeviceManager_ctor(Obj* self) {
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = self;
    self->b33 = 1;
    self->b34 = 0;
    self->b35 = 1;
    if (!BSTSingletonSDMBase_pinstanceS_BSInputEventQueue)
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(&BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    self->f8 = 0;
    self->f10 = 0;
    self->dev = 0;
    self->f20 = 0;
    self->f28 = 0;
    BSInputDeviceManager_CreateInputDevices(self);
    if (self->dev && self->dev->Check())
        BSTSingletonSDMBase_pinstanceS_ControlMap->flag = 1;
    else
        BSTSingletonSDMBase_pinstanceS_ControlMap->flag = 0;
    return self;
}
}   // namespace ns_BSInputDeviceManager_ctor

// @f4 0x141b2bdb0
namespace ns_BSInputDeviceManager_dtor {
extern "C" void BSInputEventQueue_dtor(void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

struct Cls {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_dtor(Cls* self)
{
    void* p = BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
    if (p != nullptr) {
        BSInputEventQueue_dtor(p);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = nullptr;
    }
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
            void* obj2 = *slot;
            if (obj2 != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(obj2);
                reinterpret_cast<void(*)(void*, int)>(vtbl2[4])(obj2, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
    BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager = nullptr;
}
}   // namespace ns_BSInputDeviceManager_dtor

// @f4 0x141b2be30
namespace ns_BSInputDeviceManager_PollInputDevices {
// src: RTTI
class BSInputDevice
{
public:
    virtual ~BSInputDevice();
    virtual void Poll(float timeDelta); // slot 1
};

void Rumble_Update(float timeDelta); // polls the remaining input sources

// src: RTTI
class BSInputDeviceManager
{
public:
    void PollInputDevices(float timeDelta);

    uint64_t       unk00;
    BSInputDevice* devices[5]; // 0x08
    uint8_t        unk30[5];
    bool           enabled;    // 0x35
};

// Polls every device, then the other input sources, while enabled.
void BSInputDeviceManager::PollInputDevices(float timeDelta)
{
    if (enabled)
    {
        for (int i = 0; i < 5; ++i)
        {
            if (devices[i])
            {
                devices[i]->Poll(timeDelta);
            }
        }
        Rumble_Update(timeDelta);
    }
}
}   // namespace ns_BSInputDeviceManager_PollInputDevices

// @f4 0x141b2bea0
namespace ns_BSInputDeviceManager_GetButtonNameFromID {
extern "C" bool BSInputDevice_GetButtonNameFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetButtonNameFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetButtonNameFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSInputDeviceManager_GetButtonNameFromID

// @f4 0x141b2bee0
namespace ns_BSInputDeviceManager_GetButtonIDFromName {
int BSInputDevice_GetButtonIDFromName(void* slot, void* value);

// src: reasoned layout: slots from +8
struct Table {
    void* unk00;     // 00
    void* slots[1];  // 08
};

// src: reasoned; BSInputDevice_GetButtonIDFromName on slot i with the value, or -1 for an empty slot. Name unknown.
int BSInputDeviceManager_GetButtonIDFromName(const Table* table, int i, void* value)
{
    void* slot = table->slots[i];
    if (slot) {
        return BSInputDevice_GetButtonIDFromName(slot, value);
    }
    return -1;
}
}   // namespace ns_BSInputDeviceManager_GetButtonIDFromName

// @f4 0x141b2bf00
namespace ns_BSInputDeviceManager_GetKeyCodeFromID {
extern "C" bool BSInputDevice_GetKeyCodeFromID(void* self, uint32_t index, void* arg);

extern "C" bool BSInputDeviceManager_GetKeyCodeFromID(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (BSInputDevice_GetKeyCodeFromID(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSInputDeviceManager_GetKeyCodeFromID

// @f4 0x141b2bf40
namespace ns_BSInputDeviceManager_QUsingGamepad {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool BSInputDeviceManager_QUsingGamepad() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_QUsingGamepad() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_QUsingGamepad

// @f4 0x141b2bf70
namespace ns_BSInputDeviceManager_IsGamepadConnected {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool BSInputDeviceManager_IsGamepadConnected() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_IsGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_IsGamepadConnected

// @f4 0x141b2bfa0
namespace ns_BSInputDeviceManager_IsDebugGamepadConnected {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool BSInputDeviceManager_IsDebugGamepadConnected() const;
};

// True when there is a part and it says yes.
bool Owner::BSInputDeviceManager_IsDebugGamepadConnected() const
{
    return part && part->Check();
}
}   // namespace ns_BSInputDeviceManager_IsDebugGamepadConnected

// @f4 0x141b2bfd0
namespace ns_BSInputDeviceManager_QGamepad {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BSInputDeviceManager_QGamepad(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_BSInputDeviceManager_QGamepad

// @f4 0x141b2bfe0
namespace ns_BSInputDeviceManager_QDebugGamepad {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* BSInputDeviceManager_QDebugGamepad(UnkObject* self) {
    return self->unk20;
}
}   // namespace ns_BSInputDeviceManager_QDebugGamepad

// @f4 0x141b2bff0
namespace ns_BSInputDeviceManager_QKeyboard {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSInputDeviceManager_QKeyboard(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSInputDeviceManager_QKeyboard

// @f4 0x141b2c000
namespace ns_BSInputDeviceManager_QVkeyboard {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSInputDeviceManager_QVkeyboard(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BSInputDeviceManager_QVkeyboard

// @f4 0x141b2c010
namespace ns_BSInputDeviceManager_QMouse {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSInputDeviceManager_QMouse(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BSInputDeviceManager_QMouse

// @f4 0x141b2c020
namespace ns_BSInputDeviceManager_ClearInputState {
class Device {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
};

struct Manager {
    void* vtable;                    // 00
    Device* devices[5];    // 08
};

// src: reasoned; runs slot 5 on each of the five devices that exist. Name unknown.
void BSInputDeviceManager_ClearInputState(Manager* manager)
{
    for (int i = 0; i < 5; ++i) {
        Device* device = manager->devices[i];
        if (device) {
            device->Slot05();
        }
    }
}
}   // namespace ns_BSInputDeviceManager_ClearInputState

// @f4 0x141b2c060
namespace ns_BSInputDeviceManager_ProcessGamepadEnabledChange {
extern unsigned char bGamepadEnable_G_uValue_str;

// src: reasoned layout: a pending byte at +0x33 and its flag at +0x34
struct Object {
    char unk00[0x33];
    unsigned char value;  // 33
    bool pending;         // 34
};

// src: reasoned; publishes the pending byte to the global once. Name unknown.
void BSInputDeviceManager_ProcessGamepadEnabledChange(Object* object)
{
    if (object->pending) {
        bGamepadEnable_G_uValue_str = object->value;
        object->pending = false;
    }
}
}   // namespace ns_BSInputDeviceManager_ProcessGamepadEnabledChange

// @f4 0x141b2c080
namespace ns_BSInputDeviceManager_SetInputDeviceLightState {
extern uint32_t iGamepadLight_PowerArmorLightR_uValue_str;
extern uint32_t iGamepadLight_PowerArmorLightG_uValue_str;
extern uint32_t iGamepadLight_PowerArmorLightB_uValue_str;
extern uint32_t iGamepadLight_PowerArmorR_uValue_str;
extern uint32_t iGamepadLight_PowerArmorG_uValue_str;
extern uint32_t iGamepadLight_PowerArmorB_uValue_str;
extern uint32_t iGamepadLight_PipboyLightR_uValue_str;
extern uint32_t iGamepadLight_PipboyLightG_uValue_str;
extern uint32_t iGamepadLight_PipboyLightB_uValue_str;

struct ConfigTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

struct Interface {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual bool unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48(ConfigTriple* value) = 0;
    virtual void unk50() = 0;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    Interface* iface;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t flags[3];
};

void BSInputDeviceManager_SetInputDeviceLightState(Owner* self, int index, bool value)
{
    if (self->iface == 0)
        return;

    if (!self->iface->unk18())
        return;

    self->flags[index] = value;

    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (self->flags[i] != 0) {
            ConfigTriple config = {};
            switch (count) {
            case 0:
                config.first = iGamepadLight_PowerArmorLightR_uValue_str;
                config.second = iGamepadLight_PowerArmorLightG_uValue_str;
                config.third = iGamepadLight_PowerArmorLightB_uValue_str;
                break;
            case 1:
                config.first = iGamepadLight_PowerArmorR_uValue_str;
                config.second = iGamepadLight_PowerArmorG_uValue_str;
                config.third = iGamepadLight_PowerArmorB_uValue_str;
                break;
            case 2:
                config.first = iGamepadLight_PipboyLightR_uValue_str;
                config.second = iGamepadLight_PipboyLightG_uValue_str;
                config.third = iGamepadLight_PipboyLightB_uValue_str;
                break;
            }
            self->iface->unk48(&config);
            return;
        }
        ++count;
    }

    return self->iface->unk50();
}
}   // namespace ns_BSInputDeviceManager_SetInputDeviceLightState

// @f4 0x141b2c180
namespace ns_BSInputDeviceManager_CreateInputDevices {
uint64_t BSInputDeviceFactory_CreateInputDevice(uint32_t);
class DispatchInterface_76 {
public:

    virtual uint64_t Invoke() = 0;
};

void BSInputDeviceManager_CreateInputDevices(uint64_t arg1)
{
    const uint64_t callResult151 = BSInputDeviceFactory_CreateInputDevice(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult151;
    const uint64_t callResult291 = BSInputDeviceFactory_CreateInputDevice(4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult291;
    const uint64_t callResult431 = BSInputDeviceFactory_CreateInputDevice(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult431;
    const uint64_t callResult571 = BSInputDeviceFactory_CreateInputDevice(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult571;
    const uint64_t callResult711 = BSInputDeviceFactory_CreateInputDevice(2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = callResult711;
    uint64_t loopValue1 = callResult711;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const uint64_t value821 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
        if (!(value821 == 0)) {
            if (!(loopValue2 != 3)) {
                const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
                loopValue1 = value961;
                *reinterpret_cast<uint32_t*>(loopValue1 + 0xa8) = 1;
            }
            const uint64_t value1101 = *reinterpret_cast<const uint64_t*>(arg1 + (loopValue2 * 8) + 0x8);
            const uint64_t value1151 = *reinterpret_cast<const uint64_t*>(value1101);
            loopValue1 = value1151;
            const uint64_t callResult1181 = reinterpret_cast<DispatchInterface_76*>(value1101)->Invoke();
            loopValue1 = callResult1181;
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(5))) {
            break;
        }
    }
}
}   // namespace ns_BSInputDeviceManager_CreateInputDevices

// @f4 0x141b2c220
namespace ns_BSInputDeviceManager_DestroyInputDevices {
struct Cls {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void BSInputDeviceManager_DestroyInputDevices(Cls* self)
{
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtable = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtable[2])(obj);
            obj = *slot;
            if (obj != nullptr) {
                vtable = *reinterpret_cast<void***>(obj);
                reinterpret_cast<void(*)(void*, int)>(vtable[4])(obj, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
}
}   // namespace ns_BSInputDeviceManager_DestroyInputDevices

// @f4 0x141b2c850
namespace ns_CursorMoveEvent_ctor {
extern void* CursorMoveEvent_vftable[]; // ??_7CursorMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle
{
    void* value;
};

// src: RTTI
class CursorMoveEvent
{
public:
    CursorMoveEvent* CursorMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle unk38; // 0x38
};

CursorMoveEvent* CursorMoveEvent::CursorMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = CursorMoveEvent_vftable;
    unk08 = 1;
    unk38 = Handle();
    unk10 = 2;
    unk30 = 0xa00;
    return this;
}
}   // namespace ns_CursorMoveEvent_ctor

// @f4 0x141b2c8d0
namespace ns_KinectEvent_ctor {
struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	Member38 k38;
};
void IDEvent_ctor(Object* apThis);
extern void* KinectEvent_vftable[];
void BSFixedString_ctor(void* apThis);

Object* KinectEvent_ctor(Object* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = KinectEvent_vftable;
	BSFixedString_ctor(&apThis->k38);
	apThis->u8 = 3;
	apThis->u10 = 6;
	return apThis;
}
}   // namespace ns_KinectEvent_ctor

// @f4 0x141b2c910
namespace ns_MouseMoveEvent_ctor {
extern void* MouseMoveEvent_vftable[]; // ??_7MouseMoveEvent@@6B@

void IDEvent_ctor(void* event); // base constructor

// A pointer-sized handle, cleared by value-initialisation.
struct Handle
{
    void* value;
};

// src: RTTI
class MouseMoveEvent
{
public:
    MouseMoveEvent* MouseMoveEvent_ctor(); // constructor

    void**   vtable; // 0x00
    uint32_t unk08;  // 0x08
    uint32_t unk0C;
    uint32_t unk10;  // 0x10
    uint8_t  unk14[0x1c];
    uint32_t unk30;  // 0x30
    uint32_t unk34;
    Handle unk38; // 0x38
};

MouseMoveEvent* MouseMoveEvent::MouseMoveEvent_ctor()
{
    IDEvent_ctor(this);
    vtable = MouseMoveEvent_vftable;
    unk08 = 1;
    unk38 = Handle();
    unk10 = 1;
    unk30 = 0xa00;
    return this;
}
}   // namespace ns_MouseMoveEvent_ctor

// @f4 0x141b2c950
namespace ns_ThumbstickEvent_ctor {
struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned __int64 u38;
	unsigned __int64 u40;
};
extern void* ThumbstickEvent_vftable[];
void IDEvent_ctor(Object* apThis);

Object* ThumbstickEvent_ctor(Object* apThis)
{
	IDEvent_ctor(apThis);
	apThis->pVtable = ThumbstickEvent_vftable;
	apThis->u8 = 2;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u10 = 4;
	return apThis;
}
}   // namespace ns_ThumbstickEvent_ctor

// @f4 0x141b2c9f0
namespace ns_BSInputEventQueue_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* InputEvent_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;

struct Cls {
    uint8_t unk00[0x788];
};

extern "C" void BSInputEventQueue_dtor(Cls* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    void* vft = &InputEvent_vftable;

    uint8_t* rbx = base + 0xf00;
    int esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x10);
        BSFixedString_dtor(rbx);
        --esi;
        *reinterpret_cast<void**>(rbx - 0x28) = vft;
    } while (esi >= 0);

    uint8_t* rax = base + 0xe18;
    int ecx = 2;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0xd88;
    esi = 5;
    do {
        rbx -= 0x48;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xbd8;
    esi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --esi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (esi >= 0);

    rbx = base + 0xb18;
    int edi = 2;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    rax = base + 0xa58;
    ecx = 0xe;
    do {
        --ecx;
        rax -= 0x30;
        *reinterpret_cast<void**>(rax) = vft;
    } while (ecx >= 0);

    rbx = base + 0x788;
    edi = 0x1d;
    do {
        rbx -= 0x40;
        BSFixedString_dtor(rbx + 0x28);
        --edi;
        *reinterpret_cast<void**>(rbx) = vft;
    } while (edi >= 0);

    BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = nullptr;
}
}   // namespace ns_BSInputEventQueue_dtor

// @f4 0x141b2cb40
namespace ns_CursorMoveEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void CursorMoveEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_CursorMoveEvent_dtor

// @f4 0x141b2cb80
namespace ns_KinectEvent_dtor {
// The engine's fixed string; only its destructor is used here.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString();

    void* m_data;
};

// The input event object whose two strings are released.  src: reasoned name
struct InputEvent {
    void* m_vtbl;           // +0x00
    uint8_t m_pad08[0x20];
    BSFixedString m_str28;  // +0x28
    uint8_t m_pad30[8];
    BSFixedString m_str38;  // +0x38
};

// The base input-event vtable.  src: RTTI
extern "C" uint8_t InputEvent_vftable[];

// Releases the two strings and installs the base event's vtable.
// src: reasoned name
void DestroyInputEvent(InputEvent* self)
{
    self->m_str38.~BSFixedString();
    self->m_str28.~BSFixedString();
    self->m_vtbl = InputEvent_vftable;
}
}   // namespace ns_KinectEvent_dtor

// @f4 0x141b2cbb0
namespace ns_MouseMoveEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void MouseMoveEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_MouseMoveEvent_dtor

// @f4 0x141b2cbe0
namespace ns_ThumbstickEvent_dtor {
struct BSFixedString
{
    ~BSFixedString();
};

struct InputEvent
{
    virtual ~InputEvent() {}
    uint8_t unknown008[0x20];
};

struct DerivedEvent : InputEvent
{
    BSFixedString unknown028;
};

void ThumbstickEvent_dtor(DerivedEvent* event)
{
    event->unknown028.~BSFixedString();
    event->InputEvent::~InputEvent();
}
}   // namespace ns_ThumbstickEvent_dtor

// @f4 0x141b2cc10
namespace ns_BSInputEventQueue_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSInputEventQueue_dtor(void*, int);

void* BSInputEventQueue_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSInputEventQueue_dtor(apArg1, apArg2);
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
}   // namespace ns_BSInputEventQueue_scalar_deleting_dtor

// @f4 0x141b2cc70
namespace ns_CharacterEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVCharacterEvent@@)
class CharacterEvent : public InputEvent {
public:
    virtual ~CharacterEvent() {}
};

// src: RTTI (slot 0 of CharacterEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CharacterEvent* object, unsigned int flags)
{
    object->CharacterEvent::~CharacterEvent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CharacterEvent_scalar_deleting_dtor

// @f4 0x141b2ccc0
namespace ns_CursorMoveEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InputEvent {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent* CursorMoveEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_CursorMoveEvent_scalar_deleting_dtor

// @f4 0x141b2cd30
namespace ns_DeviceConnectEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVInputEvent@@)
class InputEvent {
public:
    virtual ~InputEvent() {}
};

// src: RTTI (.?AVDeviceConnectEvent@@)
class DeviceConnectEvent : public InputEvent {
public:
    virtual ~DeviceConnectEvent() {}
};

// src: RTTI (slot 0 of DeviceConnectEvent's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeviceConnectEvent* object, unsigned int flags)
{
    object->DeviceConnectEvent::~DeviceConnectEvent();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeviceConnectEvent_scalar_deleting_dtor

// @f4 0x141b2cd80
namespace ns_KinectEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" int MemoryManager_Instance_cbuffer;

struct InputEvent {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

extern "C" InputEvent* KinectEvent_scalar_deleting_dtor(InputEvent* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSFixedString_dtor(p + 0x38);
    BSFixedString_dtor(p + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_KinectEvent_scalar_deleting_dtor

// @f4 0x141b2cdf0
namespace ns_MouseMoveEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InputEvent {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent* MouseMoveEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MouseMoveEvent_scalar_deleting_dtor

// @f4 0x141b2ce60
namespace ns_ThumbstickEvent_scalar_deleting_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* InputEvent_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct InputEvent {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" InputEvent* ThumbstickEvent_scalar_deleting_dtor(InputEvent* self, uint32_t flags)
{
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 0x28);
    self->vtable = &InputEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_ThumbstickEvent_scalar_deleting_dtor

// @f4 0x141b2cf00
namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141b2cf30
namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEventQueue {
extern unsigned char BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void* BSInputEventQueue_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BSInputEventQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue == 0)
    {
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = BSInputEventQueue_ctor(BSTSingletonSDMOpStaticBuffer_BSInputEventQueue_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BSInputEventQueue

// @f4 0x141b2cf60
namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue != 0)
    {
        BSInputEventQueue_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_BSInputEventQueue_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141b2cf90
namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEventQueue {
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEventQueue;
void BSInputEventQueue_dtor(void*);

void BSTSingletonSDMBase_KillSDM_BSInputEventQueue()
{
    if (BSTSingletonSDMBase_pinstanceS_BSInputEventQueue != 0)
    {
        BSInputEventQueue_dtor(BSTSingletonSDMBase_pinstanceS_BSInputEventQueue);
        BSTSingletonSDMBase_pinstanceS_BSInputEventQueue = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSInputEventQueue
