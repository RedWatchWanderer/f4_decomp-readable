// Functions of bspathfinding/MovementPathManagerAgentLoadedAreaMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14253f100
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	unsigned int u20;
	char pad24[0x4];
	unsigned __int64 u28;
	unsigned __int64 u30;
};
extern void* MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent[];
void MovementPathManagerAgent_ctor(Object* apThis);
extern void* MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent[];

Object* MovementPathManagerAgentLoadedAreaMonitor_ctor(Object* apThis)
{
	MovementPathManagerAgent_ctor(apThis);
	apThis->pVtable = MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent;
	apThis->pVtable18 = MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_ctor

// @f4 0x14253f140
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_dtor {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void MovementPathManagerAgent_dtor(void* self);
extern "C" void* MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent;
extern "C" void* MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    void* vtbl0;
    uint8_t unk08[0x10];
    void* vtbl18;
    uint8_t unk20[8];
    void* unk28;
    void* unk30;
};

struct RefCounted {
    volatile long refCount;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void MovementPathManagerAgentLoadedAreaMonitor_dtor(Cls* self)
{
    void* rdi = self->unk30;
    self->vtbl0 = &MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent;
    self->vtbl18 = &MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent;
    if (rdi != nullptr) {
        RefCounted* rc = static_cast<RefCounted*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingSolution_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* p = self->unk28;
    if (p != nullptr) {
        RefCounted2* rc2 = static_cast<RefCounted2*>(p);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
        }
    }
    MovementPathManagerAgent_dtor(self);
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_dtor

// @f4 0x14253f1f0
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_Activate {
class MovementPathManagerAgentLoadedAreaMonitor;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentLoadedAreaMonitor's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x20.
void MovementPathManagerAgentLoadedAreaMonitor_Activate(MovementPathManagerAgentLoadedAreaMonitor* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x20) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_Activate

// @f4 0x14253f220
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_GetAgentType {
extern int S4_MovementPathManagerAgentLoadedAreaMonito;
extern unsigned char typeString_MovementPathManagerAgentLoadedAreaMonito[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString();

void* MovementPathManagerAgentLoadedAreaMonitor_GetAgentType()
{
    if ((S4_MovementPathManagerAgentLoadedAreaMonito & 1) == 0)
    {
        S4_MovementPathManagerAgentLoadedAreaMonito = S4_MovementPathManagerAgentLoadedAreaMonito | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentLoadedAreaMonito, "Loaded Area Monitor");
        atexit_atonexit(atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_GetAgentType

// @f4 0x14253f280
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType {
extern int S4_MovementPathManagerAgentLoadedAreaMonito;
extern unsigned char typeString_MovementPathManagerAgentLoadedAreaMonito[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString();

void* MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType()
{
    if ((S4_MovementPathManagerAgentLoadedAreaMonito & 1) == 0)
    {
        S4_MovementPathManagerAgentLoadedAreaMonito = S4_MovementPathManagerAgentLoadedAreaMonito | 1;
        BSFixedString_ctor_char(typeString_MovementPathManagerAgentLoadedAreaMonito, "Loaded Area Monitor");
        atexit_atonexit(atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString);
    }
    return typeString_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType

// @f4 0x14253f2e0
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_GetAgentSaveType {
// Virtual slot 2: the loaded-area monitor's stage index.
unsigned char MovementPathManagerAgentLoadedAreaMonitor_GetAgentSaveType()
{
    return 0x11;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_GetAgentSaveType

// @f4 0x14253f2f0
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentSaveType {
// Returns a small constant stage index.
unsigned char MovementPathManagerAgentLoadedAreaMonitor_QClassAgentSaveType()
{
    return 0x11;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentSaveType

// @f4 0x14253f300
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_SetNewPath {
extern "C" void BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(void* self, void* ptr);

struct RefCounted {
    virtual void Release(uint32_t flags);
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x10];
    RefCounted* ptr10;
    uint8_t unk18[0x8];
};

extern "C" void MovementPathManagerAgentLoadedAreaMonitor_SetNewPath(Cls* self, RefCounted** src, void* arg)
{
    RefCounted* incoming = *src;
    RefCounted* current = self->ptr10;
    if (incoming != current) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        self->ptr10 = incoming;
        if (current != nullptr) {
            if (_InterlockedDecrement(&current->refCount) == 0) {
                current->Release(1);
            }
        }
    }
    BSTSmartPointer_operator_assign_BSPathingSolution_BGSDeferredPathHelper(&self->unk18, arg);
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_SetNewPath

// @f4 0x14253f6b0
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_ClearPath {
struct Object;
class Type1_10;
struct Type2_18;

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	Type2_18* p18;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Type2_18
{
	volatile long u0;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(Type2_18*);
void MemoryManager_UpdateInitState(void*, void*);

void MovementPathManagerAgentLoadedAreaMonitor_ClearPath(Object* apThis)
{
	Type1_10* v0 = apThis->p10;
	if (v0)
	{
	apThis->p10 = 0;
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	Type2_18* v1 = apThis->p18;
	if (v1)
	{
	apThis->p18 = 0;
	if (!_InterlockedDecrement(&v1->u0))
	{
	BSPathingSolution_dtor(v1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v1, false);
	}
	}
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_ClearPath

// @f4 0x14253f750
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_SaveGame {
// Saves or loads the monitor's two stored values through the stream (virtual function slot 11).

class SaveStream
{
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
	virtual void Serialize12(void* a_value);
	virtual void Serialize13(void* a_value);
};

class MovementPathManagerAgentLoadedAreaMonitor  // src: RTTI
{
public:
	void SaveGame(SaveStream* a_stream);

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
};

void MovementPathManagerAgentLoadedAreaMonitor::SaveGame(SaveStream* a_stream)
{
	a_stream->Serialize12(&unk28);
	a_stream->Serialize13(&unk30);
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_SaveGame

// @f4 0x14253f790
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_LoadGame {
// A pathing stream (load); slot 13 reads a float, slot 14 reads a value, slot 19 is the stream version.
struct PathingStream {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void ReadFloat(float* value);       // 13
    virtual void ReadValue(void* value);        // 14
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual uint32_t GetVersion();              // 19
};

// Stand-in for MovementPathManagerAgentLoadedAreaMonitor.
struct LoadedAreaMonitor {
    char pad00[0x28];
    float radius;     // 28
    char pad2c[4];
    char area[8];     // 30

    void MovementPathManagerAgentLoadedAreaMonitor_LoadGame(PathingStream* stream);
};

// src: RTTI - MovementPathManagerAgentLoadedAreaMonitor, virtual function slot 12: load (the radius exists from
// stream version 11).
void LoadedAreaMonitor::MovementPathManagerAgentLoadedAreaMonitor_LoadGame(PathingStream* stream)
{
    if (stream->GetVersion() >= 11)
    {
        stream->ReadFloat(&radius);
    }
    stream->ReadValue(area);
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_LoadGame

// @f4 0x14253f7e0
namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentLoadedAreaMonitor {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentLoadedAreaMonitor;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253f830
namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentLoadedAreaMonitor {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentLoadedAreaMonitor;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253f880
namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentLoadedAreaMonitor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPathManagerAgentLoadedAreaMonitor;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentLoadedAreaMonitor;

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
CreatorObject* AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentLoadedAreaMonitor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPathManagerAgentLoadedAreaMonitor;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPathManagerAgentLoadedAreaMonitor;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_ctor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253f950
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor {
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
//   AutoRegisterCreator<MovementPathManagerAgentLoadedAreaMonitor, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentLoadedAreaMonitor_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253f9a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253f9f0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor {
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

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253fa40
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor {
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
//   BSTDerivedCreator<MovementPathManagerAgentLoadedAreaMonitor, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentLoadedAreaMonitor_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253fa90
namespace ns_MovementPathManagerAgentLoadedAreaMonitor_scalar_deleting_dtor {
struct LocalMemoryManager;
struct LoadedAreaMonitor;

extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MovementPathManagerAgentLoadedAreaMonitor_dtor(LoadedAreaMonitor* monitor);
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(LocalMemoryManager* manager, void* memory, bool aligned);

// Destroys the monitor and, when asked to, frees its memory.
LoadedAreaMonitor* MovementPathManagerAgentLoadedAreaMonitor_scalar_deleting_dtor(LoadedAreaMonitor* monitor, uint32_t flags)
{
    MovementPathManagerAgentLoadedAreaMonitor_dtor(monitor);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, monitor, false);
    }
    return monitor;
}
}   // namespace ns_MovementPathManagerAgentLoadedAreaMonitor_scalar_deleting_dtor

// @f4 0x14253faf0
namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentLoadedAreaMonitor {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6B@
extern const void* const MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent[];
// src: RTTI vtable ??_7MovementPathManagerAgentLoadedAreaMonitor@@6BIMovementPathManagerAgent@@@
extern const void* const MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent[];

// MovementPathManagerAgentLoadedAreaMonitor (src: RTTI), 0x38 bytes
struct MovementPathManagerAgentLoadedAreaMonitor {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
    uint32_t field20;
    char unknown24[0x04];
    uint64_t field28;
    uint64_t field30;
};

// base class constructor
void MovementPathManagerAgent_ctor(MovementPathManagerAgentLoadedAreaMonitor* object);

// src: RTTI (allocates and constructs a MovementPathManagerAgentLoadedAreaMonitor)
MovementPathManagerAgentLoadedAreaMonitor* CreateMovementPathManagerAgentLoadedAreaMonitor()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MovementPathManagerAgentLoadedAreaMonitor* object = static_cast<MovementPathManagerAgentLoadedAreaMonitor*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(MovementPathManagerAgentLoadedAreaMonitor), 0, false));
    if (object) {
        MovementPathManagerAgent_ctor(object);
        object->vtable = MovementPathManagerAgentLoadedAreaMonitor_vftable_MovementAgent;
        object->vtableIMovementPathManagerAgent = MovementPathManagerAgentLoadedAreaMonitor_vftable_IMovementPathManagerAgent;
        object->field20 = 0;
        object->field28 = 0;
        object->field30 = 0;
        return object;
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_Create_MovementPathManagerAgentLoadedAreaMonitor

// @f4 0x14253fb70
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_MovementPathManagerAgentLoadedAreaMonitor {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy_MovementPathManagerAgentLoadedAreaMonitor(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPathManagerAgentLoadedAreaMonitor
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3cf40
namespace ns_init_DEG_15_MovementPathManagerAgentLoadedAreaMonito {
extern float DEG_1_MovementPathManagerAgentLoadedAreaMonito;
extern float real_41700000;
extern float DEG_15_MovementPathManagerAgentLoadedAreaMonito;

void init_DEG_15_MovementPathManagerAgentLoadedAreaMonito()
{
	DEG_15_MovementPathManagerAgentLoadedAreaMonito = real_41700000 * DEG_1_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_init_DEG_15_MovementPathManagerAgentLoadedAreaMonito

// @f4 0x142b3cf60
namespace ns_init_DEG_1_MovementPathManagerAgentLoadedAreaMonito {
extern float DEG_TO_RAD_MovementPathManagerAgentLoadedAreaMonito;
extern float DEG_1_MovementPathManagerAgentLoadedAreaMonito;

void init_DEG_1_MovementPathManagerAgentLoadedAreaMonito()
{
    DEG_1_MovementPathManagerAgentLoadedAreaMonito = DEG_TO_RAD_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_init_DEG_1_MovementPathManagerAgentLoadedAreaMonito

// @f4 0x142b3d0a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentLoadedAreaMonito {
extern float DEG_15_MovementPathManagerAgentLoadedAreaMonito;
extern float fMaxAngleToConsiderForwardC_MovementPathManagerAgentLoadedAreaMonito;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentLoadedAreaMonito()
{
    fMaxAngleToConsiderForwardC_MovementPathManagerAgentLoadedAreaMonito = DEG_15_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPathManagerAgentLoadedAreaMonito

// @f4 0x142b3d0c0
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentLoadedAreaMonito {
extern float DEG_1_MovementPathManagerAgentLoadedAreaMonito;
extern float fSmallAngleS_MovementPathManagerAgentLoadedAreaMonito;

void init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentLoadedAreaMonito()
{
    fSmallAngleS_MovementPathManagerAgentLoadedAreaMonito = DEG_1_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPathManagerAgentLoadedAreaMonito

// @f4 0x142b3d0e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentLoadedAreaMonito {
extern float DEG_1_MovementPathManagerAgentLoadedAreaMonito;
extern float fSmallAngleSpeedS_MovementPathManagerAgentLoadedAreaMonito;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentLoadedAreaMonito()
{
    fSmallAngleSpeedS_MovementPathManagerAgentLoadedAreaMonito = DEG_1_MovementPathManagerAgentLoadedAreaMonito;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPathManagerAgentLoadedAreaMonito

// @f4 0x142c03420
namespace ns_atexit_autoRegisterMovementPathManagerAgentLoadedAreaMonitor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPathManagerAgentLoadedAreaMonitor;

void atexit_autoRegisterMovementPathManagerAgentLoadedAreaMonitor()
{
    autoRegisterMovementPathManagerAgentLoadedAreaMonitor = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementPathManagerAgentLoadedAreaMonitor

// @f4 0x142c03430
namespace ns_atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPathManagerAgentLoadedAreaMonito;
void BSFixedString_dtor(void *object);

void atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementPathManagerAgentLoadedAreaMonito); }
}   // namespace ns_atexit_MovementPathManagerAgentLoadedAreaMonitor_QClassAgentType_typeString
