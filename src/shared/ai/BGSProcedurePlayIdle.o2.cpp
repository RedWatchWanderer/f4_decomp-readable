// Functions of shared/ai/BGSProcedurePlayIdle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140012980
namespace ns_lambda_3763db3e_ctor_BGSProcedurePlayIdle {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSProcedurePlayIdle(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSProcedurePlayIdle

// @f4 0x1400129a0
namespace ns_lambda_3763db3e_operator_call_BGSProcedurePlayIdle {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct Node
{
    void* first;
};

struct Holder
{
    Node* m_node;
    void** m_slot;

    bool lambda_3763db3e_operator_call_BGSProcedurePlayIdle(Node* other);
};

bool Holder::lambda_3763db3e_operator_call_BGSProcedurePlayIdle(Node* other)
{
    void* f = reinterpret_cast<void*>(BSTSmartPointerPrivate_IfHelperDummy);
    void* a = m_node->first == nullptr ? nullptr : f;
    void* b = other->first == nullptr ? nullptr : f;
    if (b == a)
        *m_slot = other;
    return *m_slot == nullptr;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSProcedurePlayIdle

// @f4 0x1400129e0
namespace ns_lambda_3917b636_ctor_BGSProcedurePlayIdle {
// Four-byte value wrapper.
struct Value32 {
    uint32_t value;

    Value32& lambda_3917b636_ctor_BGSProcedurePlayIdle(const Value32& other);
};

// Copies the value from another wrapper and returns this one.
Value32& Value32::lambda_3917b636_ctor_BGSProcedurePlayIdle(const Value32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_lambda_3917b636_ctor_BGSProcedurePlayIdle

// @f4 0x1400129f0
namespace ns_lambda_3917b636_operator_call_BGSProcedurePlayIdle {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSProcedurePlayIdle(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSProcedurePlayIdle

// @f4 0x140012a40
namespace ns_lambda_4b841932_operator_call_BGSProcedurePlayIdle {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSProcedurePlayIdle(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSProcedurePlayIdle

// @f4 0x140012a90
namespace ns_BGSProcedurePlayIdle_GetNumParamsExpected {
// BGSProcedurePlayIdle_GetNumParamsExpected: virtual function slot 17 of BGSProcedurePlayIdle; answers with a constant.

int BGSProcedurePlayIdle_GetNumParamsExpected()
{
    return 1;
}
}   // namespace ns_BGSProcedurePlayIdle_GetNumParamsExpected

// @f4 0x140012aa0
namespace ns_BGSProcedurePlayIdle_InitExecState {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitExecState()
{
}
}   // namespace ns_BGSProcedurePlayIdle_InitExecState

// @f4 0x140012ab0
namespace ns_BGSProcedurePlayIdle_InitActorLocation {
// Does nothing (an empty override or callback).
void BGSProcedurePlayIdle_InitActorLocation()
{
}
}   // namespace ns_BGSProcedurePlayIdle_InitActorLocation

// @f4 0x140012ac0
namespace ns_BGSProcedurePlayIdle_Process {
struct Entry {
    char pad[0x300];
    void* f300;
};

struct Out {
    char pad[0x10];
    uint32_t f10;
};

void* TESObjectREFR_GetHandle(void*, void*);
uint32_t Actor_GetProcessLevel(Entry*);
void BGSProcedurePlayIdle_ProcessHigh(void*, void*);

void BGSProcedurePlayIdle_Process(void* a0, void** a1)
{
    void* p0 = a1[0];
    Out* o = (Out*)a1[1];
    Entry* e = *(Entry**)p0;
    char tmp[8];
    void* r = TESObjectREFR_GetHandle(e, tmp);
    o->f10 = *(uint32_t*)r;
    if (e->f300 && Actor_GetProcessLevel(e) <= 1)
        BGSProcedurePlayIdle_ProcessHigh(a0, a1);
}
}   // namespace ns_BGSProcedurePlayIdle_Process

// @f4 0x140012b40
namespace ns_BGSProcedurePlayIdle_InitSDM {
class BGSProcedurePlayIdle; // src: RTTI
class IProcedure;           // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_BSFixedString_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_u_int_u_int64_u_int( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_BSFixedString_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>     ProcedurePlayIdleCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_3;
extern "C" uint64_t      autoRegBGSProcedurePlayIdle;
extern "C" uint32_t      S14_BGSProcedurePlayIdle;
extern "C" void          atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedurePlayIdleFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_3.Assign( "PlayIdle" );

    if ( ( S14_BGSProcedurePlayIdle & 1 ) == 0 )
    {
        S14_BGSProcedurePlayIdle |= 1;
        void* self = new ( &autoRegBGSProcedurePlayIdle )
            AutoRegisterFactory<ProcedurePlayIdleCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int( &crc, BGSProcedureTyped_ProcedureTypeName_3.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_3, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( table );
        }
        new ( &autoRegBGSProcedurePlayIdle ) AutoRegisterCreator<BGSProcedurePlayIdle, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedurePlayIdle_InitSDM_autoRegBGSProcedurePlayIdle );
    }
}
}   // namespace ns_BGSProcedurePlayIdle_InitSDM

// @f4 0x140014020
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePlayIdle {
class IProcedure;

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
//   AutoRegisterFactory<BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterFactory_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x140014070
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedurePlayIdle {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedurePlayIdle(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x1400140c0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedurePlayIdle {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureTyped_scalar_deleting_dtor_BGSProcedurePlayIdle(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x140014120
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdle {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdle(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedurePlayIdle

// @f4 0x140014170
namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_scalar_deleting_dtor {
class IProcedure;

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

// src: RTTI (BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePlayIdle_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_scalar_deleting_dtor

// @f4 0x1400141c0
namespace ns_BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESPickNewIdleEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESPickNewIdleEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_TESPickNewIdleEvent_scalar_deleting_dtor

// @f4 0x140014290
namespace ns_BGSProcedurePlayIdle_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedurePlayIdle, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePlayIdle
{
public:
	virtual ~BGSProcedurePlayIdle() { BGSProcedureBase_dtor(this); }

	void* BGSProcedurePlayIdle_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedurePlayIdle::BGSProcedurePlayIdle_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedurePlayIdle::~BGSProcedurePlayIdle();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedurePlayIdle_scalar_deleting_dtor

// @f4 0x1400142f0
namespace ns_BGSProcedurePlayIdleExecState_scalar_deleting_dtor {
// src: RTTI vtables ??_7BGSProcedurePlayIdleExecState@@6B@, ??_7?$BSTEventSink@UTESPickNewIdleEvent@@@@6B@, ??_7IProcedureTreeExecState@@6B@
class BGSProcedurePlayIdleExecState { public: virtual void f() {} };
struct TESPickNewIdleEvent {};
template<class T> class BSTEventSink { public: virtual void g() {} };
class IProcedureTreeExecState { public: virtual void h() {} };
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);
extern char BGSProcedurePlayIdleExecState_vftable_2;
void TESObjectREFR_Events_UnregisterForPickNewIdleEvent(void* a);

void* BGSProcedurePlayIdleExecState_scalar_deleting_dtor(void* self, uint32_t flags)
{
    ((BGSProcedurePlayIdleExecState*)self)->BGSProcedurePlayIdleExecState::BGSProcedurePlayIdleExecState();
    *(void**)((char*)self + 8) = &BGSProcedurePlayIdleExecState_vftable_2;
    TESObjectREFR_Events_UnregisterForPickNewIdleEvent((char*)self + 8);
    ((BSTEventSink<TESPickNewIdleEvent>*)((char*)self + 8))->BSTEventSink::BSTEventSink();
    ((IProcedureTreeExecState*)self)->IProcedureTreeExecState::IProcedureTreeExecState();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BGSProcedurePlayIdleExecState_scalar_deleting_dtor

// @f4 0x140014410
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Clear {
struct Object
{
    uint8_t unknown000[0x8];
    void* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void BSScrapArrayAllocator_Deallocate(Object* object);

void BSTArray_unsigned_int_BSScrapArrayAllocator_Clear(Object* object, bool release)
{
    if (object->data != NULL)
    {
        if (release)
        {
            BSScrapArrayAllocator_Deallocate(object);
        }
        object->count = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x140014450
namespace ns_ActionOutput_CopyTo {
class C {
public:
    void* f0;
    void* f8;
    int f10;
    char pad14[4];
    void* f18;
    char pad20[8];
    int f28;
};
void BSFixedString_operator_assign_BSFixedString(void* a, void* b);

void ActionOutput_CopyTo(C* src, C* dst)
{
    BSFixedString_operator_assign_BSFixedString(dst, src);
    dst->f10 = src->f10;
    int t = src->f28;
    dst->f18 = src->f18;
    dst->f28 = t;
}
}   // namespace ns_ActionOutput_CopyTo

// @f4 0x140014490
namespace ns_BGSActionData_CopyTo {
class TESObjectREFR;
class BGSAction;
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    virtual ~ActionInput();

protected:
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }

private:
    enum SequenceType : int;
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140014490
void BGSActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace ns_BGSActionData_CopyTo

// @f4 0x140014630
namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Destroy {
class BGSProcedurePlayIdle;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedurePlayIdle* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedurePlayIdle, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePlayIdle_IProcedure_Destroy

// @f4 0x140014650
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_unsigned_int_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_DestructItems

// @f4 0x140014660
namespace ns_BGSActionData_DoIt {
// Always false (a trivial override).
bool BGSActionData_DoIt()
{
    return false;
}
}   // namespace ns_BGSActionData_DoIt

// @f4 0x140014670
namespace ns_ActionInput_GetActionQueue {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int ActionInput_GetActionQueue();
};

int BGSActionData::ActionInput_GetActionQueue() {
    return 0;
}
}   // namespace ns_ActionInput_GetActionQueue

// @f4 0x140014680
namespace ns_ActionInput_GetActorState {
// BGSActionData virtual slot 1: stub that returns zero.
int ActionInput_GetActorState()
{
    return 0;
}
}   // namespace ns_ActionInput_GetActorState

// @f4 0x140014690
namespace ns_ActionInput_GetAnimationSequencer {
// BGSActionData virtual slot 3: stub that returns zero.
int ActionInput_GetAnimationSequencer()
{
    return 0;
}
}   // namespace ns_ActionInput_GetAnimationSequencer

// @f4 0x1400146a0
namespace ns_NiTFlags_unsigned_int_Actor_GetBit {
// NiTFlags_unsigned_int_Actor_GetBit: true if any mask bit is set in the flags dword.
// src: reasoned â€” test/setne pair is a bool bit test.
bool NiTFlags_unsigned_int_Actor_GetBit(int* self, int mask) { return (*self & mask) != 0; }
}   // namespace ns_NiTFlags_unsigned_int_Actor_GetBit

// @f4 0x1400146b0
namespace ns_Actor_GetBit {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
    unsigned int unk80;
    unsigned int unk84;
    unsigned int unk88;
    unsigned int unk8c;
    unsigned int unk90;
    unsigned int unk94;
    unsigned int unk98;
    unsigned int unk9c;
    unsigned int unka0;
    unsigned int unka4;
    unsigned int unka8;
    unsigned int unkac;
    unsigned int unkb0;
    unsigned int unkb4;
    unsigned int unkb8;
    unsigned int unkbc;
    unsigned int unkc0;
    unsigned int unkc4;
    unsigned int unkc8;
    unsigned int unkcc;
    unsigned int unkd0;
    unsigned int unkd4;
    unsigned int unkd8;
    unsigned int unkdc;
    unsigned int unke0;
    unsigned int unke4;
    unsigned int unke8;
    unsigned int unkec;
    unsigned int unkf0;
    unsigned int unkf4;
    unsigned int unkf8;
    unsigned int unkfc;
    unsigned int unk100;
    unsigned int unk104;
    unsigned int unk108;
    unsigned int unk10c;
    unsigned int unk110;
    unsigned int unk114;
    unsigned int unk118;
    unsigned int unk11c;
    unsigned int unk120;
    unsigned int unk124;
    unsigned int unk128;
    unsigned int unk12c;
    unsigned int unk130;
    unsigned int unk134;
    unsigned int unk138;
    unsigned int unk13c;
    unsigned int unk140;
    unsigned int unk144;
    unsigned int unk148;
    unsigned int unk14c;
    unsigned int unk150;
    unsigned int unk154;
    unsigned int unk158;
    unsigned int unk15c;
    unsigned int unk160;
    unsigned int unk164;
    unsigned int unk168;
    unsigned int unk16c;
    unsigned int unk170;
    unsigned int unk174;
    unsigned int unk178;
    unsigned int unk17c;
    unsigned int unk180;
    unsigned int unk184;
    unsigned int unk188;
    unsigned int unk18c;
    unsigned int unk190;
    unsigned int unk194;
    unsigned int unk198;
    unsigned int unk19c;
    unsigned int unk1a0;
    unsigned int unk1a4;
    unsigned int unk1a8;
    unsigned int unk1ac;
    unsigned int unk1b0;
    unsigned int unk1b4;
    unsigned int unk1b8;
    unsigned int unk1bc;
    unsigned int unk1c0;
    unsigned int unk1c4;
    unsigned int unk1c8;
    unsigned int unk1cc;
    unsigned int unk1d0;
    unsigned int unk1d4;
    unsigned int unk1d8;
    unsigned int unk1dc;
    unsigned int unk1e0;
    unsigned int unk1e4;
    unsigned int unk1e8;
    unsigned int unk1ec;
    unsigned int unk1f0;
    unsigned int unk1f4;
    unsigned int unk1f8;
    unsigned int unk1fc;
    unsigned int unk200;
    unsigned int unk204;
    unsigned int unk208;
    unsigned int unk20c;
    unsigned int unk210;
    unsigned int unk214;
    unsigned int unk218;
    unsigned int unk21c;
    unsigned int unk220;
    unsigned int unk224;
    unsigned int unk228;
    unsigned int unk22c;
    unsigned int unk230;
    unsigned int unk234;
    unsigned int unk238;
    unsigned int unk23c;
    unsigned int unk240;
    unsigned int unk244;
    unsigned int unk248;
    unsigned int unk24c;
    unsigned int unk250;
    unsigned int unk254;
    unsigned int unk258;
    unsigned int unk25c;
    unsigned int unk260;
    unsigned int unk264;
    unsigned int unk268;
    unsigned int unk26c;
    unsigned int unk270;
    unsigned int unk274;
    unsigned int unk278;
    unsigned int unk27c;
    unsigned int unk280;
    unsigned int unk284;
    unsigned int unk288;
    unsigned int unk28c;
    unsigned int unk290;
    unsigned int unk294;
    unsigned int unk298;
    unsigned int unk29c;
    unsigned int unk2a0;
    unsigned int unk2a4;
    unsigned int unk2a8;
    unsigned int unk2ac;
    unsigned int unk2b0;
    unsigned int unk2b4;
    unsigned int unk2b8;
    unsigned int unk2bc;
    unsigned int unk2c0;
    unsigned int unk2c4;
    unsigned int unk2c8;
    unsigned int unk2cc;
    unsigned int unk2d0;
};
bool Actor_GetBit(const Record* record, unsigned int mask)
{
    return (record->unk2d0 & mask) != 0;
}
}   // namespace ns_Actor_GetBit

// @f4 0x1400146c0
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedurePlayIdle {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedurePlayIdle();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedurePlayIdle()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedurePlayIdle

// @f4 0x1400146d0
namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedurePlayIdle {
struct ByteEntry
{
    uint8_t value;
    uint8_t pad[23];
};

extern "C" ByteEntry kProcedurePlayIdleParamTypes_0_bRequired[];

class ByteTable
{
public:
    uint8_t BGSProcedureTyped_GetParamRequired_BGSProcedurePlayIdle(uint32_t index);
};

uint8_t ByteTable::BGSProcedureTyped_GetParamRequired_BGSProcedurePlayIdle(uint32_t index)
{
    return kProcedurePlayIdleParamTypes_0_bRequired[index].value;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedurePlayIdle

// @f4 0x1400146f0
namespace ns_Actor_GetShouldRotateToTrack {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetShouldRotateToTrack(Obj* self) { return (self->m_value >> 22) & 1; }
}   // namespace ns_Actor_GetShouldRotateToTrack

// @f4 0x140014700
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedurePlayIdle {
// Shared type-check object for target-selector package data.
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataTargetSelector,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckTargetSelector {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSProcedurePlayIdle();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetSelector::BGSPackageDataTypeCheck_GetTypeName_BGSProcedurePlayIdle()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedurePlayIdle

// @f4 0x140014710
namespace ns_NiAVObject_GetWorldRotate {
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
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* NiAVObject_GetWorldRotate(UnkObject* self) {
    return &self->unk70;
}
}   // namespace ns_NiAVObject_GetWorldRotate

// @f4 0x140014720
namespace ns_NiAVObject_GetWorldTranslate {
// Returns the address of the object's field at offset 0xa0.
// src: reasoned name from the returned address offset
unsigned char* NiAVObject_GetWorldTranslate(unsigned char* object)
{
    return object + 0xa0;
}
}   // namespace ns_NiAVObject_GetWorldTranslate

// @f4 0x140014730
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve {
class BSScrapArrayAllocator {};
void BSTArrayBase_InitialReserve(void* a, void* b, uint32_t c, uint32_t d);

void BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t n)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve((char*)self + 0x18, &f, n, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialReserve

// @f4 0x140014770
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup {
class ScrapHeap;        // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable`  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
bool BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* arFunctor, unsigned int auiReserveSize, unsigned int auiElemSize);

// BSTArray<unsigned int, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct UIntScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArray<unsigned int, BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup(UIntScrapArray* this_, unsigned int aiReserveSize, unsigned int aiInitialSize)
{
    BSTArrayBase* base = &this_->base;
    unsigned int initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;
    base->size = 0;
    ScrapAllocatorFunctor functor;
    functor.pAllocator = &this_->allocator;
    functor.__vftable = (const void*)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    bool result = BSTArrayBase_InitialReserve(base, &functor, aiInitialSize, 4);
    if (result && initial != 0)
        base->size = initial;
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_InitialSetup

// @f4 0x140014820
namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedurePlayIdle {
extern void* kProcedurePlayIdleParamTypes_2[];

void* BGSProcedureTyped_QExpectedParamName_BGSProcedurePlayIdle(unsigned int, unsigned int index)
{
    return kProcedurePlayIdleParamTypes_2[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedurePlayIdle

// @f4 0x140014840
namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedurePlayIdle {
extern void* kProcedurePlayIdleParamTypes_0_pTypeCheck[];

void* BGSProcedureTyped_QExpectedParamType_BGSProcedurePlayIdle(unsigned int, unsigned int index)
{
    return kProcedurePlayIdleParamTypes_0_pTypeCheck[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedurePlayIdle

// @f4 0x140014860
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedurePlayIdle {
struct TestObject
{
    virtual void first() = 0;
    virtual void second() = 0;
};

extern TestObject* kProcedurePlayIdleParamTypes_0_pTypeCheck[];

void BGSProcedureTyped_QExpectedParamTypeName_BGSProcedurePlayIdle(unsigned int, unsigned int index)
{
    kProcedurePlayIdleParamTypes_0_pTypeCheck[(uint64_t)index * 3]->second();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedurePlayIdle

// @f4 0x140014880
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedurePlayIdle {
// src: RTTI vtable ??_7?$BGSPackageDataTypeCheck@VBGSPackageDataTargetSelector@@V1@@@6B@
class BGSPackageDataTargetSelector {};
template<class A, class B> class BGSPackageDataTypeCheck { public: virtual void f() {} };
typedef BGSPackageDataTypeCheck<BGSPackageDataTargetSelector, BGSPackageDataTargetSelector> T;
extern int BGSPackageDataTypeCheck_local_static_guard_4;
extern char atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle;
extern T BGSPackageDataTypeCheck_Instance_3;
void atexit_atonexit(void* a);

void* BGSPackageDataTypeCheck_QInstanceS_BGSProcedurePlayIdle()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_4 & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_4 = BGSPackageDataTypeCheck_local_static_guard_4 | 1;
        BGSPackageDataTypeCheck_Instance_3.BGSPackageDataTypeCheck::BGSPackageDataTypeCheck();
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSProcedurePlayIdle);
    }
    return &BGSPackageDataTypeCheck_Instance_3;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedurePlayIdle

// @f4 0x140014900
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_3;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePlayIdleParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePlayIdleParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_3;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QType

// @f4 0x140014910
namespace ns_BGSTypedItem_BGSProcedurePlayIdleExecState_IProcedureTreeExecState_QType {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName_8;

class BGSProcedurePlayIdleExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSProcedurePlayIdleExecState, IProcedureTreeExecState>::QType() const
{
    return &BGSTypedItem_TypeName_8;
}
}   // namespace ns_BGSTypedItem_BGSProcedurePlayIdleExecState_IProcedureTreeExecState_QType

// @f4 0x140014920
namespace ns_BGSPackageDataPointerTemplate_QTypeS_BGSProcedurePlayIdle {
extern uint8_t kPackageDataTargetSelectorTypeName_2[];

// Returns the address of a static object.
void* BGSPackageDataPointerTemplate_QTypeS_BGSProcedurePlayIdle()
{
    return kPackageDataTargetSelectorTypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QTypeS_BGSProcedurePlayIdle

// @f4 0x140014930
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS {
extern uint8_t BGSProcedureTyped_ProcedureTypeName_3[];

// Returns the address of a static object.
void* BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_3;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePlayIdleParamTypes_QTypeS

// @f4 0x140014940
namespace ns_RandomUnsignedInt_u_int {
namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int aiMax);
}

// src: PC_PDB_2019 0x140014940
unsigned int RandomUnsignedInt(unsigned int aiMax)
{
    return BSRandom::UnsignedInt(aiMax);
}
}   // namespace ns_RandomUnsignedInt_u_int

// @f4 0x140014950
namespace ns_ActionOutput_SetResult {
struct DwordSlot {                    // Q5 debt
    char pad0000[0x10];
    unsigned int value;               // 0x10
};

// Stores the caller's word into the slot.
void ActionOutput_SetResult(DwordSlot* slot, unsigned int value)
{
    slot->value = value;
}
}   // namespace ns_ActionOutput_SetResult

// @f4 0x140014960
namespace ns_ActionOutput_SetSequence {
// Unknown object type: stores two fields, one 64-bit value at 0x18 and one 32-bit value at 0x28.
void ActionOutput_SetSequence(void *obj, uint64_t value18, uint32_t value28)
{
    *(uint64_t *)((char *)obj + 0x18) = value18;
    *(uint32_t *)((char *)obj + 0x28) = value28;
}
}   // namespace ns_ActionOutput_SetSequence

// @f4 0x140014970
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Swap {
struct ElementList
{
    char pad[8];
    uint32_t* elements;
};

void BSTArray_unsigned_int_BSScrapArrayAllocator_Swap(ElementList* self, uint32_t left, uint32_t right)
{
    uint32_t* elements = self->elements;
    uint32_t* leftSlot = &elements[left];
    uint32_t* rightSlot = &elements[right];
    uint32_t value = *leftSlot;
    *leftSlot = *rightSlot;
    *rightSlot = value;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Swap

// @f4 0x140014990
namespace ns_BSTArrayInternal_SwapItems_unsigned_int_4_Swap {
void BSTArrayInternal_SwapItems_unsigned_int_4_Swap(int* apA, int* apB)
{
	int iTmp = *apA;
	*apA = *apB;
	*apB = iTmp;
}
}   // namespace ns_BSTArrayInternal_SwapItems_unsigned_int_4_Swap

// @f4 0x1400149a0
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_begin {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_unsigned_int_BSScrapArrayAllocator_begin(Descriptor* self, void** out)
{
    if (self->count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = self->value;
    return out;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_begin

// @f4 0x1400149c0
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_end {
struct Descriptor
{
    char pad0[8];
    void* value;
    char pad1[8];
    uint32_t count;
};

void** BSTArray_unsigned_int_BSScrapArrayAllocator_end(Descriptor* self, void** out)
{
    uint32_t count = self->count;
    if (count == 0)
    {
        *out = nullptr;
        return out;
    }
    *out = (char*)self->value + (uint64_t)count * 4;
    return out;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_end
