// Functions of gamebryo/corelibs/nianimation/NiSingleInterpController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiRefObject.h"

// @f4 0x141c1f7e0
namespace ns_NiSingleInterpController_CopyMembers {
uint64_t NiInterpController_CopyMembers();
uint64_t NiObject_CreateSharedClone(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c1f7e0_52 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t NiSingleInterpController_CopyMembers(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = NiInterpController_CopyMembers();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x48);
    if (!(value291 == 0)) {
        const uint64_t callResult411 = NiObject_CreateSharedClone(value291, arg3);
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
        if (!(value461 == callResult411)) {
            if (!(callResult411 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult411)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x48) = callResult411;
            if (!(value461 == 0)) {
                const uint32_t atomicValue731 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value461)->value));
                if (!(atomicValue731 != 0)) {
                    const uint64_t value791 = *reinterpret_cast<const uint64_t*>(value461);
                    const uint64_t callResult821 = reinterpret_cast<DispatchInterface141c1f7e0_52*>(value461)->Invoke();
                    return callResult821;
                } else {
                    return callResult411;
                }
            } else {
                return callResult411;
            }
        } else {
            return callResult411;
        }
    } else {
        return callResult241;
    }
}
}   // namespace ns_NiSingleInterpController_CopyMembers

// @f4 0x141c1f850
namespace ns_NiSingleInterpController_LoadBinary {
// Reads a single-interpolator controller: its base class's data, then the link to its interpolator.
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

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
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

    // NiRefObject's reference count (src: CommonLibF4 NiRefObject.h).
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;
    unsigned char unknown00C[0x4];
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h).
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

class NiStream
{
public:
    NiObject* NiStream_ResolveLinkID();   // the next linked object of the stream being loaded
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiObject
{
public:
    void NiInterpController_LoadBinary(NiStream& stream);   // NiInterpController::LoadBinary, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_LoadBinary(NiStream& stream);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;
};

void NiSingleInterpController::NiSingleInterpController_LoadBinary(NiStream& stream)
{
    NiInterpController::NiInterpController_LoadBinary(stream);
    interpolator = static_cast<NiInterpolator*>(stream.NiStream_ResolveLinkID());
}
}   // namespace ns_NiSingleInterpController_LoadBinary

// @f4 0x141c1f8b0
namespace ns_NiSingleInterpController_LinkObject {
void NiInterpController_LinkObject();

void NiSingleInterpController_LinkObject(void)
{
    NiInterpController_LinkObject();
    return;
}
}   // namespace ns_NiSingleInterpController_LinkObject

// @f4 0x141c1f8c0
namespace ns_NiSingleInterpController_RegisterStreamables {
struct SceneObject;
struct UpdateContext;

typedef void (*UpdateCallback)(SceneObject* object, UpdateContext* context);

struct SceneDispatch
{
    void (*objectOperations[29])();
    UpdateCallback update;
};

struct SceneObject
{
    const SceneDispatch* dispatch;
    uint8_t objectState[0x40];
    SceneObject* attachedObject;
};

bool NiInterpController_RegisterStreamables(SceneObject* object, UpdateContext* context);

bool NiSingleInterpController_RegisterStreamables(SceneObject* object, UpdateContext* context)
{
    const bool updated = NiInterpController_RegisterStreamables(object, context);
    if (!updated)
    {
        return updated;
    }
    SceneObject* attached = object->attachedObject;
    if (attached)
    {
        attached->dispatch->update(attached, context);
    }
    return true;
}
}   // namespace ns_NiSingleInterpController_RegisterStreamables

// @f4 0x141c1f910
namespace ns_NiSingleInterpController_SaveBinary {
class NiStream_141c1f910
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual bool Process(void* object);   // 0x58
};

// src: RTTI (NiSingleInterpController, virtual slot 30)
class NiSingleInterpController
{
public:
    char pad00[0x48];
    void* interpolator;   // 0x48

    bool NiSingleInterpController_SaveBinary(NiStream_141c1f910* stream);
};

void NiInterpController_SaveBinary(NiSingleInterpController* controller, NiStream_141c1f910* stream);

// Runs the base step for the stream, then hands the interpolator to the stream.
bool NiSingleInterpController::NiSingleInterpController_SaveBinary(NiStream_141c1f910* stream)
{
    NiInterpController_SaveBinary(this, stream);
    return stream->Process(interpolator);
}
}   // namespace ns_NiSingleInterpController_SaveBinary

// @f4 0x141c1f950
namespace ns_NiSingleInterpController_IsEqual {
// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

bool NiInterpController_IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other);  // the base IsEqual

// src: modding community (NiObject::IsEqual, slot 31, overridden by NiSingleInterpController) and RTTI. Equal when the base is equal and
// both hold an equal interpolator, or neither holds one.
bool IsEqual(NiSingleInterpController* controller, NiSingleInterpController* other)
{
    if (!NiInterpController_IsEqual(controller, other)) {
        return false;
    }
    if ((controller->interpolator && !other->interpolator) || (!controller->interpolator && other->interpolator)) {
        return false;
    }
    if (controller->interpolator && !controller->interpolator->IsEqual(other->interpolator)) {
        return false;
    }
    return true;
}
}   // namespace ns_NiSingleInterpController_IsEqual

// @f4 0x141c1f9c0
namespace ns_NiSingleInterpController_GetInterpolatorCount {
// NiSingleInterpController virtual slot 50: reports a fixed affirmative result.
int NiSingleInterpController_GetInterpolatorCount()
{
    return 1;
}
}   // namespace ns_NiSingleInterpController_GetInterpolatorCount

// @f4 0x141c1f9d0
namespace ns_NiSingleInterpController_GetInterpolatorID {
// NiSingleInterpController virtual slot 51 (src: RTTI): default stub returning zero.
int NiSingleInterpController_GetInterpolatorID()
{
    return 0;
}
}   // namespace ns_NiSingleInterpController_GetInterpolatorID

// @f4 0x141c1f9e0
namespace ns_NiSingleInterpController_GetInterpolatorIndex {
// src: RTTI — virtual slot 52 of NiSingleInterpController: returns 0.
int NiSingleInterpController_GetInterpolatorIndex(void) { return 0; }
}   // namespace ns_NiSingleInterpController_GetInterpolatorIndex

// @f4 0x141c1f9f0
namespace ns_NiSingleInterpController_GetInterpolatorIndexFx {
// The index of a single-interpolator controller's interpolator by name: 0 when the name is its target's, else the
// invalid index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


extern uint16_t NiInterpController_INVALID_INDEX;   // the invalid interpolator index

// Private stand-ins until include/ has the types; fields after CommonLibF4 BSFixedString.h, NiObjectNET.h and
// NiTimeController.h.
class BSFixedString
{
public:
    bool operator==(const BSFixedString& other) const { return _data == other._data; }

    const char* _data;
};

// src: RTTI (NiObjectNET)
class NiObjectNET
{
public:
    virtual ~NiObjectNET();

    unsigned char unknown008[0x8];
    BSFixedString name;
};

// src: RTTI (NiSingleInterpController)
class NiSingleInterpController
{
public:
    virtual ~NiSingleInterpController();
    uint16_t NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& id) const;

    unsigned char unknown008[0x30];
    NiObjectNET* target;
};

uint16_t NiSingleInterpController::NiSingleInterpController_GetInterpolatorIndexFx(const BSFixedString& id) const
{
    if (target->name == id)
        return 0;
    return NiInterpController_INVALID_INDEX;
}
}   // namespace ns_NiSingleInterpController_GetInterpolatorIndexFx

// @f4 0x141c1fa10
namespace ns_NiSingleInterpController_GetInterpolator {
// NiSingleInterpController virtual function slot 54; only the field read below is known.
class NiSingleInterpController {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;

    void* NiSingleInterpController_GetInterpolator();
};

static_assert(offsetof(NiSingleInterpController, unk48) == 0x48, "field offset");

void* NiSingleInterpController::NiSingleInterpController_GetInterpolator()
{
    return unk48;
}
}   // namespace ns_NiSingleInterpController_GetInterpolator

// @f4 0x141c1fa20
namespace ns_NiSingleInterpController_SetInterpolator {
// Sets the controller's interpolator (any index): a reference-counted pointer assignment.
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

    // src: CommonLibF4 NiRefObject.h
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&refCount));
        if (newRefCount == 0)
            DeleteThis();
    }

    uint32_t refCount;   // 008
};

// Gamebryo's reference-counting pointer (after CommonLibF4 NiSmartPointer.h), assigned from a plain pointer.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* previous = _ptr;
        if (previous != object)
        {
            if (object)
                object->IncRefCount();
            _ptr = object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

    T* _ptr;
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); the interpolator field as the
// NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiObject
{
public:
    void NiSingleInterpController_SetInterpolator(NiInterpolator* value, uint16_t index);

    unsigned char unknown010[0x38];
    NiPointer<NiInterpolator> interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_SetInterpolator(NiInterpolator* value, uint16_t index)
{
    interpolator = value;
}
}   // namespace ns_NiSingleInterpController_SetInterpolator

// @f4 0x141c1fa60
namespace ns_NiSingleInterpController_ResetTimeExtrema {
struct Target_141c1fa60;

class NiSingleInterpController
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
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void NiSingleInterpController_ResetTimeExtrema();           // slot 56

    bool IsFlagged() const { return flagged; }

    void NiInterpController_ResetTimeExtrema();

    char pad08[0x10 - 0x8];
    uint16_t flagBits : 5;          // 0x10
    uint16_t flagged : 1;
    uint16_t flagRest : 10;
    char pad12[0x1c - 0x12];
    float startTime;                // 0x1c
    float endTime;                  // 0x20
    char pad24[0x48 - 0x24];
    Target_141c1fa60* target;       // 0x48
};

void NiInterpolator_GetActiveTimeRange(Target_141c1fa60* target, float* start, float* end, bool flag);

void NiSingleInterpController::NiSingleInterpController_ResetTimeExtrema()
{
    if (!IsFlagged())
    {
        NiInterpController_ResetTimeExtrema();
        if (target)
            NiInterpolator_GetActiveTimeRange(target, &startTime, &endTime, true);
    }
}
}   // namespace ns_NiSingleInterpController_ResetTimeExtrema

// @f4 0x141c1fab0
namespace ns_NiSingleInterpController_GuaranteeTimeRange {
// Makes the controller's interpolator cover a time range, when it has one.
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
    virtual void unknown1A8(float start, float end);
};

class NiObjectNET;

// src: RTTI (NiTimeController); fields after CommonLibF4 NiTimeController.h and NiFlags.h
class NiTimeController : public NiObject
{
public:
    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
    unsigned char unknown040[0x8];
};

// src: RTTI (NiInterpController)
class NiInterpController : public NiTimeController
{
};

// src: RTTI (NiSingleInterpController); the interpolator field as the NIF format names it (src: nif.xml (NifTools), Interpolator).
class NiSingleInterpController : public NiInterpController
{
public:
    void NiSingleInterpController_GuaranteeTimeRange(float start, float end);

    NiInterpolator* interpolator;   // 048
};

void NiSingleInterpController::NiSingleInterpController_GuaranteeTimeRange(float start, float end)
{
    if (interpolator)
        interpolator->unknown1A8(start, end);
}
}   // namespace ns_NiSingleInterpController_GuaranteeTimeRange

// @f4 0x141c1fad0
namespace ns_NiSingleInterpController_ProcessClone {
// Finishes cloning a single-interpolator controller: its base class's part, then its interpolator.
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

// Gamebryo's base object: its virtual slots 00-20 after CommonLibF4 NiObject.h and NiRefObject.h.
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

    unsigned char unknown008[0x8];
};

// src: RTTI (NiTimeController)
class NiTimeController : public NiObject
{
public:
    void NiTimeController_ProcessClone(NiCloningProcess& cloning);   // NiTimeController::ProcessClone, the base class's own
};

// src: RTTI (NiInterpolator)
class NiInterpolator : public NiObject
{
};

// src: RTTI (NiSingleInterpController); the field as the NIF format names it (NifTools nif.xml).
class NiSingleInterpController : public NiTimeController
{
public:
    void NiSingleInterpController_ProcessClone(NiCloningProcess& cloning);

    unsigned char unknown010[0x38];
    NiInterpolator* interpolator;
};

void NiSingleInterpController::NiSingleInterpController_ProcessClone(NiCloningProcess& cloning)
{
    NiTimeController::NiTimeController_ProcessClone(cloning);
    if (interpolator)
        interpolator->ProcessClone(cloning);
}
}   // namespace ns_NiSingleInterpController_ProcessClone

// @f4 0x141c1fb10
namespace ns_NiSingleInterpController_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	volatile unsigned __int64 uiValue;
};
extern void* NiSingleInterpController_vftable[];
void NiInterpController_ctor(Object* apThis);

Object* NiSingleInterpController_ctor(Object* apThis)
{
	NiInterpController_ctor(apThis);
	apThis->pVtable = NiSingleInterpController_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_NiSingleInterpController_ctor

// @f4 0x141c1fb40
namespace ns_NiSingleInterpController_TargetIsRequiredType {
// Whether the controller's target is of a type it can control, by its virtual at +0x1F8.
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

    uint32_t refCount;   // 008
};

class NiObjectNET;

// src: RTTI (NiSingleInterpController; bases NiInterpController, NiTimeController); slots after NiObject's
// by their vtable offset; the target field after CommonLibF4 NiTimeController.h
class NiSingleInterpController : public NiObject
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
    virtual bool NiSingleInterpController_TargetIsRequiredType() const;
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual bool unknown1F8(NiObjectNET* object) const;

    unsigned char unknown010[0x28];
    NiObjectNET* target;   // 038
};

bool NiSingleInterpController::NiSingleInterpController_TargetIsRequiredType() const
{
    return unknown1F8(target);
}
}   // namespace ns_NiSingleInterpController_TargetIsRequiredType

// @f4 0x141c1fb50
namespace ns_NiSingleInterpController_dtor {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x48];
    RefCounted* refCounted;
};

void NiTimeController_dtor(Owner* object);

void NiSingleInterpController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    NiTimeController_dtor(object);
}
}   // namespace ns_NiSingleInterpController_dtor

// @f4 0x141c1fb80
namespace ns_NiSingleInterpController_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: modding community (Gamebryo NiObject: IsEqual is vtable slot 31)
class NiInterpolator {
public:
    virtual ~NiInterpolator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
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
    virtual void Unk30();
    virtual bool IsEqual(NiInterpolator* other);
};

// src: RTTI (.?AVNiSingleInterpController@@); fields from this function, names from the modding community (Gamebryo)
class NiSingleInterpController {
public:
    virtual ~NiSingleInterpController();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    NiInterpolator* interpolator;  // 48
};

class NiInterpController;

void NiTimeController_dtor(NiInterpController* object);  // NiInterpController's destructor

// src: modding community (NiRefObject: the reference count at +8)
struct InterpolatorRefCount {
    void* vtable;
    volatile long refCount;  // 08
};

// src: RTTI (slot 0 of NiSingleInterpController's vtable: its scalar deleting destructor, written out). Releases the
// interpolator (NiPointer at +0x48: DeleteThis, slot 1, at zero), runs NiInterpController's destructor, and returns
// the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiSingleInterpController* object, unsigned int flags)
{
    NiInterpolator* interpolator = object->interpolator;
    if (interpolator && _InterlockedDecrement(&reinterpret_cast<InterpolatorRefCount*>(interpolator)->refCount) == 0) {
        interpolator->Unk01();
    }
    NiTimeController_dtor(reinterpret_cast<NiInterpController*>(object));
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_NiSingleInterpController_scalar_deleting_dtor

// @f4 0x141c1fbf0
namespace ns_NiSingleInterpController_GetRTTI {
struct NiRTTI;
extern const NiRTTI NiSingleInterpController_ms_RTTI;

class NiSingleInterpController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiSingleInterpController::GetRTTI() const
{
    return &NiSingleInterpController_ms_RTTI;
}
}   // namespace ns_NiSingleInterpController_GetRTTI

// @f4 0x142af0aa0
namespace ns_init_NiSingleInterpController_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration NiSingleInterpController_ms_RTTI;
extern TypeInfo NiInterpController_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the NiSingleInterpController type by name.  src: STRING "NiSingleInterpController"
void init_NiSingleInterpController_ms_RTTI()
{
    NiRTTI_ctor(&NiSingleInterpController_ms_RTTI, "NiSingleInterpController", &NiInterpController_ms_RTTI);
}
}   // namespace ns_init_NiSingleInterpController_ms_RTTI
