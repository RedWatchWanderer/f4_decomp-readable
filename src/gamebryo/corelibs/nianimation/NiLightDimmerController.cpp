// Functions of gamebryo/corelibs/nianimation/NiLightDimmerController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c3c920
namespace ns_NiLightDimmerController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* NiLightDimmerController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _141c3c920_Tls {
    uint32_t prev;
    _141c3c920_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_141c3c920_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _141c3c920_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _141c3c920_Tls guard(0x74);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _141c3c920_Obj* obj = (_141c3c920_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = NiLightDimmerController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_NiLightDimmerController_CreateClone

// @f4 0x141c3ca00
namespace ns_NiLightDimmerController_LoadBinary {
void NiFloatInterpController_LoadBinary();

void NiLightDimmerController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}
}   // namespace ns_NiLightDimmerController_LoadBinary

// @f4 0x141c3ca10
namespace ns_NiLightDimmerController_LinkObject {
void NiFloatInterpController_LinkObject();

void NiLightDimmerController_LinkObject(void)
{
    NiFloatInterpController_LinkObject();
    return;
}
}   // namespace ns_NiLightDimmerController_LinkObject

// @f4 0x141c3ca20
namespace ns_NiLightDimmerController_RegisterStreamables {
unsigned char NiFloatInterpController_RegisterStreamables();

bool NiLightDimmerController_RegisterStreamables()
{
    unsigned char result = NiFloatInterpController_RegisterStreamables();
    return result != 0;
}
}   // namespace ns_NiLightDimmerController_RegisterStreamables

// @f4 0x141c3ca40
namespace ns_NiLightDimmerController_SaveBinary {
void NiFloatInterpController_SaveBinary();

void NiLightDimmerController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace ns_NiLightDimmerController_SaveBinary

// @f4 0x141c3ca50
namespace ns_NiLightDimmerController_IsEqual {
unsigned char NiFloatInterpController_IsEqual();

bool NiLightDimmerController_IsEqual()
{
    unsigned char result = NiFloatInterpController_IsEqual();
    return result != 0;
}
}   // namespace ns_NiLightDimmerController_IsEqual

// @f4 0x141c3ca70
namespace ns_NiLightDimmerController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* NiLightDimmerController_vftable[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void NiFloatInterpController_ctor(void* obj);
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

// Allocates and initializes a NiLightDimmerController instance under TLS tag 0x74.
// src: reasoned name
void* Create_NiLightDimmerController()
{
    AutoTag guard(0x74);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = NiLightDimmerController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_NiLightDimmerController_CreateObject

// @f4 0x141c3cb20
namespace ns_NiLightDimmerController_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const NiLightDimmerController_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* NiLightDimmerController_ctor();
};
// Base class constructor.
void NiFloatInterpController_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::NiLightDimmerController_ctor()
{
    NiFloatInterpController_ctor(this);
    vftable = NiLightDimmerController_vftable;
    return this;
}
}   // namespace ns_NiLightDimmerController_ctor

// @f4 0x141c3cb50
namespace ns_NiLightDimmerController_dtor {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* NiLightDimmerController_vftable[];
void NiTimeController_dtor(Object* apThis);

void NiLightDimmerController_dtor(Object* apThis)
{
	apThis->pVtable = NiLightDimmerController_vftable;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
}
}   // namespace ns_NiLightDimmerController_dtor

// @f4 0x141c3cb90
namespace ns_NiLightDimmerController_Update {
extern float NiInterpController_INVALID_TIME;extern float real_437f0000;struct Data{unsigned field000;unsigned field004;unsigned field008;unsigned field00c;unsigned field010;unsigned field014;unsigned field018;unsigned field01c;unsigned field020;unsigned field024;unsigned field028;unsigned field02c;unsigned field030;unsigned field034;unsigned field038;unsigned field03c;unsigned field040;unsigned field044;unsigned field048;unsigned field04c;unsigned field050;unsigned field054;unsigned field058;unsigned field05c;unsigned field060;unsigned field064;unsigned field068;unsigned field06c;unsigned field070;unsigned field074;unsigned field078;unsigned field07c;unsigned field080;unsigned field084;unsigned field088;unsigned field08c;unsigned field090;unsigned field094;unsigned field098;unsigned field09c;unsigned field0a0;unsigned field0a4;unsigned field0a8;unsigned field0ac;unsigned field0b0;unsigned field0b4;unsigned field0b8;unsigned field0bc;unsigned field0c0;unsigned field0c4;unsigned field0c8;unsigned field0cc;unsigned field0d0;unsigned field0d4;unsigned field0d8;unsigned field0dc;unsigned field0e0;unsigned field0e4;unsigned field0e8;unsigned field0ec;unsigned field0f0;unsigned field0f4;unsigned field0f8;unsigned field0fc;unsigned field100;unsigned field104;unsigned field108;unsigned field10c;unsigned field110;unsigned field114;unsigned field118;unsigned field11c;unsigned field120;unsigned field124;unsigned field128;unsigned field12c;unsigned field130;unsigned field134;unsigned field138;unsigned field13c;unsigned field140;float value;};struct Target{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual Data* GetData();};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void NiLightDimmerController_Update(float&);};void Controller::NiLightDimmerController_Update(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target)target->GetData()->value=value;}}}
}   // namespace ns_NiLightDimmerController_Update

// @f4 0x141c3cc30
namespace ns_NiLightDimmerController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; const TypeInfo* base; };
extern TypeInfo NiLight_ms_RTTI;
struct Object
{
    virtual void slot0();
    virtual void slot1();
    virtual TypeInfo* GetType();
};
struct Controller
{
    bool NiLightDimmerController_InterpTargetIsCorrectType(Object* target) const;
};
bool Controller::NiLightDimmerController_InterpTargetIsCorrectType(Object* target) const
{
    if (target)
    {
        const TypeInfo* type = target->GetType();
        if (type)
        {
            do
            {
                if (type == &NiLight_ms_RTTI)
                    return true;
                type = type->base;
            } while (type);
        }
    }
    return false;
}
}   // namespace ns_NiLightDimmerController_InterpTargetIsCorrectType

// @f4 0x141c3cc80
namespace ns_NiLightDimmerController_GetTargetFloatValue {
// The dimmer of the controller's target light, when it has a target; otherwise leaves the value as it is.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiObject
{
public:
    virtual ~NiObject();

    unsigned char unknown008[0x8];
};

// src: RTTI (NiObjectNET)
class NiObjectNET : public NiObject
{
};

// src: RTTI (NiLight; base NiAVObject); the field as the NIF format names it (src: nif.xml (NifTools), Dimmer).
class NiLight : public NiObjectNET
{
public:
    unsigned char unknown010[0x134];
    float dimmer;   // 144
};

// src: RTTI (NiLightDimmerController; bases NiFloatInterpController ... NiTimeController); target after CommonLibF4
// NiTimeController.h
class NiLightDimmerController : public NiObject
{
public:
    void GetTargetFloatValue(float& value) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

void NiLightDimmerController::GetTargetFloatValue(float& value) const
{
    if (target)
        value = static_cast<NiLight*>(target)->dimmer;
}
}   // namespace ns_NiLightDimmerController_GetTargetFloatValue

// @f4 0x141c3cca0
namespace ns_CreateNS_NiLightDimmerController_Create {
void NiLightDimmerController_CreateObject();

void CreateNS_NiLightDimmerController_Create(void)
{
    NiLightDimmerController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_NiLightDimmerController_Create

// @f4 0x141c3ccb0
namespace ns_NiFloatInterpController_dtor {
struct RefCounted
{
	virtual ~RefCounted() {}
	virtual void DeleteThis() {}
	long refCount;

	void DecRef()
	{
		if ( _InterlockedDecrement( &refCount ) == 0 )
		{
			DeleteThis();
		}
	}
};

struct Container
{
	uint64_t unk_field_1;
	uint64_t unk_field_2;
	uint64_t unk_field_3;
	uint64_t unk_field_4;
	uint64_t unk_field_5;
	uint64_t unk_field_6;
	uint64_t unk_field_7;
	uint64_t unk_field_8;
	uint64_t unk_field_9;
	RefCounted* refCountedPtr;
};

extern "C" void NiTimeController_dtor(void* param);

void NiFloatInterpController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_NiFloatInterpController_dtor

// @f4 0x141c3cce0
namespace ns_NiLightDimmerController_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	void** pVtable;
	char pad08[0x40];
	NiRefObject* p48;
};
extern void* NiLightDimmerController_vftable[];
void NiTimeController_dtor(Object* apThis);

Object* NiLightDimmerController_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = NiLightDimmerController_vftable;
	if (NiRefObject* p48 = apThis->p48)
	{
		if (_InterlockedDecrement(&p48->m_uiRefCount) == 0)
			p48->DeleteThis();
	}
	NiTimeController_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_NiLightDimmerController_scalar_deleting_dtor

// @f4 0x141c3cd60
namespace ns_NiLightDimmerController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiLightDimmerController_ms_RTTI;

class NiLightDimmerController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiLightDimmerController::GetRTTI() const
{
    return &NiLightDimmerController_ms_RTTI;
}
}   // namespace ns_NiLightDimmerController_GetRTTI

// @f4 0x142af18f0
namespace ns_init_NiLightDimmerController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiLightDimmerController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiLightDimmerController type by name.  src: STRING "NiLightDimmerController"
void init_NiLightDimmerController_ms_RTTI()
{
    NiRTTI_ctor(&NiLightDimmerController_ms_RTTI, "NiLightDimmerController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_NiLightDimmerController_ms_RTTI
