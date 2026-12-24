// Functions of bsdevices/pc/BSPCGamepadDeviceHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141b32000
namespace ns_BSPCOrbisGamepadDevice_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPCOrbisGamepadDevice_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPCOrbisGamepadDevice_ctor();
};
// Base class constructor.
void BSGamepadDevice_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPCOrbisGamepadDevice_ctor()
{
    BSGamepadDevice_ctor(this);
    vftable = BSPCOrbisGamepadDevice_vftable;
    return this;
}
}   // namespace ns_BSPCOrbisGamepadDevice_ctor

// @f4 0x141b32030
namespace ns_BSPCGamepadDevice_dtor {
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* apThis);
void BSTScatterTableBase_dtor_BSGamepadDevice(void* apThis);

void BSPCGamepadDevice_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSGamepadDevice_2(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSGamepadDevice(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace ns_BSPCGamepadDevice_dtor

// @f4 0x141b32060
namespace ns_BSPCGamepadDeviceDelegate_dtor {
extern void* BSInputDevice_vftable[];
void BSInputDevice_ClearButtonMap(void* apThis);
void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* apThis);
void BSTScatterTableBase_dtor_BSGamepadDevice(void* apThis);

void BSPCGamepadDeviceDelegate_dtor(void** apThis)
{
	*apThis = BSInputDevice_vftable;
	BSInputDevice_ClearButtonMap(apThis);
	BSTScatterTableBase_dtor_BSGamepadDevice_2(reinterpret_cast<char*>(apThis) + 0x48);
	BSTScatterTableBase_dtor_BSGamepadDevice(reinterpret_cast<char*>(apThis) + 0x18);
}
}   // namespace ns_BSPCGamepadDeviceDelegate_dtor

// @f4 0x141b32090
namespace ns_BSPCOrbisGamepadDevice_dtor {
class BSInputDevice;

void BSInputDevice_ClearButtonMap(BSInputDevice* device) throw();

// The device's two button hash maps (BSTHashMap, 0x30 bytes each); only their destructors are used here.
struct BSInputDeviceButtonMap {
    ~BSInputDeviceButtonMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

struct BSInputDeviceCodeMap {
    ~BSInputDeviceCodeMap();

    uint32_t unk00;
    uint32_t freeCount;     // 0x04
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t sentinel;      // 0x10
    uint64_t unk18;
    void* entries;          // 0x20
    uint64_t unk28;
};

void BSTScatterTableBase_dtor_BSGamepadDevice(BSInputDeviceButtonMap* map) throw();
void BSTScatterTableBase_dtor_BSGamepadDevice_2(BSInputDeviceCodeMap* map) throw();

inline BSInputDeviceButtonMap::~BSInputDeviceButtonMap() { BSTScatterTableBase_dtor_BSGamepadDevice(this); }
inline BSInputDeviceCodeMap::~BSInputDeviceCodeMap() { BSTScatterTableBase_dtor_BSGamepadDevice_2(this); }

// src: RTTI (BSInputDevice vtable)
class BSInputDevice {
public:
    virtual ~BSInputDevice();

    uint32_t deviceType;                    // 0x08
    uint32_t deviceID;                      // 0x0C
    uint64_t unk10;
    BSInputDeviceButtonMap buttonNameMap;   // 0x18
    BSInputDeviceCodeMap buttonCodeMap;     // 0x48
};

BSInputDevice::~BSInputDevice()
{
    BSInputDevice_ClearButtonMap(this);
}
}   // namespace ns_BSPCOrbisGamepadDevice_dtor

// @f4 0x141b320c0
namespace ns_BSPCGamepadDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* p);
    void BSTScatterTableBase_dtor_BSGamepadDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSPCGamepadDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSGamepadDevice_2(&self->m48);
    BSTScatterTableBase_dtor_BSGamepadDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPCGamepadDevice_scalar_deleting_dtor

// @f4 0x141b32140
namespace ns_BSPCGamepadDeviceDelegate_scalar_deleting_dtor {
// src: RTTI (??_7BSInputDevice@@6B@ vtable reference in the target).
// The input device base object; only the fields the initializer touches are named.
struct BSInputDevice {
    virtual void vfunc() {}
    void* unk08;
    void* unk10;
    void* field18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* field48;
    void* unk50;
    void* unk58;

    BSInputDevice(int arg);
};

extern int32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* a1, void* a2);
extern void MemoryManager_Deallocate(void* a1, void* a2, void* a3);
extern void BSInputDevice_ClearButtonMap(void* a1);
extern void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* a1);
extern void BSTScatterTableBase_dtor_BSGamepadDevice(void* a1);

// BSInputDevice base initializer (BSPCGamepadDeviceDelegate, virtual slot 4).
BSInputDevice::BSInputDevice(int arg)
{
    BSInputDevice_ClearButtonMap(this);
    BSTScatterTableBase_dtor_BSGamepadDevice_2(&field48);
    BSTScatterTableBase_dtor_BSGamepadDevice(&field18);
    if (arg & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_BSPCGamepadDeviceDelegate_scalar_deleting_dtor

// @f4 0x141b321c0
namespace ns_BSPCGamepadDeviceHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;extern void* BSPCGamepadDeviceHandler_vftable[];extern void* BSInputDevice_vftable[];
struct Data{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void DeleteThis(unsigned);};
struct Part18{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void BSTScatterTableBase_dtor_BSGamepadDevice();};struct Part48{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void BSTScatterTableBase_dtor_BSGamepadDevice_2();};struct Object{void* vtable;void* field08;void* field10;Part18 a;Part48 b;Data* data;void BSInputDevice_ClearButtonMap();Object* BSPCGamepadDeviceHandler_scalar_deleting_dtor(unsigned);};Object* Object::BSPCGamepadDeviceHandler_scalar_deleting_dtor(unsigned flags){vtable=BSPCGamepadDeviceHandler_vftable;if(data)data->DeleteThis(1);vtable=BSInputDevice_vftable;BSInputDevice_ClearButtonMap();b.BSTScatterTableBase_dtor_BSGamepadDevice_2();a.BSTScatterTableBase_dtor_BSGamepadDevice();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_BSPCGamepadDeviceHandler_scalar_deleting_dtor

// @f4 0x141b32260
namespace ns_BSPCOrbisGamepadDevice_scalar_deleting_dtor {
extern "C" {
    extern const void* BSInputDevice_vftable[];
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    void BSInputDevice_ClearButtonMap(void* p);
    void BSTScatterTableBase_dtor_BSGamepadDevice_2(void* p);
    void BSTScatterTableBase_dtor_BSGamepadDevice(void* p);
    void MemoryManager_UpdateInitState(void* a, void* b);
    void MemoryManager_Deallocate(void* a, void* b, int c);
}

struct Obj {
    const void** vptr;
    uint64_t unk08[2];
    uint64_t m18[6];
    uint64_t m48;
};

Obj* BSPCOrbisGamepadDevice_scalar_deleting_dtor(Obj* self, uint32_t flags) {
    self->vptr = BSInputDevice_vftable;
    BSInputDevice_ClearButtonMap(self);
    BSTScatterTableBase_dtor_BSGamepadDevice_2(&self->m48);
    BSTScatterTableBase_dtor_BSGamepadDevice(&self->m18);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSPCOrbisGamepadDevice_scalar_deleting_dtor

// @f4 0x141b322e0
namespace ns_BSPCGamepadDeviceDelegate_ClearInputState {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_ClearInputState(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace ns_BSPCGamepadDeviceDelegate_ClearInputState

// @f4 0x141b322f0
namespace ns_BSPCGamepadDeviceDelegate_Initialize {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Initialize(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace ns_BSPCGamepadDeviceDelegate_Initialize

// @f4 0x141b32300
namespace ns_BSPCGamepadDeviceDelegate_Poll {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Poll(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace ns_BSPCGamepadDeviceDelegate_Poll

// @f4 0x141b32310
namespace ns_BSPCGamepadDeviceDelegate_SetConnectedState {
struct Obj {
    char m_pad[0xac];
    unsigned char m_value;
};

void BSPCGamepadDeviceDelegate_SetConnectedState(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSPCGamepadDeviceDelegate_SetConnectedState

// @f4 0x141b32320
namespace ns_BSPCGamepadDeviceDelegate_SetDeviceID {
struct Object
{
    uint8_t unk00[0xC];
    uint32_t value; // 0x0C
};

// Sets the 32-bit field at offset 0xC.
void BSPCGamepadDeviceDelegate_SetDeviceID(Object* object, uint32_t value)
{
    object->value = value;
}
}   // namespace ns_BSPCGamepadDeviceDelegate_SetDeviceID

// @f4 0x141b32330
namespace ns_BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler {
struct Obj {
    char m_pad_0x0[0xb0];
    void* m_value;
};

void BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BSPCGamepadDeviceDelegate_SetGamepadDeviceHandler

// @f4 0x141b32340
namespace ns_BSPCGamepadDeviceDelegate_SetVibration {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_SetVibration(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace ns_BSPCGamepadDeviceDelegate_SetVibration

// @f4 0x141b32350
namespace ns_BSPCGamepadDeviceDelegate_Shutdown {
class BSPCGamepadDeviceDelegate;

void BSPCGamepadDeviceDelegate_Shutdown(BSPCGamepadDeviceDelegate*)
{
}
}   // namespace ns_BSPCGamepadDeviceDelegate_Shutdown
