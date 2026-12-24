// Functions of gamebryo/corelibs/nianimation/BSBlendTreadTransfInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2b5c0
namespace ns_BSBlendTreadTransfInterpolator_LoadBinary {
void NiBlendInterpolator_LoadBinary();

void BSBlendTreadTransfInterpolator_LoadBinary(void)
{
    NiBlendInterpolator_LoadBinary();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_LoadBinary

// @f4 0x141c2b5d0
namespace ns_BSBlendTreadTransfInterpolator_LinkObject {
void NiBlendInterpolator_LinkObject();

void BSBlendTreadTransfInterpolator_LinkObject(void)
{
    NiBlendInterpolator_LinkObject();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_LinkObject

// @f4 0x141c2b5e0
namespace ns_BSBlendTreadTransfInterpolator_RegisterStreamables {
void NiBlendInterpolator_RegisterStreamables();

void BSBlendTreadTransfInterpolator_RegisterStreamables(void)
{
    NiBlendInterpolator_RegisterStreamables();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_RegisterStreamables

// @f4 0x141c2b5f0
namespace ns_BSBlendTreadTransfInterpolator_SaveBinary {
void NiBlendInterpolator_SaveBinary();

void BSBlendTreadTransfInterpolator_SaveBinary(void)
{
    NiBlendInterpolator_SaveBinary();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_SaveBinary

// @f4 0x141c2b600
namespace ns_BSBlendTreadTransfInterpolator_IsEqual {
void NiBlendInterpolator_IsEqual();

void BSBlendTreadTransfInterpolator_IsEqual(void)
{
    NiBlendInterpolator_IsEqual();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_IsEqual

// @f4 0x141c2b7a0
namespace ns_BSBlendTreadTransfInterpolator_CopyMembers {
struct Object
{
    uint8_t unknown000[0x48];
    uint32_t unknown048;
};

void NiBlendInterpolator_CopyMembers(Object* object, Object* source);

void BSBlendTreadTransfInterpolator_CopyMembers(Object* object, Object* source)
{
    NiBlendInterpolator_CopyMembers(object, source);
    source->unknown048 = object->unknown048;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_CopyMembers

// @f4 0x141c2b7d0
namespace ns_BSBlendTreadTransfInterpolator_ctor {
// The constructor of BSBlendTreadTransfInterpolator: builds the base part, sets its own vtable and clears the 32-bit value at +0x48.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x141c2aaa0, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { NiBlendInterpolator_ctor_void(); }
    virtual ~Base();

    void NiBlendInterpolator_ctor_void();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
};

// src: RTTI
class BSBlendTreadTransfInterpolator : public Base {
public:
    BSBlendTreadTransfInterpolator();
    virtual ~BSBlendTreadTransfInterpolator();

    uint32_t value;  // 48
};

BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator() : value(0)
{
}
}   // namespace ns_BSBlendTreadTransfInterpolator_ctor

// @f4 0x141c2b800
namespace ns_BSBlendTreadTransfInterpolator_dtor {
struct Obj {
    void* m_value;
};

extern "C" char BSBlendTreadTransfInterpolator_vftable;
extern "C" void NiBlendInterpolator_dtor(Obj*);
void BSBlendTreadTransfInterpolator_dtor(Obj* self) { self->m_value = &BSBlendTreadTransfInterpolator_vftable; NiBlendInterpolator_dtor(self); }
}   // namespace ns_BSBlendTreadTransfInterpolator_dtor

// @f4 0x141c2b820
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiQuatTransform {
class NiObjectNET;
struct NiQuatTransform;

// src: RTTI (.?AVBSBlendTreadTransfInterpolator@@, a NiBlendInterpolator); fields from this function, names from the modding community (Gamebryo)
struct BSBlendTreadTransfInterpolatorUpdateView {
    void* vtable;
    void* unk08;
    float lastTime;          // 10
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t interpCount;     // 1A
};

bool BSBlendTreadTransfInterpolator_StoreSingleValue(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // StoreSingleValue
void NiBlendInterpolator_ComputeNormalizedWeights(BSBlendTreadTransfInterpolatorUpdateView* interpolator);                                                  // NiBlendInterpolator::ComputeNormalizedWeights
bool BSBlendTreadTransfInterpolator_BlendValues(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value);  // BlendValues

// src: modding community (NiInterpolator::Update, slot 40, overridden by BSBlendTreadTransfInterpolator) and RTTI. One interpolator
// stores its value directly; several are weighted and blended; the time is remembered either way.
bool Update(BSBlendTreadTransfInterpolatorUpdateView* interpolator, float time, NiObjectNET* target, NiQuatTransform& value)
{
    bool result = false;
    if (interpolator->interpCount == 1) {
        result = BSBlendTreadTransfInterpolator_StoreSingleValue(interpolator, time, target, value);
    } else if (interpolator->interpCount > 0) {
        NiBlendInterpolator_ComputeNormalizedWeights(interpolator);
        result = BSBlendTreadTransfInterpolator_BlendValues(interpolator, time, target, value);
    }
    interpolator->lastTime = time;
    return result;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c2b8a0
namespace ns_BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType {
// BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType: calls virtual function 51 of the given object (this object is not used).
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();  // 198
};

struct Object {
    uint64_t unk00;  // 00

    void BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(Inner* a_object);
};

void Object::BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType(Inner* a_object)
{
    a_object->Unk33();
}
}   // namespace ns_BSBlendTreadTransfInterpolator_InterpolatorIsCorrectType

// @f4 0x141c2bbe0
namespace ns_CreateNS_BSBlendTreadTransfInterpolator_Create {
// Same code as 0x14019c020 (matched). Original name unknown.
void BSBlendTreadTransfInterpolator_CreateObject();

void CreateNS_BSBlendTreadTransfInterpolator_Create(void)
{
    BSBlendTreadTransfInterpolator_CreateObject();
    return;
}
}   // namespace ns_CreateNS_BSBlendTreadTransfInterpolator_Create

// @f4 0x141c2bbf0
namespace ns_BSBlendTreadTransfInterpolator_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiBlendInterpolator_dtor(void* object);

// src: RTTI (BSBlendTreadTransfInterpolator, vtable slot 0 is its scalar deleting destructor)
class BSBlendTreadTransfInterpolator
{
public:
	virtual ~BSBlendTreadTransfInterpolator() { NiBlendInterpolator_dtor(this); }

	void* BSBlendTreadTransfInterpolator_scalar_deleting_dtor(unsigned int flags);
};

void* BSBlendTreadTransfInterpolator::BSBlendTreadTransfInterpolator_scalar_deleting_dtor(unsigned int flags)
{
	this->BSBlendTreadTransfInterpolator::~BSBlendTreadTransfInterpolator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_scalar_deleting_dtor

// @f4 0x141c2bc50
namespace ns_BSBlendTreadTransfInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSBlendTreadTransfInterpolator_ms_RTTI;

class BSBlendTreadTransfInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSBlendTreadTransfInterpolator::GetRTTI() const
{
    return &BSBlendTreadTransfInterpolator_ms_RTTI;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_GetRTTI

// @f4 0x141c2bc60
namespace ns_BSTreadTransfInterpolator_QDiffLerp {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020;
    float value;
};

// src: reasoned - float accessor at offset 0x28
float BSTreadTransfInterpolator_QDiffLerp(Self* self)
{
    return self->value;
}
}   // namespace ns_BSTreadTransfInterpolator_QDiffLerp

// @f4 0x141c2bc70
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_float {
void NiInterpolator_Update_float_NiObjectNET_float();

void BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_float(void)
{
    NiInterpolator_Update_float_NiObjectNET_float();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c2bc80
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiColorA {
void NiInterpolator_Update_float_NiObjectNET_NiColorA();

void BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiColorA(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiColorA();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c2bc90
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiPoint3 {
void NiInterpolator_Update_float_NiObjectNET_NiPoint3();

void BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiPoint3(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiPoint3();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c2bca0
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiQuaternion {
void NiInterpolator_Update_float_NiObjectNET_NiQuaternion();

void BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiQuaternion(void)
{
    NiInterpolator_Update_float_NiObjectNET_NiQuaternion();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c2bcb0
namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_bool {
void NiInterpolator_Update_float_NiObjectNET_bool();

void BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_bool(void)
{
    NiInterpolator_Update_float_NiObjectNET_bool();
    return;
}
}   // namespace ns_BSBlendTreadTransfInterpolator_Update_float_NiObjectNET_bool

// @f4 0x142af1040
namespace ns_init_BSBlendTreadTransfInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSBlendTreadTransfInterpolator_ms_RTTI;
extern TypeInfo NiBlendInterpolator_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSBlendTreadTransfInterpolator type by name.  src: STRING "BSBlendTreadTransfInterpolator"
void init_BSBlendTreadTransfInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&BSBlendTreadTransfInterpolator_ms_RTTI, "BSBlendTreadTransfInterpolator", &NiBlendInterpolator_ms_RTTI);
}
}   // namespace ns_init_BSBlendTreadTransfInterpolator_ms_RTTI
