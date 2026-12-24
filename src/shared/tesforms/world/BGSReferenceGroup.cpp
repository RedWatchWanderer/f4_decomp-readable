// Functions of shared/tesforms/world/BGSReferenceGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x14038e040
namespace ns_BGSReferenceGroup_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSReferenceGroup_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSReferenceGroup_lambda_3763db3e_ctor

// @f4 0x14038e060
namespace ns_BGSReferenceGroup_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSReferenceGroup_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSReferenceGroup_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSReferenceGroup_lambda_3763db3e_operator_call

// @f4 0x14038e0a0
namespace ns_BGSReferenceGroup_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char uiValue;
};
extern void* BGSReferenceGroup_vftable[];
void TESForm_ctor(Object* apThis);

Object* BGSReferenceGroup_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSReferenceGroup_vftable;
	apThis->uiValue = 0x8c;
	return apThis;
}
}   // namespace ns_BGSReferenceGroup_ctor

// @f4 0x14038e0f0
namespace ns_BGSReferenceGroup_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint32_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(char* buffer);                             // reads the chunk as a string
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t size, size_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class BGSReferenceGroup : public TESForm
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSReferenceGroup::Load)
bool BGSReferenceGroup::Load(TESFile* file)
{
    LoadForm(file);
    TESForm_SetInitialized(false);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->BGSMod_Template_Items_Load(file);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSReferenceGroup_Load

// @f4 0x14038e2b0
namespace ns_BGSReferenceGroup_InitItemImpl {
// BGSReferenceGroup, virtual function slot 22 (src: pack metadata / RTTI).
struct BGSReferenceGroup {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;

    int TESForm_SetInitialized(bool arg);
    int InitItemImpl();
};

int BGSReferenceGroup::InitItemImpl() {
    uint32_t v = flags >> 3;
    if (v & 1)
        return (int)v;
    return TESForm_SetInitialized(true);
}
}   // namespace ns_BGSReferenceGroup_InitItemImpl

// @f4 0x14038e2d0
namespace ns_BGSReferenceGroup_lambda_88395aee_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSReferenceGroup_lambda_88395aee_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSReferenceGroup_lambda_88395aee_ctor

// @f4 0x14038e2e0
namespace ns_BGSReferenceGroup_lambda_88395aee_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSReferenceGroup_lambda_88395aee_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSReferenceGroup_lambda_88395aee_operator_call

// @f4 0x14038e360
namespace ns_BGSReferenceGroup_lambda_3a8eca26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSReferenceGroup_lambda_3a8eca26_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSReferenceGroup_lambda_3a8eca26_operator_call

// @f4 0x14038e3f0
namespace ns_BGSReferenceGroup_lambda_5e5eb0bb_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSReferenceGroup_lambda_5e5eb0bb_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSReferenceGroup_lambda_5e5eb0bb_operator_call

// @f4 0x14038e440
namespace ns_BGSReferenceGroup_lambda_5e5eb0bb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSReferenceGroup_lambda_5e5eb0bb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSReferenceGroup_lambda_5e5eb0bb_helper_func_cdecl

// @f4 0x14038e4c0
namespace ns_BGSReferenceGroup_lambda_8e2cf827_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSReferenceGroup_lambda_8e2cf827_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSReferenceGroup_lambda_8e2cf827_operator_call

// @f4 0x14038e4e0
namespace ns_BGSReferenceGroup_lambda_8e2cf827_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSReferenceGroup_lambda_8e2cf827_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSReferenceGroup_lambda_8e2cf827_helper_func_cdecl

// @f4 0x14038e510
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_ctor {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(140, this);
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_ctor

// @f4 0x14038e580
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_dtor {
class TESForm;
class BGSReferenceGroup;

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
ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(140);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_dtor

// @f4 0x14038e5e0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceGroup;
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

ConcreteFormFactory<BGSReferenceGroup, 140>* ConcreteFormFactory_BGSReferenceGroup_140_scalar_deleting_dtor(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e650
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceGroup {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceGroup;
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

ConcreteFormFactory<BGSReferenceGroup, 140>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceGroup(ConcreteFormFactory<BGSReferenceGroup, 140>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceGroup, 140>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceGroup
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038e6c0
namespace ns_BGSReferenceGroup_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSReferenceGroup, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceGroup
{
public:
	virtual ~BGSReferenceGroup() { TESForm_dtor(this); }

	void* BGSReferenceGroup_scalar_deleting_dtor(unsigned int flags);
};

void* BGSReferenceGroup::BGSReferenceGroup_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSReferenceGroup::~BGSReferenceGroup();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSReferenceGroup_scalar_deleting_dtor

// @f4 0x14038e720
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_Create {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern const void* const BGSReferenceGroup_vftable;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct BGSReferenceGroup
{
	const void* const* vtable;
	void* unk08;
	uint32_t unk10;
	uint32_t unk14;
	uint16_t unk18;
	uint8_t formType;
	uint8_t unk1B;
	uint32_t unk1C;
};

void TESForm_ctor(BGSReferenceGroup* a_form);

BGSReferenceGroup* ConcreteFormFactory_BGSReferenceGroup_140_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BGSReferenceGroup* form = static_cast<BGSReferenceGroup*>(MemoryManager_Instance_cbuffer.Allocate(sizeof(BGSReferenceGroup), 0, false));
	if (form)
	{
		TESForm_ctor(form);
		form->formType = 0x8C;
		form->vtable = &BGSReferenceGroup_vftable;
		return form;
	}
	return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_Create

// @f4 0x14038e790
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceGroupFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8c);
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_GetFormID

// @f4 0x14038e7a0
namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSReferenceGroup_140_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceGroup_140_GetFormName

// @f4 0x14038e7b0
namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceGroupFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectCategory

// @f4 0x14038e7c0
namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectName

// @f4 0x14038e7d0
namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSReferenceGroup factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSReferenceGroupFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x68);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_GetObjectType

// @f4 0x1429cb090
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSReferenceGroup {
extern unsigned char EmptyIdentifierSC_BGSReferenceGroup[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSReferenceGroup()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSReferenceGroup, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSReferenceGroup

// @f4 0x1429cb0a0
namespace ns_init_sReferenceGroupFactory {
extern void* sReferenceGroupFactory;
extern void* ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sReferenceGroupFactory();
int atexit_atonexit(void (*apFunc)());

void init_sReferenceGroupFactory()
{
	IFormFactory_RegisterFormFactory(0x8c, &sReferenceGroupFactory);
	sReferenceGroupFactory = ConcreteObjectFormFactory_BGSReferenceGroup_140_104_9_vftable;
	atexit_atonexit(atexit_sReferenceGroupFactory);
}
}   // namespace ns_init_sReferenceGroupFactory
