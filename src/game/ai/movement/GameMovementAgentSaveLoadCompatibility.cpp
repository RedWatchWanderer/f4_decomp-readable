// Functions of game/ai/movement/GameMovementAgentSaveLoadCompatibility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1409c3110
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3160
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];
extern const void* const AutoRegisterCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c31b0
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper(RegisterObject *self, void *creator)
{
    self->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_MovementAgent(&BSTSingletonImplicit_QInstance_MovementAgent()->unk008, creator, &registered);

    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3200
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper[];

struct Key {
    const void* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();
// Register a creator under a key.
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const Key& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct LocalAutoRegisterFactory {
    const void* const* vftable;

    LocalAutoRegisterFactory* AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const Key& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
LocalAutoRegisterFactory* LocalAutoRegisterFactory::AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(const Key& key)
{
    vftable = AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, key, self);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3250
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentHorseControlsLoadScrapper;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c32c0
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentKeepOffsetLoadScrapper;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3360
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_ctor {
extern char MovementPlannerAgentHorseControlsLoadScrapper_vftable;

struct VtableObject {
    void* vtable;
};

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentHorseControlsLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &MovementPlannerAgentHorseControlsLoadScrapper_vftable;
    return object;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_ctor

// @f4 0x1409c3390
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_ctor {
extern char MovementPlannerAgentKeepOffsetLoadScrapper_vftable;

struct VtableObject {
    void* vtable;
};

void MovementAgent_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* MovementPlannerAgentKeepOffsetLoadScrapper_ctor(VtableObject* object)
{
    MovementAgent_ctor(object);
    object->vtable = &MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
    return object;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_ctor

// @f4 0x1409c3460
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c34b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<MovementPlannerAgentKeepOffsetLoadScrapper, BSTCreateFactoryManager, BSFixedString, MovementAgent, 0EA> (RTTI type descriptor; a template argument is in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPlannerAgentKeepOffsetLoadScrapper_BSTCreateFactoryManager_BSFixedString_MovementAgent_0EA_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3500
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3550
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c35a0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c35f0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
struct HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* IBSTCreator_MovementAgent_vftable[];  // IBSTCreator<MovementAgent> vtable (src: RTTI)

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// Creator interface for movement agents (src: RTTI IBSTCreator<MovementAgent>).
struct MovementAgentCreator {
    const void* const* vtable;

    MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(uint32_t flags);
};

// Deleting destructor: restores the interface vtable and frees the object when bit 0 is set.
MovementAgentCreator* MovementAgentCreator::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper(uint32_t flags)
{
    vtable = IBSTCreator_MovementAgent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3640
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper {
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

	void* BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3690
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper {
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
//   BSTDerivedCreator<MovementPlannerAgentKeepOffsetLoadScrapper, MovementAgent> (first argument in an anonymous namespace)
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPlannerAgentKeepOffsetLoadScrapper_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c36e0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementPlannerAgentHorseControlsLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentHorseControlsLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentHorseControlsLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementPlannerAgentHorseControlsLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_scalar_deleting_dtor

// @f4 0x1409c3740
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_scalar_deleting_dtor {
extern const void* const MovementPlannerAgentKeepOffsetLoadScrapper_vftable[];
void MovementAgent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI MovementPlannerAgentKeepOffsetLoadScrapper; REASONED destroys the object and conditionally releases its storage.
void* DeleteMovementPlannerAgentKeepOffsetLoadScrapper(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_scalar_deleting_dtor

// @f4 0x1409c37a0
namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct MovementPlannerAgentScrapper
{
    const void* vtable;
    void* owner;
    unsigned int flags;
};

// Base scrapper constructor.
void MovementAgent_ctor(MovementPlannerAgentScrapper* scrapper) throw();

// MovementPlannerAgentHorseControlsLoadScrapper vtable.
extern const void* MovementPlannerAgentHorseControlsLoadScrapper_vftable[];

MovementPlannerAgentScrapper* BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementPlannerAgentScrapper* scrapper = static_cast<MovementPlannerAgentScrapper*>(
        MemoryManager_Instance_cbuffer.Allocate(sizeof(MovementPlannerAgentScrapper), 0, false));
    if (scrapper)
    {
        MovementAgent_ctor(scrapper);
        scrapper->vtable = MovementPlannerAgentHorseControlsLoadScrapper_vftable;
        return scrapper;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c3810
namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void MovementAgent_ctor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;
extern "C" void* MovementPlannerAgentKeepOffsetLoadScrapper_vftable;

struct MovementPlannerAgentKeepOffsetLoadScrapper {
    void* vtable;
};

extern "C" MovementPlannerAgentKeepOffsetLoadScrapper* BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper()
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MovementPlannerAgentKeepOffsetLoadScrapper* obj =
        static_cast<MovementPlannerAgentKeepOffsetLoadScrapper*>(
            MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, 0));
    if (obj != nullptr) {
        MovementAgent_ctor(obj);
        obj->vtable = &MovementPlannerAgentKeepOffsetLoadScrapper_vftable;
        return obj;
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c3880
namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x1409c38a0
namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x1409c38c0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentSaveType {
// Returns the constant byte value.
uint8_t MovementPlannerAgentHorseControlsLoadScrapper_GetAgentSaveType()
{
    return 0x89;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentSaveType

// @f4 0x1409c38d0
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType {
namespace {

// src: RTTI
class MovementPlannerAgentKeepOffsetLoadScrapper
{
public:
    virtual unsigned char GetAgentSaveType();
};

unsigned char MovementPlannerAgentKeepOffsetLoadScrapper::GetAgentSaveType()
{
    return 0x8A;
}

}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentSaveType

// @f4 0x1409c38e0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString, "Planner Horse Controls");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetAgentType

// @f4 0x1409c3940
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType {
extern int anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString, "Planner Keep Offset");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetAgentType

// @f4 0x1409c39a0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetPipelineStageInterface {
// Returns the null value.
int32_t MovementPlannerAgentHorseControlsLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_GetPipelineStageInterface

// @f4 0x1409c39b0
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetPipelineStageInterface {
// Returns the null value.
int32_t MovementPlannerAgentKeepOffsetLoadScrapper_GetPipelineStageInterface()
{
    return 0;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_GetPipelineStageInterface

// @f4 0x1409c39c0
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_LoadGame {
// Does nothing (an empty override or callback).
void MovementPlannerAgentHorseControlsLoadScrapper_LoadGame()
{
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_LoadGame

// @f4 0x1409c39d0
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_LoadGame {
struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void Read(void* value);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void* value);
};

namespace
{

struct MovementPlannerAgentKeepOffsetLoadScrapper
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void LoadGame(BSPathingStreamRead& arStream);
};

// src: PC_PDB_2019 0x1409c39d0
void MovementPlannerAgentKeepOffsetLoadScrapper::LoadGame(BSPathingStreamRead& arStream)
{
    uint32_t scrapActorFormID;
    uint32_t scrapOffsetParams[8];

    arStream.vf12(&scrapActorFormID);
    arStream.Read(&scrapOffsetParams[0]);
    arStream.Read(&scrapOffsetParams[1]);
    arStream.Read(&scrapOffsetParams[2]);
    arStream.Read(&scrapOffsetParams[3]);
    arStream.Read(&scrapOffsetParams[4]);
    arStream.Read(&scrapOffsetParams[5]);
    arStream.Read(&scrapOffsetParams[6]);
    arStream.Read(&scrapOffsetParams[7]);
}

}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_LoadGame

// @f4 0x1409c3a80
namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType {
extern int anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard;
extern unsigned char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString();

void* MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType()
{
    if ((anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard & 1) == 0)
    {
        anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard = anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_local_static_guard | 1;
        BSFixedString_ctor_char(anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString, "Planner Horse Controls");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString);
    }
    return anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType

// @f4 0x1409c3ae0
namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType {
struct NodeName
{
    uint64_t storage;
};

extern NodeName anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
extern uint32_t anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString_address();

NodeName* MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType()
{
    if (!(anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard & 1))
    {
        anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_local_static_guard |= 1;
        BSFixedString_ctor_char(&anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString, "Planner Keep Offset");
        atexit_atonexit(atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString_address);
    }
    return &anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
}
}   // namespace ns_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType

// @f4 0x142bc6180
namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPlannerAgentHorseControlsLoadScrapper;

void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper()
{
    autoRegisterMovementPlannerAgentHorseControlsLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentHorseControlsLoadScrapper

// @f4 0x142bc6190
namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper;

void atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper()
{
    autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_GameMovementAgentSaveLoadCompatibility_InitSDM_autoRegisterMovementPlannerAgentKeepOffsetLoadScrapper

// @f4 0x142bc61a0
namespace ns_atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString); }
}   // namespace ns_atexit_anonymous_namespace_MovementPlannerAgentHorseControlsLoadScrapper_QClassAgentType_typeString

// @f4 0x142bc61b0
namespace ns_atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString;
void BSFixedString_dtor(void *object);

void atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString() { BSFixedString_dtor(&anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString); }
}   // namespace ns_atexit_anonymous_namespace_MovementPlannerAgentKeepOffsetLoadScrapper_QClassAgentType_typeString
