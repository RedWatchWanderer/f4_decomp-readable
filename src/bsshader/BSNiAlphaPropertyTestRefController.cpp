// Functions of bsshader/BSNiAlphaPropertyTestRefController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1428c6710
namespace ns_BSNiAlphaPropertyTestRefController_CreateClone {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern void* BSNiAlphaPropertyTestRefController_vftable[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void NiFloatInterpController_ctor(void* mem);
void NiFloatInterpController_CopyMembers(void* self, void* prop, void* arg);
}

struct _1428c6710_Tls {
    uint32_t prev;
    _1428c6710_Tls(uint32_t v) : prev(etMemContextS_2) {
        etMemContextS_2 = v;
    }
    ~_1428c6710_Tls() {
        etMemContextS_2 = prev;
    }
};

struct _1428c6710_Obj {
    void* vtbl;
};

// Allocates a property under guarded TLS mode and attaches it to the target object.
// src: RTTI
void* CreateGuardedProperty(void* self, void* arg) {
    _1428c6710_Tls guard(0x3b);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    _1428c6710_Obj* obj = (_1428c6710_Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSNiAlphaPropertyTestRefController_vftable;
    } else {
        obj = 0;
    }
    NiFloatInterpController_CopyMembers(self, obj, arg);
    return obj;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_CreateClone

// @f4 0x1428c67f0
namespace ns_BSNiAlphaPropertyTestRefController_LoadBinary {
void NiFloatInterpController_LoadBinary();

void BSNiAlphaPropertyTestRefController_LoadBinary(void)
{
    NiFloatInterpController_LoadBinary();
    return;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_LoadBinary

// @f4 0x1428c6800
namespace ns_BSNiAlphaPropertyTestRefController_LinkObject {
// src: PC_PDB_2019 0x1428c6800
class NiStream;

class NiFloatInterpController
{
public:
    virtual void SaveBinary(NiStream& arStream);
};

class BSNiAlphaPropertyTestRefController : public NiFloatInterpController
{
public:
    virtual void LinkObject(NiStream& arStream);
};

// src: PC_PDB_2019 0x1428c6800
void BSNiAlphaPropertyTestRefController::LinkObject(NiStream& arStream)
{
    NiFloatInterpController::SaveBinary(arStream);
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_LinkObject

// @f4 0x1428c6810
namespace ns_BSNiAlphaPropertyTestRefController_RegisterStreamables {
void NiFloatInterpController_RegisterStreamables();

void BSNiAlphaPropertyTestRefController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_RegisterStreamables

// @f4 0x1428c6820
namespace ns_BSNiAlphaPropertyTestRefController_SaveBinary {
void NiFloatInterpController_SaveBinary();

void BSNiAlphaPropertyTestRefController_SaveBinary(void)
{
    NiFloatInterpController_SaveBinary();
    return;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_SaveBinary

// @f4 0x1428c6830
namespace ns_BSNiAlphaPropertyTestRefController_IsEqual {
void NiFloatInterpController_IsEqual();

void BSNiAlphaPropertyTestRefController_IsEqual(void)
{
    NiFloatInterpController_IsEqual();
    return;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_IsEqual

// @f4 0x1428c6840
namespace ns_BSNiAlphaPropertyTestRefController_CreateObject {
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* BSNiAlphaPropertyTestRefController_vftable[];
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

// Allocates and initializes a BSNiAlphaPropertyTestRefController instance under TLS tag 0x3b.
// src: reasoned name
void* Create_BSNiAlphaPropertyTestRefController()
{
    AutoTag guard(0x3b);
    CreatedObj* obj = (CreatedObj*)MemoryManager_Allocate(GetMemMgr(), 0x50, 0, false);
    if (obj) {
        NiFloatInterpController_ctor(obj);
        obj->vtbl = BSNiAlphaPropertyTestRefController_vftable;
        return obj;
    }
    return 0;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_CreateObject

// @f4 0x1428c68f0
namespace ns_BSNiAlphaPropertyTestRefController_Update {
extern float NiInterpController_INVALID_TIME;extern float real_437f0000;struct Target{void* field0;void* field8;void* field10;void* field18;void* field20;unsigned short field28;unsigned char value;};struct Interpolator{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual bool Update(float,Target*,float&);virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual bool AlwaysUpdate();};struct Controller{void* vtable;void* field08;unsigned short flags;unsigned short field12;unsigned field14;void* field18;void* field20;void* field28;float time;unsigned field34;Target* target;void* field40;Interpolator* interpolator;bool NiTimeController_DontDoUpdate(float);void BSNiAlphaPropertyTestRefController_Update(float&);};void Controller::BSNiAlphaPropertyTestRefController_Update(float& input){bool b=(flags&0x20)!=0;if((unsigned char)b&1)time=NiInterpController_INVALID_TIME;else if(NiTimeController_DontDoUpdate(input)){if(!interpolator || !interpolator->AlwaysUpdate())return;}if(interpolator){float value;if(interpolator->Update(time,target,value)){if(target){float limit=255.0f;if(value>limit)value=limit;else if(!(value>=0))value=0;target->value=(unsigned char)value;}}}}
}   // namespace ns_BSNiAlphaPropertyTestRefController_Update

// @f4 0x1428c69a0
namespace ns_BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo NiAlphaProperty_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&NiAlphaProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_InterpTargetIsCorrectType

// @f4 0x1428c69f0
namespace ns_BSNiAlphaPropertyTestRefController_GetTargetFloatValue {
// Stand-in for the alpha property read by this controller.  src: RTTI / layout from the access at +0x2a
struct NiAlphaPropertyStub {
    uint8_t unk00[0x2a];
    uint8_t alpha;
};

// BSNiAlphaPropertyTestRefController, virtual function slot 64.  src: RTTI
class BSNiAlphaPropertyTestRefController {
    uint8_t unk00[0x38];
    NiAlphaPropertyStub* alphaProperty;
public:
    void GetTargetFloatValue(float* out);
};

void BSNiAlphaPropertyTestRefController::GetTargetFloatValue(float* out) {
    NiAlphaPropertyStub* prop = alphaProperty;
    if (prop) {
        *out = (float)prop->alpha;
    } else {
        *out = 0.0f;
    }
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_GetTargetFloatValue

// @f4 0x1428c6a20
namespace ns_CreateNS_BSNiAlphaPropertyTestRefController_Create {
void BSNiAlphaPropertyTestRefController_CreateObject();

void CreateNS_BSNiAlphaPropertyTestRefController_Create(void)
{
    BSNiAlphaPropertyTestRefController_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSNiAlphaPropertyTestRefController_Create

// @f4 0x1428c6a30
namespace ns_BSNiAlphaPropertyTestRefController_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void NiFloatInterpController_ctor(ConstructedObject* object);

extern const char BSNiAlphaPropertyTestRefController_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* BSNiAlphaPropertyTestRefController_ctor(ConstructedObject* object)
{
    NiFloatInterpController_ctor(object);
    object->vtable = &BSNiAlphaPropertyTestRefController_vftable;
    return object;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_ctor

// @f4 0x1428c6a60
namespace ns_BSNiAlphaPropertyTestRefController_dtor {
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

void BSNiAlphaPropertyTestRefController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_dtor

// @f4 0x1428c6a90
namespace ns_BSNiAlphaPropertyTestRefController_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void NiTimeController_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSNiAlphaPropertyTestRefController_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[9]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiTimeController_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_scalar_deleting_dtor

// @f4 0x1428c6b00
namespace ns_BSNiAlphaPropertyTestRefController_GetRTTI {
class NiRTTI;
class BSNiAlphaPropertyTestRefController;
extern const NiRTTI BSNiAlphaPropertyTestRefController_ms_RTTI;

// src: RTTI identifies the receiver of BSNiAlphaPropertyTestRefController_GetRTTI_void. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSNiAlphaPropertyTestRefController_GetRTTI(const BSNiAlphaPropertyTestRefController*)
{
    return &BSNiAlphaPropertyTestRefController_ms_RTTI;
}
}   // namespace ns_BSNiAlphaPropertyTestRefController_GetRTTI

// @f4 0x142b4fc20
namespace ns_init_BSNiAlphaPropertyTestRefController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSNiAlphaPropertyTestRefController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSNiAlphaPropertyTestRefController type by name.  src: STRING "BSNiAlphaPropertyTestRefController"
void init_BSNiAlphaPropertyTestRefController_ms_RTTI()
{
    NiRTTI_ctor(&BSNiAlphaPropertyTestRefController_ms_RTTI, "BSNiAlphaPropertyTestRefController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_BSNiAlphaPropertyTestRefController_ms_RTTI
