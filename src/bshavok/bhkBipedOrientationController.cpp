// Functions of bshavok/bhkBipedOrientationController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141dd5d30
namespace ns_bhkBipedOrientationController_ctor {
extern "C" void* bhkICharOrientationController_vftable;
extern "C" void* bhkBipedOrientationController_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;

struct bhkICharOrientationController {
    void* vtable;
    uint64_t unk08;
};

extern "C" bhkICharOrientationController* bhkBipedOrientationController_ctor(bhkICharOrientationController* self)
{
    self->vtable = &bhkICharOrientationController_vftable;
    uint8_t* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = nullptr;
    }
    self->vtable = &bhkBipedOrientationController_vftable;
    return self;
}
}   // namespace ns_bhkBipedOrientationController_ctor

// @f4 0x141dd5d80
namespace ns_bhkBipedOrientationController_dtor {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
extern void* bhkBipedOrientationController_vftable[];
void bhkICharOrientationController_dtor();

void bhkBipedOrientationController_dtor(Object* apThis)
{
	apThis->pVtable = bhkBipedOrientationController_vftable;
	BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = 0;
	bhkICharOrientationController_dtor();
}
}   // namespace ns_bhkBipedOrientationController_dtor

// @f4 0x141dd5e30
namespace ns_bhkBipedOrientationController_UpdateSupportQueryLocationsImpl {
class bhkBipedOrientationController;

// src: RTTI (slot 2 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_UpdateSupportQueryLocationsImpl(bhkBipedOrientationController* object)
{
}
}   // namespace ns_bhkBipedOrientationController_UpdateSupportQueryLocationsImpl

// @f4 0x141dd5e40
namespace ns_bhkBipedOrientationController_AddToClosestSupportImpl {
class bhkBipedOrientationController;

// src: RTTI (slot 3 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_AddToClosestSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace ns_bhkBipedOrientationController_AddToClosestSupportImpl

// @f4 0x141dd5e50
namespace ns_bhkBipedOrientationController_AdjustCastBasedOnSupportImpl {
// Always returns -1.
int32_t bhkBipedOrientationController_AdjustCastBasedOnSupportImpl()
{
    return -1;
}
}   // namespace ns_bhkBipedOrientationController_AdjustCastBasedOnSupportImpl

// @f4 0x141dd5e60
namespace ns_bhkBipedOrientationController_AdjustMovingBumpedObjectImpl {
// src: PC_PDB_2019 0x141dd5e60 (function name, parameter names, the local pos)
// src: PDB 1.10.155 (class, member and virtual slot names and layouts of the stand-in types below); the vector code is
// the Havok 2014.1.0 SDK's hkVector4f (the shared prelude)

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
class bhkWorld;
class CFilter;
struct bhkCharacterControllerCinfo;

// src: PDB 1.10.155 (virtual slots 2 to 51, members OutVelocity and fHeight); the controller's bases and other
// members are not touched here
class bhkCharacterController : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;  // slot 2
    virtual NiNode* IsNode();  // slot 4
    virtual const NiNode* IsNode() const;  // slot 3
    virtual NiSwitchNode* IsSwitchNode();  // slot 5
    virtual BSFadeNode* IsFadeNode();  // slot 6
    virtual BSMultiBoundNode* IsMultiBoundNode();  // slot 7
    virtual BSGeometry* IsGeometry();  // slot 8
    virtual NiTriStrips* IsTriStrips();  // slot 9
    virtual BSTriShape* IsTriShape();  // slot 10
    virtual BSDynamicTriShape* IsDynamicTriShape();  // slot 11
    virtual BSSegmentedTriShape* IsSegmentedTriShape();  // slot 12
    virtual BSSubIndexTriShape* IsSubIndexTriShape();  // slot 13
    virtual NiGeometry* IsNiGeometry();  // slot 14
    virtual NiTriBasedGeom* IsNiTriBasedGeom();  // slot 15
    virtual NiTriShape* IsNiTriShape();  // slot 16
    virtual NiParticles* IsParticlesGeom();  // slot 17
    virtual NiParticleSystem* IsParticleSystem();  // slot 18
    virtual BSLines* IsLinesGeom();  // slot 19
    virtual NiLight* IsLight();  // slot 20
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();  // slot 21
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();  // slot 22
    virtual bhkRigidBody* IsBhkRigidBody() const;  // slot 23
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();  // slot 24
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();  // slot 25
    virtual NiObject* CreateClone(NiCloningProcess&);  // slot 26
    virtual void LoadBinary(NiStream&);  // slot 27
    virtual void LinkObject(NiStream&);  // slot 28
    virtual bool RegisterStreamables(NiStream&);  // slot 29
    virtual void SaveBinary(NiStream&);  // slot 30
    virtual bool IsEqual(NiObject*);  // slot 31
    virtual void ProcessClone(NiCloningProcess&);  // slot 32
    virtual void PostLinkObject(NiStream&);  // slot 33
    virtual bool StreamCanSkip();  // slot 34
    virtual const NiRTTI* GetStreamableRTTI() const;  // slot 35
    virtual unsigned int GetBlockAllocationSize() const;  // slot 36
    virtual NiObjectGroup* GetGroup() const;  // slot 37
    virtual void SetGroup(NiObjectGroup*);  // slot 38
    virtual NiControllerManager* IsNiControllerManager();  // slot 39
    virtual void SetSceneGraphObject(NiAVObject*);  // slot 40
    virtual void UpdateWorldData(NiUpdateData&);  // slot 41
    virtual void Initialize(void*);  // slot 42
    virtual void Convert(unsigned int, void*);  // slot 43
    virtual void LockMotionImpl();  // slot 44
    virtual void CreateInstance(bhkWorld&);  // slot 45
    virtual void AddToWorld(bhkWorld&);  // slot 46
    virtual void RemoveFromWorld();  // slot 47
    virtual bool SetCollisionFilterInfo(CFilter);  // slot 48
    virtual float GetKeepDistanceImpl() const = 0;  // slot 49
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) = 0;  // slot 50
    virtual void GetPositionImpl(hkVector4f&, bool) const = 0;  // slot 51

    unsigned char unknown010[0x150];
    hkVector4f OutVelocity;
    unsigned char unknown170[0x204];
    float fHeight;
    unsigned char unknown378[0xD8];
};

// src: PDB 1.10.155 (class, the virtual AdjustMovingBumpedObjectImpl)
class bhkBipedOrientationController
{
private:
    virtual void AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon, const hkVector4f& arPosC,
                                              float afImpulseMag, hkVector4f& arImpulse);
};

// a bumped object whose contact point lies more than nine tenths of the character's height above the character's
// position is pushed along the character's own direction of motion, with the impulse's magnitude
void bhkBipedOrientationController::AdjustMovingBumpedObjectImpl(bhkCharacterController& arCharCon,
                                                                 const hkVector4f& arPosC, float afImpulseMag,
                                                                 hkVector4f& arImpulse)
{
    hkVector4f pos;
    arCharCon.GetPositionImpl(pos, true);

    hkVector4f offset;
    offset.setSub(arPosC, pos);
    if (offset.getComponent<2>().getReal() > arCharCon.fHeight * 0.9f)
    {
        hkVector4f direction = arCharCon.OutVelocity;
        direction.normalize<3>();
        arImpulse.setMul(direction, afImpulseMag);
    }
}
}   // namespace ns_bhkBipedOrientationController_AdjustMovingBumpedObjectImpl

// @f4 0x141dd5f30
namespace ns_bhkBipedOrientationController_ApplyRotationForBumpedCharacterImpl {
class bhkBipedOrientationController;

// src: RTTI (slot 6 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ApplyRotationForBumpedCharacterImpl(bhkBipedOrientationController* object)
{
}
}   // namespace ns_bhkBipedOrientationController_ApplyRotationForBumpedCharacterImpl

// @f4 0x141dd5f40
namespace ns_bhkBipedOrientationController_IsContactPointTooHighImpl {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsContactPointTooHighImpl(const bhkBipedOrientationController*)
{
    return true;
}
}   // namespace ns_bhkBipedOrientationController_IsContactPointTooHighImpl

// @f4 0x141dd60f0
namespace ns_bhkBipedOrientationController_ResetSupportImpl {
class bhkBipedOrientationController;

// src: RTTI (slot 9 of bhkBipedOrientationController's vtable); the function's name is not known. It does nothing (an empty virtual function).
void bhkBipedOrientationController_ResetSupportImpl(bhkBipedOrientationController* object)
{
}
}   // namespace ns_bhkBipedOrientationController_ResetSupportImpl

// @f4 0x141dd6100
namespace ns_bhkBipedOrientationController_IsReleasableImpl {
class bhkBipedOrientationController;

bool bhkBipedOrientationController_IsReleasableImpl(const bhkBipedOrientationController*)
{
    return false;
}
}   // namespace ns_bhkBipedOrientationController_IsReleasableImpl

// @f4 0x141dd6110
namespace ns_BSTSingletonSDM_ctor {
struct Head {
    char bytes[0x8];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDM_ctor(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDM_ctor

// @f4 0x141dd6140
namespace ns_BSTSingletonSDMBase_ctor_bhkBipedOrientationController {
struct Head {
    char bytes[0x8];
};

struct Interface {
    void* vtable;
};

struct Instance : public Head, public Interface {
};

extern Instance* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;  // the current instance

// Records the full object behind the interface pointer as the current instance (null for null) and returns the
// interface pointer.
Interface* BSTSingletonSDMBase_ctor_bhkBipedOrientationController(Interface* object)
{
    BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = static_cast<Instance*>(object);
    return object;
}
}   // namespace ns_BSTSingletonSDMBase_ctor_bhkBipedOrientationController

// @f4 0x141dd6170
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor {
void* BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor(void* value)
{
    return value;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_ctor

// @f4 0x141dd6180
namespace ns_bhkICharOrientationController_ctor {
struct DispatchObject { const void* dispatch; };
extern const char bhkICharOrientationController_vftable[];

DispatchObject* bhkICharOrientationController_ctor(DispatchObject* self)
{
    self->dispatch = bhkICharOrientationController_vftable;
    return self;
}
}   // namespace ns_bhkICharOrientationController_ctor

// @f4 0x141dd6190
namespace ns_BSTSingletonSDM_dtor_bhkBipedOrientationController {
extern void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;

void BSTSingletonSDM_dtor_bhkBipedOrientationController()
{
    BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = 0;
}
}   // namespace ns_BSTSingletonSDM_dtor_bhkBipedOrientationController

// @f4 0x141dd61a0
namespace ns_BSTSingletonSDMBase_dtor_bhkBipedOrientationController {
extern void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;

void BSTSingletonSDMBase_dtor_bhkBipedOrientationController()
{
    BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_bhkBipedOrientationController

// @f4 0x141dd61b0
namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor {
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor()
{
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_bhkBipedOrientationController_dtor

// @f4 0x141dd61c0
namespace ns_bhkBipedOrientationController_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
extern const void* const bhkBipedOrientationController_vftable[];
void bhkICharOrientationController_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI bhkBipedOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkBipedOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = bhkBipedOrientationController_vftable;
    BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = nullptr;
    bhkICharOrientationController_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_bhkBipedOrientationController_scalar_deleting_dtor
