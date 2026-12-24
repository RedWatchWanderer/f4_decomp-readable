// Functions of shared/tesforms/gameplay/BGSDamageType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1402d0eb0
namespace ns_BGSDamageType_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* BGSDamageType_vftable[];
void TESForm_ctor(Object* apThis);

Object* BGSDamageType_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->pVtable = BGSDamageType_vftable;
	apThis->u1a = 0xc;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace ns_BGSDamageType_ctor

// @f4 0x1402d0f10
namespace ns_BGSDamageType_InitializeData {
struct Object
{
    void BGSDamageType_InitializeData();

    uint8_t unk00[0x20];
    void* first; // 0x20
    void* second; // 0x28
};

// Clears both pointers.
void Object::BGSDamageType_InitializeData()
{
    first = NULL;
    second = NULL;
}
}   // namespace ns_BGSDamageType_InitializeData

// @f4 0x1402d0f30
namespace ns_BGSDamageType_Load {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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
    void MemoryManager_AutoScrapBuffer_ctor_uint64(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    virtual void vf008();
    virtual void vf009();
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
    void SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
};

class ActorValueInfo : public TESForm
{
};

struct OldDamageTypeData
{
    uint32_t m_actorValueIndex;
    uint64_t m_spell;
};

struct DamageTypeData
{
    ActorValueInfo* m_resistValue;  // form ID until InitItem
    uint64_t m_spell;
};

void TESFile_GetChunkDataStructStream_OLD_Data(TESFile* file, OldDamageTypeData* data);     // reads a DNAM from before form version 78
void TESFile_GetChunkDataStructStream_BGSDamageType_Data(TESFile* file, DamageTypeData* data);        // reads a DNAM
ActorValueInfo* ActorValue_RemapActorValueIndex(uint32_t index);                  // actor value by its old index

class BGSDamageType : public TESForm
{
public:
    bool Load(TESFile* file);

    DamageTypeData m_data;  // 20
};

// src: RTTI (BGSDamageType vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSDamageType::Load(TESFile* file)
{
    LoadForm(file);
    SetInitialized(false);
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
        case CHUNK_DNAM:
            if (file->m_formVersion < 0x4e) {
                OldDamageTypeData old;
                old.m_actorValueIndex = 0;
                old.m_spell = 0;
                TESFile_GetChunkDataStructStream_OLD_Data(file, &old);
                ActorValueInfo* resist = ActorValue_RemapActorValueIndex(old.m_actorValueIndex);
                m_data.m_resistValue = (ActorValueInfo*)(uintptr_t)(resist ? resist->m_formID : 0);
                m_data.m_spell = old.m_spell;
            } else {
                TESFile_GetChunkDataStructStream_BGSDamageType_Data(file, &m_data);
            }
            break;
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
}   // namespace ns_BGSDamageType_Load

// @f4 0x1402d1170
namespace ns_BGSDamageType_InitItemImpl {
// src: PC_PDB_2019 0x1402d1170
class TESForm{public:virtual~TESForm();unsigned field8,fieldc,flags,field14;void*field18;bool IsDeleted()const{return(flags>>3)&1;}void*TESForm_GetFile(int);void SetInitialized(bool);};
class MagicItem:public TESForm{};class ActorValueInfo:public TESForm{};void TESForm_AddCompileIndex(unsigned&,void*);TESForm*TESForm_GetFormByNumericID(unsigned);
class BGSDamageType:public TESForm{public:struct Data{ActorValueInfo*actorValue;MagicItem*spell;}kData;virtual void InitItemImpl();};
void BGSDamageType::InitItemImpl(){if(IsDeleted())return;unsigned id=0;if(kData.spell){id=(unsigned)(uintptr_t)kData.spell;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));kData.spell=dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(id));}}if(kData.actorValue){id=(unsigned)(uintptr_t)kData.actorValue;if(id){TESForm_AddCompileIndex(id,TESForm_GetFile(-1));kData.actorValue=dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(id));}}SetInitialized(true);}
}   // namespace ns_BGSDamageType_InitItemImpl

// @f4 0x1402d1300
namespace ns_BGSDamageType_lambda_ab9c63ce_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDamageType_lambda_ab9c63ce_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSDamageType_lambda_ab9c63ce_operator_call

// @f4 0x1402d1380
namespace ns_BGSDamageType_lambda_47dbc4fc_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSDamageType_lambda_47dbc4fc_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSDamageType_lambda_47dbc4fc_operator_call

// @f4 0x1402d1410
namespace ns_BGSDamageType_lambda_99df8461_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSDamageType_lambda_99df8461_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSDamageType_lambda_99df8461_operator_call

// @f4 0x1402d1430
namespace ns_BGSDamageType_lambda_99df8461_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSDamageType_lambda_99df8461_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSDamageType_lambda_99df8461_helper_func_cdecl

// @f4 0x1402d1460
namespace ns_BGSDamageType_lambda_4c6833d9_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDamageType_lambda_4c6833d9_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSDamageType_lambda_4c6833d9_operator_call

// @f4 0x1402d14b0
namespace ns_BGSDamageType_lambda_4c6833d9_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSDamageType_lambda_4c6833d9_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSDamageType_lambda_4c6833d9_helper_func_cdecl

// @f4 0x1402d1510
namespace ns_TESFile_GetChunkDataStructStream_BGSDamageType_Data {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct LoadedRange
{
    int64_t base;
    uint64_t length;
};
struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData_uint(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructStream_BGSDamageType_Data(PluginFile* file, LoadedRange* range)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord buffer;
    buffer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&buffer);

    buffer.reader.cursor = buffer.storage.data;
    buffer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData_uint(file, buffer.storage.data, buffer.storage.size);
    if (loaded)
    {
        int32_t base = 0;
        uint32_t length = 0;
        buffer.reader.ReadWord(&base);
        buffer.reader.ReadWord(&length);
        range->base = base;
        range->length = length;
    }

    BSStreamer_ScrapAllocator_Free(&buffer);
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSDamageType_Data

// @f4 0x1402d1730
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")
namespace ns_TESForm_InitItemTT_MagicItem_TESForm_DefaultFormIDResolver_MagicItem {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_MagicItem_DEFINED
#define F4_FORM_REFERENCE_MagicItem_DEFINED
class MagicItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_MagicItem_TESForm_DefaultFormIDResolver_MagicItem(FormReference<MagicItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<MagicItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_MagicItem_TESForm_DefaultFormIDResolver_MagicItem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_MagicItem_DEFINED")

// @f4 0x1402d17b0
namespace ns_ConcreteFormFactory_BGSDamageType_12_ctor {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(12, this);
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_ctor

// @f4 0x1402d1840
namespace ns_ConcreteFormFactory_BGSDamageType_12_dtor {
class TESForm;
class BGSDamageType;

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
ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(12);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_dtor

// @f4 0x1402d18a0
namespace ns_TESForm_DefaultFormIDResolver_MagicItem_operator_call {
// src: RTTI
class MagicItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a MagicItem.
MagicItem* TESForm_DefaultFormIDResolver_MagicItem_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_MagicItem_operator_call

// @f4 0x1402d18d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSDamageType_12_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* ConcreteFormFactory_BGSDamageType_12_scalar_deleting_dtor(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d1940
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSDamageType;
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

ConcreteFormFactory<BGSDamageType, 12>* ConcreteObjectFormFactory_BGSDamageType_12_118_4_scalar_deleting_dtor(ConcreteFormFactory<BGSDamageType, 12>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSDamageType, 12>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402d19b0
namespace ns_BGSDamageType_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSDamageType, vtable slot 0 is its scalar deleting destructor)
class BGSDamageType
{
public:
	virtual ~BGSDamageType() { TESForm_dtor(this); }

	void* BGSDamageType_scalar_deleting_dtor(unsigned int flags);
};

void* BGSDamageType::BGSDamageType_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSDamageType::~BGSDamageType();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSDamageType_scalar_deleting_dtor

// @f4 0x1402d1a10
namespace ns_ConcreteFormFactory_BGSDamageType_12_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSDamageType_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);

Result1* ConcreteFormFactory_BGSDamageType_12_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x30, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->u1a = 0xc;
	r1->pVtable = BGSDamageType_vftable;
	r1->u20 = 0;
	r1->u28 = 0;
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_Create

// @f4 0x1402d1a80
namespace ns_ConcreteFormFactory_BGSDamageType_12_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSDamageTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xc);
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_GetFormID

// @f4 0x1402d1a90
namespace ns_ConcreteFormFactory_BGSDamageType_12_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSDamageType_12_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSDamageType_12_GetFormName

// @f4 0x1402d1aa0
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSDamageType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSDamageTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectCategory

// @f4 0x1402d1ab0
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectName

// @f4 0x1402d1ac0
namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSDamageType factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(118);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSDamageType_12_118_4_GetObjectType

// @f4 0x1402d1ad0
namespace ns_OLD_Data_LoadFrom {
// src: RTTI
class MagicItem;

namespace BSStreamer
{
	// src: PC_PDB_2019 BSStreamer::ScrapStreamer
	class ScrapStreamer
	{
	public:
		template <class T>
		void Read(T& arValue) const
		{
			unsigned char* bytes = reinterpret_cast<unsigned char*>(&arValue);
			for (unsigned int i = 0; i < sizeof(T); ++i) {
				bytes[i] = *pLoc;
				++pLoc;
			}
		}

		char                         pad00[0x10];
		mutable const unsigned char* pLoc;
	};
}

// src: PC_PDB_2019 OLD_Data
struct OLD_Data
{
	void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);

	int        eResistance;
	MagicItem* pSpell;
};

// src: PC_PDB_2019 0x1402d1ad0
void OLD_Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
	unsigned int uispell = 0;
	int iresistance = 0;
	arStreamer.Read(iresistance);
	arStreamer.Read(uispell);
	eResistance = iresistance;
	pSpell = reinterpret_cast<MagicItem*>(static_cast<unsigned __int64>(uispell));
}
}   // namespace ns_OLD_Data_LoadFrom

// @f4 0x1429c0c10
namespace ns_init_DamageTypePhysical_DO {
extern unsigned char DamageTypePhysical_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DamageTypePhysical_DO();

void init_DamageTypePhysical_DO()
{
    BGSDefaultObject_ctor(DamageTypePhysical_DO, "DamageTypePhysical_DO", 0xc, "Physical damage type form");
    atexit_atonexit(atexit_DamageTypePhysical_DO);
}
}   // namespace ns_init_DamageTypePhysical_DO

// @f4 0x1429c0c50
namespace ns_init_sDamageTypeFactory {
extern void* sDamageTypeFactory;
extern void* ConcreteObjectFormFactory_BGSDamageType_12_118_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sDamageTypeFactory();
int atexit_atonexit(void (*apFunc)());

void init_sDamageTypeFactory()
{
	IFormFactory_RegisterFormFactory(0xc, &sDamageTypeFactory);
	sDamageTypeFactory = ConcreteObjectFormFactory_BGSDamageType_12_118_4_vftable;
	atexit_atonexit(atexit_sDamageTypeFactory);
}
}   // namespace ns_init_sDamageTypeFactory

// @f4 0x142b62540
namespace ns_atexit_DamageTypePhysical_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DamageTypePhysical_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_DamageTypePhysical_DO() { BGSDefaultObject_dtor(&DamageTypePhysical_DO); }
}   // namespace ns_atexit_DamageTypePhysical_DO
