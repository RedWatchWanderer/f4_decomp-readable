// Functions of shared/tesforms/objects/BGSPackIn in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x1402f8e10
namespace ns_BGSPackIn_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* BGSPackIn_vftable[];
void TESForm_ctor(Object* apThis);

Object* BGSPackIn_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSPackIn_vftable;
	apThis->uiValue = 0x8b;
	return apThis;
}
}   // namespace ns_BGSPackIn_ctor

// @f4 0x1402f9020
namespace ns_BGSPackIn_InitItemImpl {
class BGSPackIn;

void TESForm_SetInitialized(BGSPackIn* form, bool enabled);

// src: BGSPackIn vtable and CommonLibF4 TESForm::InitItemImpl.
void InitializePackInItem(BGSPackIn* form)
{
    TESForm_SetInitialized(form, true);
}
}   // namespace ns_BGSPackIn_InitItemImpl

// @f4 0x1402f9030
namespace ns_BGSPackIn_lambda_b27cb0d3_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSPackIn_lambda_b27cb0d3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSPackIn_lambda_b27cb0d3_ctor

// @f4 0x1402f9040
namespace ns_BGSPackIn_lambda_b27cb0d3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSPackIn_lambda_b27cb0d3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSPackIn_lambda_b27cb0d3_operator_call

// @f4 0x1402f90c0
namespace ns_BGSPackIn_lambda_bae68704_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSPackIn_lambda_bae68704_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSPackIn_lambda_bae68704_operator_call

// @f4 0x1402f9150
namespace ns_BGSPackIn_lambda_95130e03_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackIn_lambda_95130e03_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPackIn_lambda_95130e03_operator_call

// @f4 0x1402f91a0
namespace ns_BGSPackIn_lambda_95130e03_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSPackIn_lambda_95130e03_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSPackIn_lambda_95130e03_helper_func_cdecl

// @f4 0x1402f9220
namespace ns_BGSPackIn_lambda_f831c2dc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSPackIn_lambda_f831c2dc_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSPackIn_lambda_f831c2dc_operator_call

// @f4 0x1402f9240
namespace ns_BGSPackIn_lambda_f831c2dc_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSPackIn_lambda_f831c2dc_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSPackIn_lambda_f831c2dc_helper_func_cdecl

// @f4 0x1402f92b0
namespace ns_ConcreteFormFactory_BGSPackIn_139_ctor {
class TESForm;
class BGSPackIn;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSPackIn, 139>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(139, this);
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_ctor

// @f4 0x1402f9320
namespace ns_ConcreteFormFactory_BGSPackIn_139_dtor {
class TESForm;
class BGSPackIn;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(139);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_dtor

// @f4 0x1402f9380
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSPackIn_139_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSPackIn;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSPackIn, 139>* ConcreteFormFactory_BGSPackIn_139_scalar_deleting_dtor(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f93f0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSPackIn;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<BGSPackIn, 139>* ConcreteObjectFormFactory_BGSPackIn_139_103_4_scalar_deleting_dtor(ConcreteFormFactory<BGSPackIn, 139>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSPackIn, 139>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402f9460
namespace ns_BGSPackIn_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSPackIn, vtable slot 0 is its scalar deleting destructor)
class BGSPackIn
{
public:
	virtual ~BGSPackIn() { TESForm_dtor(this); }

	void* BGSPackIn_scalar_deleting_dtor(unsigned int flags);
};

void* BGSPackIn::BGSPackIn_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSPackIn::~BGSPackIn();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSPackIn_scalar_deleting_dtor

// @f4 0x1402f94c0
namespace ns_ConcreteFormFactory_BGSPackIn_139_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSPackIn_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_BGSPackIn_139_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0x8b;
	r1->pVtable = BGSPackIn_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_Create

// @f4 0x1402f9530
namespace ns_ConcreteFormFactory_BGSPackIn_139_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetPackInFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8b);
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_GetFormID

// @f4 0x1402f9540
namespace ns_ConcreteFormFactory_BGSPackIn_139_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSPackIn_139_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSPackIn_139_GetFormName

// @f4 0x1402f9550
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSPackIn factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetPackInFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectCategory

// @f4 0x1402f9560
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectName

// @f4 0x1402f9570
namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSPackIn factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(103);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSPackIn_139_103_4_GetObjectType

// @f4 0x1429c21e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackIn {
extern unsigned char EmptyIdentifierSC_BGSPackIn[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackIn()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSPackIn, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSPackIn

// @f4 0x1429c21f0
namespace ns_init_sPackInFactory {
extern void* sPackInFactory;
extern void* ConcreteObjectFormFactory_BGSPackIn_139_103_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sPackInFactory();
int atexit_atonexit(void (*apFunc)());

void init_sPackInFactory()
{
	IFormFactory_RegisterFormFactory(0x8b, &sPackInFactory);
	sPackInFactory = ConcreteObjectFormFactory_BGSPackIn_139_103_4_vftable;
	atexit_atonexit(atexit_sPackInFactory);
}
}   // namespace ns_init_sPackInFactory
