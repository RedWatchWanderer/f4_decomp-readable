// Functions of gamebryo/corelibs/nianimation/NiInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141c2bcc0
namespace ns_NiInterpolator_CopyMembers {
void NiObject_CopyMembers();

void NiInterpolator_CopyMembers(void)
{
    NiObject_CopyMembers();
    return;
}
}   // namespace ns_NiInterpolator_CopyMembers

// @f4 0x141c2bcd0
namespace ns_NiInterpolator_LoadBinary {
void NiObject_LoadBinary();

void NiInterpolator_LoadBinary(void)
{
    NiObject_LoadBinary();
    return;
}
}   // namespace ns_NiInterpolator_LoadBinary

// @f4 0x141c2bce0
namespace ns_NiInterpolator_LinkObject {
void NiObject_LinkObject();

void NiInterpolator_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace ns_NiInterpolator_LinkObject

// @f4 0x141c2bcf0
namespace ns_NiInterpolator_RegisterStreamables {
void NiObject_RegisterStreamables();

void NiInterpolator_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace ns_NiInterpolator_RegisterStreamables

// @f4 0x141c2bd00
namespace ns_NiInterpolator_SaveBinary {
void NiObject_SaveBinary();

void NiInterpolator_SaveBinary(void)
{
    NiObject_SaveBinary();
    return;
}
}   // namespace ns_NiInterpolator_SaveBinary

// @f4 0x141c2bd10
namespace ns_NiInterpolator_IsEqual {
void NiObject_IsEqual();

void NiInterpolator_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_NiInterpolator_IsEqual

// @f4 0x141c2bd20
namespace ns_NiInterpolator_dtor {
struct Obj {
    void* m_vt;
};
extern "C" char NiRefObject_vftable;
extern "C" long NiRefObject_ms_uiObjects;
extern "C" long __cdecl _InterlockedDecrement(long volatile*);
void NiInterpolator_dtor(Obj* self) { self->m_vt = &NiRefObject_vftable; _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
}   // namespace ns_NiInterpolator_dtor

// @f4 0x141c2bd40
namespace ns_NiInterpolator_Update_float_NiObjectNET_bool {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_bool(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_bool

// @f4 0x141c2bd50
namespace ns_NiInterpolator_Update_float_NiObjectNET_float {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_float(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_float

// @f4 0x141c2bd60
namespace ns_NiInterpolator_Update_float_NiObjectNET_NiQuaternion {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_NiQuaternion(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_NiQuaternion

// @f4 0x141c2bd70
namespace ns_NiInterpolator_Update_float_NiObjectNET_NiPoint3 {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_NiPoint3(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_NiPoint3

// @f4 0x141c2bd80
namespace ns_NiInterpolator_Update_float_NiObjectNET_NiColorA {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_NiColorA(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_NiColorA

// @f4 0x141c2bd90
namespace ns_NiInterpolator_Update_float_NiObjectNET_NiQuatTransform {
class NiBlendInterpolator;

bool NiInterpolator_Update_float_NiObjectNET_NiQuatTransform(const NiBlendInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_Update_float_NiObjectNET_NiQuatTransform

// @f4 0x141c2bda0
namespace ns_NiInterpolator_IsBoolValueSupported {
class NiFloatInterpolator;

bool NiInterpolator_IsBoolValueSupported(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsBoolValueSupported

// @f4 0x141c2bdb0
namespace ns_NiInterpolator_IsFloatValueSupported {
class NiColorInterpolator;

bool NiInterpolator_IsFloatValueSupported(const NiColorInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsFloatValueSupported

// @f4 0x141c2bdc0
namespace ns_NiInterpolator_IsQuaternionValueSupported {
class NiFloatInterpolator;

bool NiInterpolator_IsQuaternionValueSupported(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsQuaternionValueSupported

// @f4 0x141c2bdd0
namespace ns_NiInterpolator_IsPoint3ValueSupported {
class NiFloatInterpolator;

bool NiInterpolator_IsPoint3ValueSupported(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsPoint3ValueSupported

// @f4 0x141c2bde0
namespace ns_NiInterpolator_IsColorAValueSupported {
class NiFloatInterpolator;

bool NiInterpolator_IsColorAValueSupported(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsColorAValueSupported

// @f4 0x141c2bdf0
namespace ns_NiInterpolator_IsTransformValueSupported {
class NiFloatInterpolator;

bool NiInterpolator_IsTransformValueSupported(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_IsTransformValueSupported

// @f4 0x141c2be00
namespace ns_NiInterpolator_Collapse {
class NiPathInterpolator;

void NiInterpolator_Collapse(NiPathInterpolator*)
{
}
}   // namespace ns_NiInterpolator_Collapse

// @f4 0x141c2be70
namespace ns_NiInterpolator_GuaranteeTimeRange {
class NiInterpolator;

void NiInterpolator_GuaranteeTimeRange(NiInterpolator*)
{
}
}   // namespace ns_NiInterpolator_GuaranteeTimeRange

// @f4 0x141c2be80
namespace ns_NiInterpolator_GetSequenceInterpolator {
// The interpolator for a sequence: a clone of this one, with the clone's virtual at +0x1C0 run on it.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;

// Gamebryo's base object: its virtual slots 00-27 after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual uint32_t GetBlockAllocationSize() const;
    virtual NiObjectGroup* GetGroup() const;
    virtual void SetGroup(NiObjectGroup* group);
    virtual NiControllerManager* IsNiControllerManager();

    NiObject* Clone();   // a clone of this object

    uint32_t refCount;   // 008
};

// src: RTTI (NiInterpolator); slots after NiObject's by their vtable offset
class NiInterpolator : public NiObject
{
public:
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual NiInterpolator* GetSequenceInterpolator(float start, float end);
    virtual void unknown1B8();
    virtual void unknown1C0();
};

NiInterpolator* NiInterpolator::GetSequenceInterpolator(float start, float end)
{
    NiInterpolator* clone = static_cast<NiInterpolator*>(Clone());
    clone->unknown1C0();
    return clone;
}
}   // namespace ns_NiInterpolator_GetSequenceInterpolator

// @f4 0x141c2beb0
namespace ns_NiInterpolator_ResolveDependencies {
class NiFloatInterpolator;

bool NiInterpolator_ResolveDependencies(const NiFloatInterpolator*)
{
    return true;
}
}   // namespace ns_NiInterpolator_ResolveDependencies

// @f4 0x141c2bec0
namespace ns_NiInterpolator_SetUpDependencies {
class NiFloatInterpolator;

bool NiInterpolator_SetUpDependencies(const NiFloatInterpolator*)
{
    return true;
}
}   // namespace ns_NiInterpolator_SetUpDependencies

// @f4 0x141c2bed0
namespace ns_NiInterpolator_AlwaysUpdate {
class NiFloatInterpolator;

bool NiInterpolator_AlwaysUpdate(const NiFloatInterpolator*)
{
    return false;
}
}   // namespace ns_NiInterpolator_AlwaysUpdate

// @f4 0x141c2bee0
namespace ns_NiInterpolator_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned int uiValue;
};
extern void* NiInterpolator_vftable[];
void NiObject_ctor(Object* apThis);

Object* NiInterpolator_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = NiInterpolator_vftable;
	apThis->uiValue = 0xff7fffff;
	return apThis;
}
}   // namespace ns_NiInterpolator_ctor

// @f4 0x141c2bf10
namespace ns_NiInterpolator_scalar_deleting_dtor {
// NiInterpolator_scalar_deleting_dtor: NiInterpolator, virtual function slot 0 (deleting destructor): the
// NiRefObject teardown (drops the global object count), then returns the object to the
// small-block pool when bit 0 of a_flags asks for it.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;
extern long NiRefObject_ms_uiObjects;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class NiRefObject
{
public:
    virtual ~NiRefObject() {}

    NiRefObject* NiInterpolator_scalar_deleting_dtor(unsigned int a_flags);
};

NiRefObject* NiRefObject::NiInterpolator_scalar_deleting_dtor(unsigned int a_flags)
{
    this->NiRefObject::~NiRefObject();
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_NiInterpolator_scalar_deleting_dtor

// @f4 0x141c2bf70
namespace ns_NiInterpolator_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiInterpolator_ms_RTTI;

class NiInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiInterpolator::GetRTTI() const
{
    return &NiInterpolator_ms_RTTI;
}
}   // namespace ns_NiInterpolator_GetRTTI

// @f4 0x142af10b0
namespace ns_init_NiInterpolator_INVALID_QUATERNION {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" float real_ff7fffff;
extern "C" unsigned char NiInterpolator_INVALID_QUATERNION[];

extern "C" void NiQuaternion_ctor(void* object, float first, float second, float third, float fourth);

void init_NiInterpolator_INVALID_QUATERNION()
{
    float value = real_ff7fffff;
    NiQuaternion_ctor(NiInterpolator_INVALID_QUATERNION, value, value, value, value);
}
}   // namespace ns_init_NiInterpolator_INVALID_QUATERNION

// @f4 0x142af10e0
namespace ns_init_NiInterpolator_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiInterpolator_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiInterpolator type by name.  src: STRING "NiInterpolator"
void init_NiInterpolator_ms_RTTI()
{
    NiRTTI_ctor(&NiInterpolator_ms_RTTI, "NiInterpolator", &NiObject_ms_RTTI);
}
}   // namespace ns_init_NiInterpolator_ms_RTTI
