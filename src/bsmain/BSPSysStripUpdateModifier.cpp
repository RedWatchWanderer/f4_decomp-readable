// Functions of bsmain/BSPSysStripUpdateModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include <string.h>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141cfd590
namespace ns_BSPSysStripUpdateModifier_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSPSysStripUpdateModifier_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiPSysModifier_ctor_void(void* mem);
void NiPSysModifier_CopyMembers(void* self, void* prop, void* arg);
}

struct _141cfd590_Tls {
    uint32_t prev;
    _141cfd590_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141cfd590_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141cfd590_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141cfd590_Tls guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141cfd590_Obj* obj = (_141cfd590_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (obj) {
        NiPSysModifier_ctor_void(obj);
        obj->vtbl = BSPSysStripUpdateModifier_vftable;
    } else {
        obj = 0;
    }
    NiPSysModifier_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_BSPSysStripUpdateModifier_CreateClone

// @f4 0x141cfd670
namespace ns_BSPSysStripUpdateModifier_LoadBinary {
uint64_t NiPSysModifier_LoadBinary();
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSPSysStripUpdateModifier_LoadBinary(uint64_t arg1, uint64_t arg2)
{
    NiPSysModifier_LoadBinary();
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0x1f40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 + 0x398);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_33*>(value3)->Invoke(arg1 + 0x30, 4);
    *reinterpret_cast<uint64_t*>(value3 + 0x8) = (*reinterpret_cast<const uint64_t*>(value3 + 0x8) + callResult2);
    return callResult2;
}
}   // namespace ns_BSPSysStripUpdateModifier_LoadBinary

// @f4 0x141cfd6c0
namespace ns_BSPSysStripUpdateModifier_LinkObject {
void NiPSysModifier_LinkObject();

void BSPSysStripUpdateModifier_LinkObject(void)
{
    NiPSysModifier_LinkObject();
    return;
}
}   // namespace ns_BSPSysStripUpdateModifier_LinkObject

// @f4 0x141cfd6d0
namespace ns_BSPSysStripUpdateModifier_RegisterStreamables {
void NiPSysModifier_RegisterStreamables();

void BSPSysStripUpdateModifier_RegisterStreamables(void)
{
    NiPSysModifier_RegisterStreamables();
    return;
}
}   // namespace ns_BSPSysStripUpdateModifier_RegisterStreamables

// @f4 0x141cfd6e0
namespace ns_BSPSysStripUpdateModifier_SaveBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x30
    uint64_t position;
};

// The file's stream sits at +0x3a0.  src: reasoned name
struct File {
    char unknown000[0x3a0];
    Stream* stream;
};

// A record with a 4-byte field at +0x30.  src: reasoned name
struct Record {
    char unknown000[0x30];
    uint32_t value;

    void BSPSysStripUpdateModifier_SaveBinary(File* file);
};

void NiPSysModifier_SaveBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSPSysStripUpdateModifier_SaveBinary(File* file)
{
    NiPSysModifier_SaveBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_BSPSysStripUpdateModifier_SaveBinary

// @f4 0x141cfd780
namespace ns_BSPSysStripUpdateModifier_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSPSysStripUpdateModifier_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiPSysModifier_ctor_void(void* obj);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct CreatedObj {
    void* vtbl;
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Allocates and initializes a BSPSysStripUpdateModifier instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSPSysStripUpdateModifier()
{
    AutoTag guard(0x3b);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x38, 0, false);
    if (obj) {
        NiPSysModifier_ctor_void(obj);
        obj->vtbl = BSPSysStripUpdateModifier_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSPSysStripUpdateModifier_CreateObject

// @f4 0x141cfd8b0
namespace ns_BSPSysStripUpdateModifier_Update {
// src: reasoned layout. The strip particle data the modifier updates (its active particle count at +0x14).
struct StripParticleData {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint16_t activeCount;  // 14
};

float BSStripPSysData_GetPointLastUpdateTime(StripParticleData* data, uint16_t index);  // the time of the particle's last strip point
void BSStripPSysData_UpdatePoints(StripParticleData* data, uint16_t index, float time, void* system, void* transform);  // adds a strip point

// src: RTTI (.?AVBSPSysStripUpdateModifier@@); fields from this function
class BSPSysStripUpdateModifier {
public:
    virtual ~BSPSysStripUpdateModifier();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    float updateDelta;  // 30
};

// src: RTTI (slot 40 of BSPSysStripUpdateModifier's vtable) and a reasoned name. Adds a new strip point to every
// active particle whose last point is older than the update interval.
bool Update(BSPSysStripUpdateModifier* modifier, float time, StripParticleData* data, void* system, void* unused,
            void* transform)
{
    int count = data->activeCount;
    for (uint16_t i = 0; i < count; ++i) {
        if (time - BSStripPSysData_GetPointLastUpdateTime(data, i) > modifier->updateDelta) {
            BSStripPSysData_UpdatePoints(data, i, time, system, transform);
        }
    }
    return true;
}
}   // namespace ns_BSPSysStripUpdateModifier_Update

// @f4 0x141cfd950
namespace ns_BSPSysStripUpdateModifier_Initialize {
// Initializes a particle of strip particle data: the data's own initialization of that point.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiPoint3;

// src: RTTI (NiPSysData)
class NiPSysData : public NiObject
{
};

// src: RTTI (BSStripPSysData)
class BSStripPSysData : public NiPSysData
{
public:
    void InitializePoint(uint16_t particle);   // initializes a point of the strip
};

// src: RTTI (BSPSysStripUpdateModifier)
class BSPSysStripUpdateModifier : public NiObject
{
public:
    void Initialize(NiPSysData* data, uint16_t particle, NiPoint3*);
};

void BSPSysStripUpdateModifier::Initialize(NiPSysData* data, uint16_t particle, NiPoint3*)
{
    static_cast<BSStripPSysData*>(data)->InitializePoint(particle);
}
}   // namespace ns_BSPSysStripUpdateModifier_Initialize

// @f4 0x141cfd970
namespace ns_BSPSysStripUpdateModifier_ctor_void {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BSPSysStripUpdateModifier_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BSPSysStripUpdateModifier_ctor_void();
};
// Base class constructor.
void NiPSysModifier_ctor_void(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BSPSysStripUpdateModifier_ctor_void()
{
    NiPSysModifier_ctor_void(this);
    vftable = BSPSysStripUpdateModifier_vftable;
    return this;
}
}   // namespace ns_BSPSysStripUpdateModifier_ctor_void

// @f4 0x141cfd9a0
namespace ns_CreateNS_BSPSysStripUpdateModifier_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSPSysStripUpdateModifier_CreateObject();

void CreateNS_BSPSysStripUpdateModifier_Create(void)
{
    BSPSysStripUpdateModifier_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSPSysStripUpdateModifier_Create

// @f4 0x141cfd9b0
namespace ns_BSPSysStripUpdateModifier_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiPSysModifier_dtor(void* object);

// src: RTTI (BSPSysStripUpdateModifier, vtable slot 0 is its scalar deleting destructor)
class BSPSysStripUpdateModifier
{
public:
	virtual ~BSPSysStripUpdateModifier() { NiPSysModifier_dtor(this); }

	void* BSPSysStripUpdateModifier_scalar_deleting_dtor(unsigned int flags);
};

void* BSPSysStripUpdateModifier::BSPSysStripUpdateModifier_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPSysStripUpdateModifier::~BSPSysStripUpdateModifier();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPSysStripUpdateModifier_scalar_deleting_dtor

// @f4 0x141cfda10
namespace ns_BSPSysStripUpdateModifier_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSPSysStripUpdateModifier_ms_RTTI;

class BSPSysStripUpdateModifier {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPSysStripUpdateModifier::GetRTTI() const
{
    return &BSPSysStripUpdateModifier_ms_RTTI;
}
}   // namespace ns_BSPSysStripUpdateModifier_GetRTTI

// @f4 0x142af5980
namespace ns_init_BSPSysStripUpdateModifier_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSPSysStripUpdateModifier_ms_RTTI;
extern TypeInfo NiPSysModifier_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSPSysStripUpdateModifier type by name.  src: STRING "BSPSysStripUpdateModifier"
void init_BSPSysStripUpdateModifier_ms_RTTI()
{
    NiRTTI_ctor(&BSPSysStripUpdateModifier_ms_RTTI, "BSPSysStripUpdateModifier", &NiPSysModifier_ms_RTTI);
}
}   // namespace ns_init_BSPSysStripUpdateModifier_ms_RTTI
