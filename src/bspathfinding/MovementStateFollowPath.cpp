// Functions of bspathfinding/MovementStateFollowPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x14254f0d0
namespace ns_AutoRegisterCreator_ctor_MovementStateFollowPath {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_595[];
extern const void* const AutoRegisterCreator_vftable_259[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator14254f0d0 {
    const void* const* vftable;

    AutoRegisterCreator14254f0d0* AutoRegisterCreator_ctor_MovementStateFollowPath(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator14254f0d0* AutoRegisterCreator14254f0d0::AutoRegisterCreator_ctor_MovementStateFollowPath(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_595;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_259;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementStateFollowPath

// @f4 0x14254f120
namespace ns_AutoRegisterFactory_ctor_MovementStateFollowPath {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementStateFollowPath;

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

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementStateFollowPath, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementStateFollowPath

// @f4 0x14254f170
namespace ns_AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor {
// Both via the DAT address form (claim 155 rule): literal address bindings.
extern char AutoRegisterFactory_vftable_595;      // ??_7?$AutoRegisterFactory@...MovementStateFollowPath...
extern char AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable;      // ??_7?$AutoRegisterMovementAgentCreator@VMovementStateFollowPath@@@@6B@

extern void* BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(void*, void*);
extern void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(void*, void*, void*);
extern void MovementAgent_RegisterSaveType(uint8_t, void*);

// Return of call 1: inner member at +8 whose address is taken.
struct R161 {
    uint64_t unk00;         // +0x00
    uint64_t f08;           // +0x08 (address taken)
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (two phase stores)

    Cls* AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor(void* p2, uint8_t flag);
};

Cls* Cls::AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor(void* p2, uint8_t flag)
{
    Cls* v = this;
    vtbl = &AutoRegisterFactory_vftable_595;
    R161* r = (R161*)BSTSingletonImplicit_QInstance_MovementHandlerAgentAnimationDriven(this, p2);
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_MovementAgent(&r->f08, p2, &v);
    vtbl = &AutoRegisterMovementAgentCreator_MovementStateFollowPath_vftable;
    MovementAgent_RegisterSaveType(flag, p2);
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementStateFollowPath_ctor

// @f4 0x14254f240
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateFollowPath {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementStateFollowPath, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f290
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f2e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f330
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateFollowPath {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementStateFollowPath, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementStateFollowPath_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementStateFollowPath

// @f4 0x14254f380
namespace ns_MovementStateFollowPath_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementStateFollowPath_dtor(void*, int);

void* MovementStateFollowPath_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementStateFollowPath_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementStateFollowPath_scalar_deleting_dtor

// @f4 0x14254f3e0
namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Create {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementStateFollowPath@@6B@
extern const void* const MovementStateFollowPath_vftable[];
// src: RTTI vtable ??_7MovementStateFollowPath@@6BMovementStateTransformOverride@@@
extern const void* const MovementStateFollowPath_vftable_2[];

// MovementStateFollowPath (src: RTTI), 0x28 bytes
struct MovementStateFollowPath {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMovementStateTransformOverride;
    uint64_t field20;
};

// base class constructor
void MovementAgent_ctor(MovementStateFollowPath* object);

// src: RTTI (allocates and constructs a MovementStateFollowPath)
MovementStateFollowPath* CreateMovementStateFollowPath()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementStateFollowPath* object = static_cast<MovementStateFollowPath*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementStateFollowPath), 0, false));
    if (object) {
        MovementAgent_ctor(object);
        object->field20 = 0;
        object->vtable = MovementStateFollowPath_vftable;
        object->vtableMovementStateTransformOverride = MovementStateFollowPath_vftable_2;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Create

// @f4 0x14254f460
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementStateFollowPath_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f080
namespace ns_init_DEG_15_MovementStateFollowPath {
extern float DEG_1_MovementStateFollowPath;
extern float real_41700000;
extern float DEG_15_MovementStateFollowPath;

void init_DEG_15_MovementStateFollowPath()
{
	DEG_15_MovementStateFollowPath = real_41700000 * DEG_1_MovementStateFollowPath;
}
}   // namespace ns_init_DEG_15_MovementStateFollowPath

// @f4 0x142b3f0a0
namespace ns_init_DEG_1_MovementStateFollowPath {
extern float DEG_TO_RAD_MovementStateFollowPath;
extern float DEG_1_MovementStateFollowPath;

void init_DEG_1_MovementStateFollowPath()
{
    DEG_1_MovementStateFollowPath = DEG_TO_RAD_MovementStateFollowPath;
}
}   // namespace ns_init_DEG_1_MovementStateFollowPath

// @f4 0x142b3f1e0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath {
extern float DEG_15_MovementStateFollowPath;
extern float fMaxAngleToConsiderForwardC_MovementStateFollowPath;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath()
{
    fMaxAngleToConsiderForwardC_MovementStateFollowPath = DEG_15_MovementStateFollowPath;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementStateFollowPath

// @f4 0x142b3f200
namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateFollowPath {
extern float DEG_1_MovementStateFollowPath;
extern float fSmallAngleS_MovementStateFollowPath;

void init_Movement_Constants_fSmallAngleS_MovementStateFollowPath()
{
    fSmallAngleS_MovementStateFollowPath = DEG_1_MovementStateFollowPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementStateFollowPath

// @f4 0x142b3f220
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath {
extern float DEG_1_MovementStateFollowPath;
extern float fSmallAngleSpeedS_MovementStateFollowPath;

void init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath()
{
    fSmallAngleSpeedS_MovementStateFollowPath = DEG_1_MovementStateFollowPath;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementStateFollowPath

// @f4 0x142c03c40
namespace ns_atexit_autoRegisterMovementStateFollowPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementStateFollowPath;

void atexit_autoRegisterMovementStateFollowPath()
{
    autoRegisterMovementStateFollowPath = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementStateFollowPath

// @f4 0x142c03c50
namespace ns_atexit_MovementStateFollowPath_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementStateFollowPath;
void BSFixedString_dtor(void *object);

void atexit_MovementStateFollowPath_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementStateFollowPath); }
}   // namespace ns_atexit_MovementStateFollowPath_QClassAgentType_typeString
