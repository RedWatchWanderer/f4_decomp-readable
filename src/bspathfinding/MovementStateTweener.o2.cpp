// Functions of bspathfinding/MovementStateTweener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "NiTransform.h"
#include "IMovementState.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "IMovementInterface.h"
#include "BSFixedString.h"
#include <DirectXMath.h>

// @f4 0x14254e0c0
namespace ns_MovementStateTweener_DoGetMovementRotation {
extern const float real_3f800000;

static inline __m128 loadRow(const NiPoint4 &row) {
    return _mm_load_ps(row.m_pt);
}

static inline NiPoint4 rotate(const __m128& basisX, const __m128& basisY, const __m128& basisZ, __m128 v) {
    __m128 x = _mm_mul_ps(_mm_shuffle_ps(v, v, 0), basisX);
    __m128 y = _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), basisY);
    __m128 z = _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), basisZ);
    NiPoint4 row;
    _mm_store_ps(row.m_pt, _mm_add_ps(_mm_add_ps(x, y), z));
    return row;
}

static inline NiMatrix3 multiply(const NiMatrix3 &lhs, const NiMatrix3 &rhs) {
    NiMatrix3 result;
    const __m128& basisX = loadRow(rhs.m_pEntry[0]);
    const __m128& basisY = loadRow(rhs.m_pEntry[1]);
    const __m128& basisZ = loadRow(rhs.m_pEntry[2]);
    NiPoint4 first = lhs.m_pEntry[0];
    NiPoint4 second = lhs.m_pEntry[1];
    NiPoint4 rotatedFirst = rotate(basisX, basisY, basisZ, loadRow(first));
    NiPoint4 third = lhs.m_pEntry[2];
    NiPoint4 rotatedSecond = rotate(basisX, basisY, basisZ, loadRow(second));
    NiPoint4 rotatedThird = rotate(basisX, basisY, basisZ, loadRow(third));
    result.m_pEntry[0] = rotatedFirst;
    result.m_pEntry[1] = rotatedSecond;
    result.m_pEntry[2] = rotatedThird;
    return result;
}

struct BSPathingLocation;

// Slot nine is unresolved on IMovementState. Both calls pass a point by reference.
class MovementRotationSource : public IMovementInterface {
public:
  virtual ~MovementRotationSource();
  virtual unsigned DoGetNumericID() const = 0;
  virtual void DoGetPathingLocation(BSPathingLocation &) const = 0;
  virtual void DoGetLocation(NiPoint3 &) const = 0;
  virtual void DoGetEulerAngles(NiPoint3 &) const = 0;
  virtual float DoGetMovementSpeed() const = 0;
  virtual float DoGetAnimationSpeed() const = 0;
  virtual float DoGetCurrentSpeed() const = 0;
  virtual void DoGetRotationSpeed(NiPoint3 &) const = 0;
  virtual void DoGetMovementRotation(NiPoint3 &) const = 0;
};

class IMovementTransformInterface {
public:
  virtual ~IMovementTransformInterface();
  virtual void unresolved_vfunc_1();
  virtual void GetTransform(NiTransform &) const = 0;
};

extern const char IMovementQueryTweener_TypeString;

class IMovementControllerRegisterInterface {
public:
  virtual ~IMovementControllerRegisterInterface();
  virtual void unresolved_vfunc_1();
  virtual void unresolved_vfunc_2();
  virtual IMovementTransformInterface *QueryInterface(const void *) = 0;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pMovementController;
  IMovementState *pMovementState;
};

class MovementStateTransformOverride : public MovementRotationSource {};

class MovementStateTweener : public MovementAgent, public MovementStateTransformOverride {
public:
  IMovementControllerRegisterInterface *pRegisterInterface;

private:
  virtual void DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const;
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle, float afYAngle, NiMatrix3& arOutRotation);
}

// src: PC_PDB_2019 0x14254e0c0
void MovementStateTweener::DoGetMovementRotation(NiPoint3 &arRetMovementRotation) const {
  NiMatrix3 actorMovementRot;
  NiMatrix3 untweenedMovementRot;
  NiPoint3 actorMovementRotEuler;
  if (pRegisterInterface) {
    IMovementTransformInterface *pTweener = pRegisterInterface->QueryInterface(&IMovementQueryTweener_TypeString);
    if (pTweener) {
      reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(actorMovementRotEuler);
      MovementUtils::ComputeRotationFromEulerAngles(actorMovementRotEuler.z, actorMovementRotEuler.x, actorMovementRotEuler.y, actorMovementRot);
      NiTransform tweenerXForm;
      tweenerXForm.m_fScale = real_3f800000;
      pTweener->GetTransform(tweenerXForm);
      untweenedMovementRot = multiply(actorMovementRot, tweenerXForm.m_Rotate);
      untweenedMovementRot.ToEulerAnglesZXY(arRetMovementRotation.z, arRetMovementRotation.x, arRetMovementRotation.y);
      return;
    }
  }
  reinterpret_cast<const MovementRotationSource *>(pMovementState)->DoGetMovementRotation(arRetMovementRotation);
}
}   // namespace ns_MovementStateTweener_DoGetMovementRotation

// @f4 0x14254e250
namespace ns_MovementStateTweener_MakeActorCCXform {
struct Source {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Fill(void* target);
};

void IMovementState_GetCCRotation(void* source, void* record);

// Lets the object's source (+0x10) fill the record's part at +0x30, completes the record with IMovementState_GetCCRotation and sets
// its float at +0x3C to 1.
void MovementStateTweener_MakeActorCCXform(char* object, char* record)
{
    (*reinterpret_cast<Source**>(object + 0x10))->Fill(record + 0x30);
    IMovementState_GetCCRotation(*reinterpret_cast<Source**>(object + 0x10), record);
    *reinterpret_cast<float*>(record + 0x3C) = 1.0f;
}
}   // namespace ns_MovementStateTweener_MakeActorCCXform

// @f4 0x14254e290
namespace ns_AutoRegisterCreator_ctor_MovementStateTweener {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateTweener;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementStateTweener, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementStateTweener, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementStateTweener, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementStateTweener

// @f4 0x14254e2e0
namespace ns_AutoRegisterFactory_ctor_MovementStateTweener {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_594[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory14254e2e0 {
    const void* const* vftable;

    AutoRegisterFactory14254e2e0* AutoRegisterFactory_ctor_MovementStateTweener(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory14254e2e0* AutoRegisterFactory14254e2e0::AutoRegisterFactory_ctor_MovementStateTweener(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_594;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementStateTweener

// @f4 0x14254e330
namespace ns_AutoRegisterMovementAgentCreator_MovementStateTweener_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_594;
extern void* AutoRegisterMovementAgentCreator_MovementStateTweener_vftable;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementStateTweener_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_594;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(object);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementStateTweener_vftable;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementStateTweener_ctor

// @f4 0x14254e420
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e470
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e4c0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e510
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateTweener

// @f4 0x14254e560
namespace ns_MovementStateTransformOverride_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* MovementStateTransformOverride_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::MovementStateTransformOverride_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_MovementStateTransformOverride_scalar_deleting_dtor

// @f4 0x14254e5c0
namespace ns_MovementStateTweener_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateTweener_dtor(void*, int);

void* MovementStateTweener_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementStateTweener_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementStateTweener_scalar_deleting_dtor

// @f4 0x14254e620
namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateTweener@@6B@
extern const void* const MovementStateTweener_vftable[];
// src: RTTI vtable ??_7MovementStateTweener@@6BMovementStateTransformOverride@@@
extern const void* const MovementStateTweener_vftable_2[];

// MovementStateTweener (src: RTTI), 0x28 bytes
struct MovementStateTweener {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void MovementAgent_ctor(MovementStateTweener* object);

// src: RTTI (allocates and constructs a MovementStateTweener)
MovementStateTweener* CreateMovementStateTweener()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementStateTweener* object = static_cast<MovementStateTweener*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementStateTweener), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->field20 = 0;
        object->vtable = MovementStateTweener_vftable;
        object->vtableMovementStateTransformOverride = MovementStateTweener_vftable_2;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Create

// @f4 0x14254e6a0
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_MovementStateTweener_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementStateTweener_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")
