// Functions of shared/magic/ScrollItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14007c770
namespace ns_ScrollItem_ctor {
extern "C" void SpellItem_ctor(void* self);
extern "C" void BGSModelMaterialSwap_ctor(void* self);
extern "C" void BGSDestructibleObjectForm_ctor(void* self);
extern "C" void BGSPickupPutdownSounds_ctor(void* self);
extern "C" void TESWeightForm_ctor(void* self);
extern "C" void TESValueForm_ctor(void* self);
extern "C" void SpellItem_InitializeData(void* self);

extern "C" void* ScrollItem_vftable_TESBoundObject;
extern "C" void* ScrollItem_vftable_TESFullName;
extern "C" void* ScrollItem_vftable_BaseFormComponent;
extern "C" void* ScrollItem_vftable_IKeywordFormBase;
extern "C" void* ScrollItem_vftable_BGSEquipType;
extern "C" void* ScrollItem_vftable_BGSMenuDisplayObject;
extern "C" void* ScrollItem_vftable_TESDescription;
extern "C" void* ScrollItem_vftable_BGSModelMaterialSwap;
extern "C" void* ScrollItem_vftable_BGSDestructibleObjectForm;
extern "C" void* ScrollItem_vftable_BGSPickupPutdownSounds;
extern "C" void* ScrollItem_vftable_TESWeightForm;
extern "C" void* ScrollItem_vftable_TESValueForm;

struct Cls {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x4d];
    uint8_t unk68[0x10];
    uint8_t unk78[0x8];
    uint8_t unk80[0x50];
    uint8_t unk_d0[0x10];
    uint8_t unk_e0[0x10];
    uint8_t unk_f0[0x40];
    uint8_t unk130[0x40];
    uint8_t unk170[0x10];
    uint8_t unk180[0x18];
    uint8_t unk198[0x10];
    uint8_t unk1a8[0x8];
};

extern "C" Cls* ScrollItem_ctor(Cls* self)
{
    SpellItem_ctor(self);
    BGSModelMaterialSwap_ctor(&self->unk130);
    BGSDestructibleObjectForm_ctor(&self->unk170);
    BGSPickupPutdownSounds_ctor(&self->unk180);
    TESWeightForm_ctor(&self->unk198);
    TESValueForm_ctor(&self->unk1a8);
    *reinterpret_cast<void**>(self) = &ScrollItem_vftable_TESBoundObject;
    self->unk1a = 0x1a;
    *reinterpret_cast<void**>(&self->unk68) = &ScrollItem_vftable_TESFullName;
    *reinterpret_cast<void**>(&self->unk78) = &ScrollItem_vftable_BaseFormComponent;
    *reinterpret_cast<void**>(&self->unk80) = &ScrollItem_vftable_IKeywordFormBase;
    *reinterpret_cast<void**>(&self->unk_d0) = &ScrollItem_vftable_BGSEquipType;
    *reinterpret_cast<void**>(&self->unk_e0) = &ScrollItem_vftable_BGSMenuDisplayObject;
    *reinterpret_cast<void**>(&self->unk_f0) = &ScrollItem_vftable_TESDescription;
    *reinterpret_cast<void**>(&self->unk130) = &ScrollItem_vftable_BGSModelMaterialSwap;
    *reinterpret_cast<void**>(&self->unk170) = &ScrollItem_vftable_BGSDestructibleObjectForm;
    *reinterpret_cast<void**>(&self->unk180) = &ScrollItem_vftable_BGSPickupPutdownSounds;
    *reinterpret_cast<void**>(&self->unk198) = &ScrollItem_vftable_TESWeightForm;
    *reinterpret_cast<void**>(&self->unk1a8) = &ScrollItem_vftable_TESValueForm;
    SpellItem_InitializeData(self);
    return self;
}
}   // namespace ns_ScrollItem_ctor

// @f4 0x14007c8a0
namespace ns_ScrollItem_GetSkillUsageData {
// Always false (a trivial override).
bool ScrollItem_GetSkillUsageData()
{
    return false;
}
}   // namespace ns_ScrollItem_GetSkillUsageData

// @f4 0x14007c8b0
namespace ns_ScrollItem_InitItemImpl {
struct Object {
    uint8_t unk00[0x10];
    uint32_t flags;
};

void SpellItem_InitItemImpl(Object* object);

// Runs the update unless the object is marked to skip it.
void ScrollItem_InitItemImpl(Object* object)
{
    bool skip = (object->flags >> 3) & 1;
    if (!skip)
        SpellItem_InitItemImpl(object);
}
}   // namespace ns_ScrollItem_InitItemImpl

// @f4 0x14007c8d0
namespace ns_ScrollItem_GetSpellType {
class ScrollItem;

unsigned int ScrollItem_GetSpellType(const ScrollItem*)
{
    return 0xdu;
}
}   // namespace ns_ScrollItem_GetSpellType

// @f4 0x14007c8e0
namespace ns_ScrollItem_GetCastingType {
class ScrollItem;

unsigned int ScrollItem_GetCastingType(const ScrollItem*)
{
    return 0x1u;
}
}   // namespace ns_ScrollItem_GetCastingType

// @f4 0x14007c8f0
namespace ns_ScrollItem_GetAssociatedSkill {
// Returns zero.
int ScrollItem_GetAssociatedSkill()
{
    return 0;
}
}   // namespace ns_ScrollItem_GetAssociatedSkill

// @f4 0x14007c900
namespace ns_ScrollItem_LoadMagicItemChunk {
class ScrollItemBase
{
public:
	virtual ~ScrollItemBase();
	uint8_t unk08[0x128];
};

class TESModel
{
public:
	virtual ~TESModel();
	uint8_t unk08[0x28];
	uint64_t materialSwap;
	float colorRemapIndex;
	uint32_t unk3c;
};

class BGSDestructibleObjectForm
{
public:
	virtual ~BGSDestructibleObjectForm();
	void* data;
};

class ScrollItem : public ScrollItemBase, public TESModel, public BGSDestructibleObjectForm
{
public:
	uint64_t unk180;
	uint64_t pickupSound;
	uint64_t putdownSound;
};

void SpellItem_LoadMagicItemChunk(ScrollItem* item, void* file, int32_t chunk);
void TESFile_GetChunkData_uint(void* file, void* buffer, uint32_t size);
void TESForm_LoadData(ScrollItem* item, void* file, uint32_t unused0, uint32_t unused1);
void BGSDestructibleObjectForm_LoadChunk(BGSDestructibleObjectForm* destructible, void* file);
void TESModel_LoadModelChunk(TESModel* model, void* file);

// Loads one record chunk of a scroll.
void ScrollItem_LoadMagicItemChunk(ScrollItem* item, void* file, int32_t chunk)
{
	SpellItem_LoadMagicItemChunk(item, file, chunk);
	switch (chunk)
	{
	case 'CDOM':
		{
			float remap = 0.0f;
			TESFile_GetChunkData_uint(file, &remap, 4);
			static_cast<TESModel*>(item)->colorRemapIndex = remap;
		}
		break;
	case 'ATAD':
		TESForm_LoadData(item, file, 0, 0);
		break;
	case 'CMAD':
	case 'DTSD':
	case 'TSED':
		BGSDestructibleObjectForm_LoadChunk(static_cast<BGSDestructibleObjectForm*>(item), file);
		break;
	case 'LDOM':
	case 'DDOM':
	case 'DSOM':
	case 'TDOM':
		TESModel_LoadModelChunk(static_cast<TESModel*>(item), file);
		break;
	case 'SDOM':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData_uint(file, &formID, 4);
			static_cast<TESModel*>(item)->materialSwap = formID;
		}
		break;
	case 'MANZ':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData_uint(file, &formID, 4);
			item->putdownSound = formID;
		}
		break;
	case 'MANY':
		{
			uint32_t formID = 0;
			TESFile_GetChunkData_uint(file, &formID, 4);
			item->pickupSound = formID;
		}
		break;
	}
}
}   // namespace ns_ScrollItem_LoadMagicItemChunk

// @f4 0x14007cb80
namespace ns_ScrollItem_lambda_fec70dff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ScrollItem_lambda_fec70dff_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ScrollItem_lambda_fec70dff_operator_call

// @f4 0x14007cc00
namespace ns_ScrollItem_lambda_123104b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ScrollItem_lambda_123104b1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ScrollItem_lambda_123104b1_operator_call

// @f4 0x14007cc90
namespace ns_ScrollItem_lambda_8fe6ef03_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ScrollItem_lambda_8fe6ef03_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ScrollItem_lambda_8fe6ef03_operator_call

// @f4 0x14007ccb0
namespace ns_ScrollItem_lambda_8fe6ef03_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ScrollItem_lambda_8fe6ef03_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ScrollItem_lambda_8fe6ef03_helper_func_cdecl

// @f4 0x14007cce0
namespace ns_ScrollItem_lambda_e1f14d73_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScrollItem_lambda_e1f14d73_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ScrollItem_lambda_e1f14d73_operator_call

// @f4 0x14007cd30
namespace ns_ScrollItem_lambda_e1f14d73_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ScrollItem_lambda_e1f14d73_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ScrollItem_lambda_e1f14d73_helper_func_cdecl

// @f4 0x14007cd90
namespace ns_ConcreteFormFactory_ScrollItem_26_ctor {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<ScrollItem, 26>; registers the named form factory.
template <>
ConcreteFormFactory<ScrollItem, 26>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(26, this);
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_ctor

// @f4 0x14007cdc0
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_ctor {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the ScrollItem object factory specialization.
template <>
ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<ScrollItem, 26>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_ctor

// @f4 0x14007ce00
namespace ns_ConcreteFormFactory_ScrollItem_26_dtor {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<ScrollItem, 26>; unregisters the form factory.
template <>
ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(26);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_dtor

// @f4 0x14007ce30
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_dtor {
class ScrollItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the ScrollItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<ScrollItem, 26, 100, 9>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_dtor

// @f4 0x14007ce60
namespace ns_ScrollItem_dtor {
// Callees: cleanup routines of the embedded subobjects, then a shared routine on the whole object.
void TESValueForm_dtor(void* subobject);
void TESWeightForm_dtor(void* subobject);
void BGSPickupPutdownSounds_dtor(void* subobject);
void BGSDestructibleObjectForm_dtor(void* subobject);
void BGSModelMaterialSwap_dtor(void* subobject);
void SpellItem_dtor(void* object);

// Destroys the subobjects stored at fixed offsets of the object and then tail-calls the object's base routine.
void ScrollItem_dtor(char* self) {
    TESValueForm_dtor(self + 0x1a8);
    TESWeightForm_dtor(self + 0x198);
    BGSPickupPutdownSounds_dtor(self + 0x180);
    BGSDestructibleObjectForm_dtor(self + 0x170);
    BGSModelMaterialSwap_dtor(self + 0x130);
    return SpellItem_dtor(self);
}
}   // namespace ns_ScrollItem_dtor

// @f4 0x14007cf40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_ScrollItem_26_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class ScrollItem;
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

ConcreteFormFactory<ScrollItem, 26>* ConcreteFormFactory_ScrollItem_26_scalar_deleting_dtor(ConcreteFormFactory<ScrollItem, 26>* object, unsigned int flags)
{
    object->ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007cfb0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class ScrollItem;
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

ConcreteFormFactory<ScrollItem, 26>* ConcreteObjectFormFactory_ScrollItem_26_100_9_scalar_deleting_dtor(ConcreteFormFactory<ScrollItem, 26>* object, unsigned int flags)
{
    object->ConcreteFormFactory<ScrollItem, 26>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007d020
namespace ns_ScrollItem_scalar_deleting_dtor {
extern "C" void TESValueForm_dtor(void*);
extern "C" void TESWeightForm_dtor(void*);
extern "C" void BGSPickupPutdownSounds_dtor(void*);
extern "C" void BGSDestructibleObjectForm_dtor(void*);
extern "C" void BGSModelMaterialSwap_dtor(void*);
extern "C" void SpellItem_dtor(void*);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, int c);

struct S { char pad[0x200]; };

void* ScrollItem_scalar_deleting_dtor(S* self, uint32_t flags)
{
    TESValueForm_dtor((char*)self + 0x1a8);
    TESWeightForm_dtor((char*)self + 0x198);
    BGSPickupPutdownSounds_dtor((char*)self + 0x180);
    BGSDestructibleObjectForm_dtor((char*)self + 0x170);
    BGSModelMaterialSwap_dtor((char*)self + 0x130);
    SpellItem_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ScrollItem_scalar_deleting_dtor

// @f4 0x14007d0c0
namespace ns_ConcreteFormFactory_ScrollItem_26_Create {
class MemoryManager;
class ScrollItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern ScrollItem* ScrollItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)> {
public:
    virtual ScrollItem* Create();
};

// src: RTTI identifies the form factory specialization.
ScrollItem* ConcreteFormFactory<ScrollItem, static_cast<ENUM_FORM_ID>(26)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1b8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return ScrollItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_Create

// @f4 0x14007d110
namespace ns_SpellItem_GetChunkID {
class ScrollItem;

unsigned int SpellItem_GetChunkID(const ScrollItem*)
{
    return 0x54495053u;
}
}   // namespace ns_SpellItem_GetChunkID

// @f4 0x14007d120
namespace ns_SpellItem_GetData_ScrollItem {
struct Obj { char m_pad[1]; };
Obj* SpellItem_GetData_ScrollItem(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace ns_SpellItem_GetData_ScrollItem

// @f4 0x14007d130
namespace ns_SpellItem_GetData_ScrollItem_2 {
struct Obj { char m_pad[1]; };
Obj* SpellItem_GetData_ScrollItem_2(Obj* self) { return (Obj*)((char*)self + 0x108); }
}   // namespace ns_SpellItem_GetData_ScrollItem_2

// @f4 0x14007d140
namespace ns_SpellItem_GetDataSize {
class ScrollItem;

unsigned int SpellItem_GetDataSize(const ScrollItem*)
{
    return 0x28u;
}
}   // namespace ns_SpellItem_GetDataSize

// @f4 0x14007d150
namespace ns_SpellItem_GetDelivery {
struct Obj {
    char m_pad[0x11c];
    int m_value;
};

int SpellItem_GetDelivery(Obj* self) { return self->m_value; }
}   // namespace ns_SpellItem_GetDelivery

// @f4 0x14007d160
namespace ns_SpellItem_GetFixedCastDuration {
struct S {
    virtual int f0();
    virtual int f1();
    virtual int f2();
    virtual int f3();
    virtual int f4();
    virtual int f5();
    virtual int f6();
    virtual int f7();
    virtual int f8();
    virtual int f9();
    virtual int f10();
    virtual int f11();
    virtual int f12();
    virtual int f13();
    virtual int f14();
    virtual int f15();
    virtual int f16();
    virtual int f17();
    virtual int f18();
    virtual int f19();
    virtual int f20();
    virtual int f21();
    virtual int f22();
    virtual int f23();
    virtual int f24();
    virtual int f25();
    virtual int f26();
    virtual int f27();
    virtual int f28();
    virtual int f29();
    virtual int f30();
    virtual int f31();
    virtual int f32();
    virtual int f33();
    virtual int f34();
    virtual int f35();
    virtual int f36();
    virtual int f37();
    virtual int f38();
    virtual int f39();
    virtual int f40();
    virtual int f41();
    virtual int f42();
    virtual int f43();
    virtual int f44();
    virtual int f45();
    virtual int f46();
    virtual int f47();
    virtual int f48();
    virtual int f49();
    virtual int f50();
    virtual int f51();
    virtual int f52();
    virtual int f53();
    virtual int f54();
    virtual int f55();
    virtual int f56();
    virtual int f57();
    virtual int f58();
    virtual int f59();
    virtual int f60();
    virtual int f61();
    virtual int f62();
    virtual int f63();
    virtual int f64();
    virtual int f65();
    virtual int f66();
    virtual int f67();
    virtual int f68();
    virtual int f69();
    virtual int f70();
    virtual int f71();
    virtual int f72();
    virtual int f73();
    virtual int f74();
    virtual int f75();
    virtual int f76();
    virtual int f77();
    virtual int f78();
    virtual int f79();
    virtual int f80();
    virtual int f81();
    virtual int f82();
    virtual int f83();
    virtual int f84();
    virtual int f85();
    virtual int f86();
    virtual int f87();
    virtual int f88();
    virtual int f89();
    virtual int f90();
    virtual int f91();
    virtual int f92();
    virtual int f93();
    virtual int f94();
    virtual int f95();
    virtual int f96();
    virtual int f97();
    virtual int f98();
    virtual int f99();
    virtual int f100();
    virtual int f101();
    virtual int f102();
    virtual int f103();
    virtual int f104();
    virtual int f105();
    char pad[0x120 - 8];
    float value;
};

float SpellItem_GetFixedCastDuration(S* self)
{
    if (self->f105() == 2)
        return self->value;
    return 0.0f;
}
}   // namespace ns_SpellItem_GetFixedCastDuration

// @f4 0x14007d190
namespace ns_ConcreteFormFactory_ScrollItem_26_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetScrollItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1a);
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_GetFormID

// @f4 0x14007d1a0
namespace ns_ConcreteFormFactory_ScrollItem_26_GetFormName {
// src: RTTI ?$ConcreteFormFactory@VScrollItem@@$0BK@, virtual slot 2 of the
// concrete form factory instantiated for ScrollItem; it hands back the form it
// created, held in the pointer at offset 8.
struct ConcreteFormFactoryScrollItem
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_ScrollItem_26_GetFormName(ConcreteFormFactoryScrollItem *self)
{
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_ScrollItem_26_GetFormName

// @f4 0x14007d1b0
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: ScrollItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetScrollItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectCategory

// @f4 0x14007d1c0
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectName {
struct StoredPointer {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectName(StoredPointer* self)
{
    return self->value;
}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectName

// @f4 0x14007d1d0
namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, ScrollItem factory object-type template argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(100);
}
}   // namespace ns_ConcreteObjectFormFactory_ScrollItem_26_100_9_GetObjectType

// @f4 0x14007d1e0
namespace ns_SpellItem_Data_QCastDuration {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x18.
struct FloatValueAt18 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float value18;
};

// Returns the float at offset 0x18.
float SpellItem_Data_QCastDuration(FloatValueAt18* self)
{
    return self->value18;
}
}   // namespace ns_SpellItem_Data_QCastDuration

// @f4 0x14007d1f0
namespace ns_SpellItem_Data_QDelivery {
// Returns the 32-bit field at offset 0x14 of the object.
int SpellItem_Data_QDelivery(int* object)
{
    return object[5];
}
}   // namespace ns_SpellItem_Data_QDelivery

// @f4 0x1429a5b90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem

// @f4 0x1429a5ba0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem

// @f4 0x1429a5bb0
namespace ns_init_sScrollItemFactory {
extern void* sScrollItemFactory;
extern void* ConcreteObjectFormFactory_ScrollItem_26_100_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sScrollItemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sScrollItemFactory()
{
	IFormFactory_RegisterFormFactory(0x1a, &sScrollItemFactory);
	sScrollItemFactory = ConcreteObjectFormFactory_ScrollItem_26_100_9_vftable;
	atexit_atonexit(atexit_sScrollItemFactory);
}
}   // namespace ns_init_sScrollItemFactory

// @f4 0x142b541e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ScrollItem

// @f4 0x142b541f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ScrollItem
