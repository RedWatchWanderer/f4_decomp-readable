// Functions of bsshader/BSEffectShaderPropertyFloatController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <math.h>
#include <stdint.h>

// @f4 0x1428c5b20
namespace ns_BSEffectShaderPropertyFloatController_CreateClone {
extern __declspec(thread) uint32_t etMemContextS;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
extern void* MemoryManager_Allocate(void* pool, size_t size, uint32_t alignment, bool aligned) throw();
extern void MemoryManager_Deallocate(void* pool, void* block, int flags) throw();
extern const void* const BSEffectShaderPropertyFloatController_vftable[];

// Sets the thread's current memory context for the lifetime of the scope.
struct ScopedMemoryContext {
    ScopedMemoryContext(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() { etMemContextS = saved; }
    uint32_t saved;
};

class BSEffectShaderPropertyFloatController;
extern void NiFloatInterpController_ctor(BSEffectShaderPropertyFloatController* controller) throw();
extern void NiFloatInterpController_CopyMembers(BSEffectShaderPropertyFloatController* source, BSEffectShaderPropertyFloatController* clone, void* cloning) throw();

// src: RTTI (class key)
class BSEffectShaderPropertyFloatController {
public:
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, block, 0);
    }
    BSEffectShaderPropertyFloatController()
    {
        NiFloatInterpController_ctor(this);
        controlledVariable = 0;
        vtable = BSEffectShaderPropertyFloatController_vftable;
    }
    BSEffectShaderPropertyFloatController* CreateClone(void* cloning);

    const void* const* vtable;
    char baseData[0x48];
    uint32_t controlledVariable;
    uint32_t pad54;
};

// src: RTTI (vtable slot of BSEffectShaderPropertyFloatController, NiObject clone)
BSEffectShaderPropertyFloatController* BSEffectShaderPropertyFloatController::CreateClone(void* cloning)
{
    ScopedMemoryContext context(0x3b);
    BSEffectShaderPropertyFloatController* clone = new BSEffectShaderPropertyFloatController;
    NiFloatInterpController_CopyMembers(this, clone, cloning);
    clone->controlledVariable = controlledVariable;
    return clone;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_CreateClone

// @f4 0x1428c5c00
namespace ns_BSEffectShaderPropertyFloatController_CopyMembers {
extern "C" {
    void NiFloatInterpController_CopyMembers(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint32_t unk_field_50;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk_field_17;
    uint64_t unk_field_18;
    uint64_t unk_field_19;
    uint64_t unk_field_20;
    uint64_t unk_field_21;
    uint64_t unk_field_22;
    uint64_t unk_field_23;
    uint64_t unk_field_24;
    uint64_t unk_field_25;
    uint64_t unk_field_26;
    uint64_t unk_field_27;
    uint64_t unk_field_28;
    uint64_t unk_field_29;
    uint64_t unk_field_30;
    uint64_t unk_field_31;
    uint64_t unk_field_32;
    uint64_t unk_field_33;
    uint64_t unk_field_34;
    uint64_t unk_field_35;
    uint64_t unk_field_36;
    uint64_t unk_field_37;
    uint64_t unk_field_38;
    uint64_t unk_field_39;
    uint64_t unk_field_40;
    uint64_t unk_field_41;
    uint64_t unk_field_42;
};

void BSEffectShaderPropertyFloatController_CopyMembers(TargetObject* self, TargetObject* target) {
    NiFloatInterpController_CopyMembers(self);
    target->unk_field_50 = self->unk_field_50;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_CopyMembers

// @f4 0x1428c5c30
namespace ns_BSEffectShaderPropertyFloatController_LoadBinary {
// A byte stream.  src: reasoned name
struct Stream {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual uint64_t Read(void* buffer, uint32_t size) = 0;  // vtable +0x28
    uint64_t position;
};

// The file's stream sits at +0x398.  src: reasoned name
struct File {
    char unknown000[0x398];
    Stream* stream;
};

// A record with a 4-byte field at +0x50.  src: reasoned name
struct Record {
    char unknown000[0x50];
    uint32_t value;

    void BSEffectShaderPropertyFloatController_LoadBinary(File* file);
};

void NiFloatInterpController_LoadBinary(Record* record, File* file);

// Reads the field from the file after the shared setup.
void Record::BSEffectShaderPropertyFloatController_LoadBinary(File* file)
{
    NiFloatInterpController_LoadBinary(this, file);
    Stream* s = file->stream;
    s->position += s->Read(&value, 4);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_LoadBinary

// @f4 0x1428c5c80
namespace ns_BSEffectShaderPropertyFloatController_LinkObject {
struct BSEffectShaderPropertyFloatController;
struct NiStream;

extern __declspec(thread) unsigned int etMemContextS;
void NiFloatInterpController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream* stream) throw();

void BSEffectShaderPropertyFloatController_LinkObject(BSEffectShaderPropertyFloatController* controller, NiStream* stream) {
    const unsigned int kShaderControllerContext = 0x1C;
    const unsigned int previousContext = etMemContextS;
    etMemContextS = kShaderControllerContext;
    NiFloatInterpController_LinkObject(controller, stream);
    etMemContextS = previousContext;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_LinkObject

// @f4 0x1428c5cd0
namespace ns_BSEffectShaderPropertyFloatController_RegisterStreamables {
void NiFloatInterpController_RegisterStreamables();

void BSEffectShaderPropertyFloatController_RegisterStreamables(void)
{
    NiFloatInterpController_RegisterStreamables();
    return;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_RegisterStreamables

// @f4 0x1428c5ce0
namespace ns_BSEffectShaderPropertyFloatController_SaveBinary {
class BinaryStream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual size_t Write(const void* data, uint32_t size);

    size_t position;                // 0x08
};

struct Stream
{
    char pad000[0x3a0];
    BinaryStream* binary; // 0x3a0
};

class Controller_NiFloatInterpController_SaveBinary
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void BSEffectShaderPropertyFloatController_SaveBinary(Stream* stream);

    void NiFloatInterpController_SaveBinary(Stream* stream);

    char pad08[0x50 - 0x8];
    float value;                    // 0x50
};

void Controller_NiFloatInterpController_SaveBinary::BSEffectShaderPropertyFloatController_SaveBinary(Stream* stream)
{
    NiFloatInterpController_SaveBinary(stream);
    BinaryStream* out = stream->binary;
    out->position += out->Write(&value, 4);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_SaveBinary

// @f4 0x1428c5d30
namespace ns_BSEffectShaderPropertyFloatController_IsEqual {
class NiObject;
class BSEffectShaderPropertyFloatController;

extern bool NiFloatInterpController_IsEqual(BSEffectShaderPropertyFloatController* self, NiObject* pkObject);

class BSEffectShaderPropertyFloatController {
public:
    virtual bool IsEqual(NiObject* pkObject);
};

// src: PC_PDB_2019 0x1428c5d30
bool BSEffectShaderPropertyFloatController::IsEqual(NiObject* pkObject) {
    return NiFloatInterpController_IsEqual(this, pkObject);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_IsEqual

// @f4 0x1428c5e00
namespace ns_BSEffectShaderPropertyFloatController_ctor {
// The constructor of BSEffectShaderPropertyFloatController: builds the base part, sets its own vtable and clears the 32-bit value at +0x50.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c565e0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiFloatInterpController_ctor(); }
    virtual ~Base();

    void NiFloatInterpController_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
};

// src: RTTI
class BSEffectShaderPropertyFloatController : public Base {
public:
    BSEffectShaderPropertyFloatController();
    virtual ~BSEffectShaderPropertyFloatController();

    uint32_t value;  // 50
};

BSEffectShaderPropertyFloatController::BSEffectShaderPropertyFloatController() : value(0)
{
}
}   // namespace ns_BSEffectShaderPropertyFloatController_ctor

// @f4 0x1428c5e30
namespace ns_BSEffectShaderPropertyFloatController_Update {
// src: RTTI (BSEffectShaderPropertyFloatController, virtual slot 42 = Update).
// Samples the float interpolator and writes the value into the effect shader
// material's float slot picked by the controlled variable.

struct NiInterpolator;
struct BSEffectShaderProperty;

struct NiInterpolatorVtbl
{
    void* slots0[44];
    bool (*Update)(NiInterpolator* self, float time, BSEffectShaderProperty* target, float* value); // +0x160
    void* slots45[12];
    bool (*AlwaysUpdate)(NiInterpolator* self); // +0x1c8
};

struct NiInterpolator
{
    NiInterpolatorVtbl* vtbl;
};

struct BSEffectShaderPropertyVtbl
{
    void* slots0[50];
    void (*SetAlpha)(BSEffectShaderProperty* self, float value); // +0x190
};

struct BSEffectShaderMaterial
{
    float values[1];    // float fields, indexed by dword
};

struct BSEffectShaderProperty
{
    BSEffectShaderPropertyVtbl* vtbl;
    uint8_t pad8[0x50];
    BSEffectShaderMaterial* material;   // +0x58
};

struct NiUpdateData
{
    float time;
};

struct BSEffectShaderPropertyFloatController
{
    void* vtbl;
    uint8_t pad8[8];
    uint16_t flags;             // +0x10
    uint8_t pad12[0x1e];
    float scaledTime;           // +0x30
    uint8_t pad34[4];
    BSEffectShaderProperty* target; // +0x38
    uint8_t pad40[8];
    NiInterpolator* interp;     // +0x48
    uint32_t variable;          // +0x50

    void Update(NiUpdateData& data);
};

extern float NiInterpController_INVALID_TIME;
extern uint32_t BSShaderManager_St_uiTextureTransformCurrentBuffer;
extern uint32_t BSShaderManager_St_uiTextureTransformFlipMode;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
bool NiTimeController_DontDoUpdate(BSEffectShaderPropertyFloatController* self, float time);

void BSEffectShaderPropertyFloatController::Update(NiUpdateData& data)
{
    if ((bool)((flags >> 5) & 1))
    {
        scaledTime = NiInterpController_INVALID_TIME;
    }
    else if (NiTimeController_DontDoUpdate(this, data.time))
    {
        if (!interp || !interp->vtbl->AlwaysUpdate(interp))
            return;
    }
    float value;
    if (interp && interp->vtbl->Update(interp, scaledTime, target, &value))
    {
        uint32_t var = variable;
        if (var == 5)
        {
            target->vtbl->SetAlpha(target, value);
        }
        else
        {
            float v = value;
            size_t slot;
            if (var >= 6)
            {
                slot = (size_t)BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var] + (size_t)((BSShaderManager_St_uiTextureTransformFlipMode ^ BSShaderManager_St_uiTextureTransformCurrentBuffer) * 2);
            }
            else
            {
                if (var == 1 || var == 2)
                    v = cosf(v * 0.017453292f);
                slot = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[var];
            }
            target->material->values[slot] = v;
        }
    }
}
}   // namespace ns_BSEffectShaderPropertyFloatController_Update

// @f4 0x1428c5f40
namespace ns_BSEffectShaderPropertyFloatController_InitSDM {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_1;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_2;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_3;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_4;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_5;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_6;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_7;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_8;
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_9;

void BSEffectShaderPropertyFloatController_InitSDM()
{
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA = 33;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_1 = 14;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_2 = 15;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_3 = 16;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_4 = 17;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_5 = 0x3fffffff;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_6 = 3;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_7 = 7;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_8 = 4;
    BSEffectShaderPropertyFloatController_uiFloatOffsetTableA_9 = 8;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_InitSDM

// @f4 0x1428c5fb0
namespace ns_BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType {
struct TypeInfo { const char* name; TypeInfo* parent; };
extern TypeInfo BSEffectShaderProperty_ms_RTTI;
struct Object { virtual void slot0(); virtual void slot1(); virtual TypeInfo* getType(); };
struct Controller { bool BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(Object* object) const; };
// Checks the object's runtime type and its ancestors.
bool Controller::BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType(Object* object) const {
 if(object) {
  TypeInfo* type=object->getType();
  if(type) { do { if(type==&BSEffectShaderProperty_ms_RTTI) return true; type=type->parent; } while(type); }
 }
 return false;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_InterpTargetIsCorrectType

// @f4 0x1428c6000
namespace ns_BSEffectShaderPropertyFloatController_GetTargetFloatValue {
extern unsigned char BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];

uint32_t BSEffectShaderPropertyFloatController_GetTargetFloatValue(uint64_t self, uint64_t fValue)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x50);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(reinterpret_cast<uintptr_t>(BSEffectShaderPropertyFloatController_uiFloatOffsetTableA) + (static_cast<uint64_t>(value1) * 4));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x38);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + 0x58);
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(value4 + (static_cast<uint64_t>(value2) * 4));
    *reinterpret_cast<uint32_t*>(fValue) = value5;
    return value5;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_GetTargetFloatValue

// @f4 0x1428c6030
namespace ns_CreateNS_BSEffectShaderPropertyFloatController_Create {
// src: PC_PDB_2019 0x1428c6030
class NiObject;

class BSEffectShaderPropertyFloatController
{
public:
    static NiObject* CreateObject();
};

namespace CreateNS_BSEffectShaderPropertyFloatController
{
    // src: PC_PDB_2019 0x1428c6030
    NiObject* Create()
    {
        return BSEffectShaderPropertyFloatController::CreateObject();
    }
}
}   // namespace ns_CreateNS_BSEffectShaderPropertyFloatController_Create

// @f4 0x1428c6040
namespace ns_BSEffectShaderPropertyFloatController_dtor {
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

void BSEffectShaderPropertyFloatController_dtor(Container* container)
{
	RefCounted* ptr = container->refCountedPtr;
	if ( ptr )
	{
		ptr->DecRef();
	}
	NiTimeController_dtor(container);
}
}   // namespace ns_BSEffectShaderPropertyFloatController_dtor

// @f4 0x1428c6070
namespace ns_BSEffectShaderPropertyFloatController_scalar_deleting_dtor {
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

void* BSEffectShaderPropertyFloatController_scalar_deleting_dtor(void** self, uint32_t flags) {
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
}   // namespace ns_BSEffectShaderPropertyFloatController_scalar_deleting_dtor

// @f4 0x1428c60e0
namespace ns_BSEffectShaderPropertyFloatController_GetCtlrID {
extern void* BSEffectShaderPropertyFloatController_GetCtlrID_pID2Str[];
struct Object {
    char pad00[0x50];
    uint32_t kind;  // 50
};

// Looks up the object's kind (+0x50) in the table at 0x1438cb230.
void* BSEffectShaderPropertyFloatController_GetCtlrID(Object* object)
{
    return BSEffectShaderPropertyFloatController_GetCtlrID_pID2Str[object->kind];
}
}   // namespace ns_BSEffectShaderPropertyFloatController_GetCtlrID

// @f4 0x1428c60f0
namespace ns_BSEffectShaderPropertyFloatController_GetRTTI {
class NiRTTI;
class BSEffectShaderPropertyFloatController;
extern const NiRTTI BSEffectShaderPropertyFloatController_ms_RTTI;

// src: RTTI identifies the receiver of BSEffectShaderPropertyFloatController_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* BSEffectShaderPropertyFloatController_GetRTTI(const BSEffectShaderPropertyFloatController*)
{
    return &BSEffectShaderPropertyFloatController_ms_RTTI;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_GetRTTI

// @f4 0x1428c6100
namespace ns_BSEffectShaderPropertyFloatController_QTarget {
extern uint32_t BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[];
struct Inner {
    char pad00[0x58];
    uint32_t* base;  // 58
};
struct Object {
    char pad00[0x38];
    Inner* inner;  // 38
    char pad40[0x10];
    uint32_t kind;           // 50
};

// The inner object's 32-bit element the table at 0x1467332a0 gives for the kind.
uint32_t* BSEffectShaderPropertyFloatController_QTarget(Object* object)
{
    uint32_t index = BSEffectShaderPropertyFloatController_uiFloatOffsetTableA[object->kind];
    return &object->inner->base[index];
}
}   // namespace ns_BSEffectShaderPropertyFloatController_QTarget

// @f4 0x1428c6120
namespace ns_BSEffectShaderPropertyFloatController_QType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

int BSEffectShaderPropertyFloatController_QType(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_QType

// @f4 0x1428c6130
namespace ns_BSEffectShaderPropertyFloatController_SetType {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int unk50;
};

void BSEffectShaderPropertyFloatController_SetType(UnkObject* self, int value) {
    self->unk50 = value;
}
}   // namespace ns_BSEffectShaderPropertyFloatController_SetType

// @f4 0x142b4fbe0
namespace ns_init_BSEffectShaderPropertyFloatController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSEffectShaderPropertyFloatController_ms_RTTI;
extern TypeInfo NiFloatInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSEffectShaderPropertyFloatController type by name.  src: STRING "BSEffectShaderPropertyFloatController"
void init_BSEffectShaderPropertyFloatController_ms_RTTI()
{
    NiRTTI_ctor(&BSEffectShaderPropertyFloatController_ms_RTTI, "BSEffectShaderPropertyFloatController", &NiFloatInterpController_ms_RTTI);
}
}   // namespace ns_init_BSEffectShaderPropertyFloatController_ms_RTTI
