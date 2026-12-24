// Functions of shared/tesforms/world/TESClimate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140398910
namespace ns_TESClimate_dtor {
extern "C" void TESForm_ClearData(void* self);
extern "C" void TESTexture_dtor(void* self);
extern "C" void TESWeatherList_dtor(void* self);
extern "C" void TESModel_dtor(void* self);
extern "C" void TESForm_dtor(void* self);
extern "C" void* TESClimate_vftable;

struct TESClimate {
    void* vtable;
    uint8_t unk08[0x18];
    uint8_t unk20[0x30];
    uint8_t unk50[0x30];
    uint8_t unk80[0x10];
};

extern "C" void TESClimate_dtor(TESClimate* self)
{
    self->vtable = &TESClimate_vftable;
    TESForm_ClearData(self);
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x80;
    int edi = 1;
    do {
        rbx -= 0x10;
        TESTexture_dtor(rbx);
        --edi;
    } while (edi >= 0);
    TESWeatherList_dtor(reinterpret_cast<uint8_t*>(self) + 0x50);
    TESModel_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    TESForm_dtor(self);
}
}   // namespace ns_TESClimate_dtor

// @f4 0x140398980
namespace ns_TESClimate_InitializeData {
struct ClimateMoonFlags {
  uint8_t moons : 2;
  uint8_t phaseLength : 4;
  uint8_t extraFlags : 2;
};
// src: RTTI for TESClimate, reasoned reset of packed timing and moon settings.
void ResetClimateTiming(void *climate) {
  uint8_t *data = static_cast<uint8_t *>(climate);
  *reinterpret_cast<uint32_t *>(data + 0x80) = 0;
  *reinterpret_cast<uint16_t *>(data + 0x84) = 0;
  ClimateMoonFlags *moon = reinterpret_cast<ClimateMoonFlags *>(data + 0x85);
  moon->phaseLength = 0;
  moon->moons = 3;
}
}   // namespace ns_TESClimate_InitializeData

// @f4 0x1403989b0
namespace ns_TESClimate_Load {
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
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_GNAM = 0x4D414E47,
    CHUNK_WLST = 0x54534C57,
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_INAM = 0x4D414E49,
    CHUNK_JNAM = 0x4D414E4A,
    CHUNK_KNAM = 0x4D414E4B,
    CHUNK_LNAM = 0x4D414E4C,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_NNAM = 0x4D414E4E,
    CHUNK_ONAM = 0x4D414E4F,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool GetChunkData(void* buffer, uint32_t size);             // reads the current chunk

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

class TESModel
{
public:
    virtual ~TESModel();
    void LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void LoadTextureChunk(TESFile* file);                            // loads the texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESClimate;

struct WeatherList
{
    void TESWeatherList_LoadWeatherListChunk(TESFile* file, TESClimate* climate);      // loads WLST

    uint8_t pad00[0x10];
};

struct ClimateTiming
{
    uint8_t m_values[6];
};

class Sky
{
public:
    uint8_t pad000[0x40];
    TESClimate* m_currentClimate;   // 40
    uint8_t pad048[0x394 - 0x48];
    uint32_t m_flags;               // 394
};

Sky* Sky_GetInstance();                                             // Sky singleton

class TESClimate : public TESForm
{
public:
    bool Load(TESFile* file);

    TESModel m_skyModel;            // 20
    WeatherList m_weathers;         // 50
    TESTexture m_textures[2];       // 60 sun, glare
    ClimateTiming m_timing;         // 80
};

// src: RTTI (TESClimate vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool TESClimate::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x3a)
        return false;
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
        case CHUNK_MODL:
            m_skyModel.LoadModelChunk(file);
            break;
        // texture chunks FNAM..PNAM by index; only the sun (FNAM) and glare (GNAM) slots exist
        case CHUNK_FNAM:
        case CHUNK_GNAM:
        case CHUNK_HNAM:
        case CHUNK_INAM:
        case CHUNK_JNAM:
        case CHUNK_KNAM:
        case CHUNK_LNAM:
        case CHUNK_MNAM:
        case CHUNK_NNAM:
        case CHUNK_ONAM:
        case CHUNK_PNAM: {
            const int index = chunk - CHUNK_FNAM;
            if (index < 2)
                m_textures[index].LoadTextureChunk(file);
            break;
        }
        case CHUNK_WLST:
            m_weathers.TESWeatherList_LoadWeatherListChunk(file, this);
            break;
        case CHUNK_TNAM:
            file->GetChunkData(&m_timing, sizeof(m_timing));
            if (this == Sky_GetInstance()->m_currentClimate)
                Sky_GetInstance()->m_flags |= 0x7e00;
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
    SetInitialized(true);
    return true;
}
}   // namespace ns_TESClimate_Load

// @f4 0x140398e70
namespace ns_TESClimate_lambda_8c668313_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESClimate_lambda_8c668313_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESClimate_lambda_8c668313_operator_call

// @f4 0x140398ef0
namespace ns_TESClimate_lambda_a17de265_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESClimate_lambda_a17de265_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESClimate_lambda_a17de265_operator_call

// @f4 0x140398f80
namespace ns_TESClimate_lambda_3509b4ac_operator_call {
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

bool TESClimate_lambda_3509b4ac_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESClimate_lambda_3509b4ac_operator_call

// @f4 0x140398fd0
namespace ns_TESClimate_lambda_3509b4ac_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESClimate_lambda_3509b4ac_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESClimate_lambda_3509b4ac_helper_func_cdecl

// @f4 0x140399050
namespace ns_TESClimate_lambda_38672536_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESClimate_lambda_38672536_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESClimate_lambda_38672536_operator_call

// @f4 0x140399070
namespace ns_TESClimate_lambda_38672536_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESClimate_lambda_38672536_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESClimate_lambda_38672536_helper_func_cdecl

// @f4 0x1403990c0
namespace ns_ConcreteFormFactory_TESClimate_58_ctor {
class TESForm;
class TESClimate;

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
ConcreteFormFactory<TESClimate, 58>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(58, this);
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_ctor

// @f4 0x140399140
namespace ns_BSSimpleList_WeatherEntry_dtor {
void BSSimpleList_WeatherEntry_RemoveAll(void*, int, int);

void BSSimpleList_WeatherEntry_dtor(void* apArg1)
{
    BSSimpleList_WeatherEntry_RemoveAll(apArg1, 0, 0);
}
}   // namespace ns_BSSimpleList_WeatherEntry_dtor

// @f4 0x140399150
namespace ns_ConcreteFormFactory_TESClimate_58_dtor {
class TESForm;
class TESClimate;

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
ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(58);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_dtor

// @f4 0x1403991b0
namespace ns_BSSimpleList_WeatherEntry_scalar_deleting_dtor {
// Manager object and its lock/state field shared with the allocator used below.
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSSimpleList_WeatherEntry_RemoveAll(void* object, void* context, void* callback);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Releases an object: clears it, then, when the release flag is set, returns the
// memory to the shared manager allocator and surfaces the object pointer.
void* BSSimpleList_WeatherEntry_scalar_deleting_dtor(void* object, int flags)
{
    BSSimpleList_WeatherEntry_RemoveAll(object, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_WeatherEntry_scalar_deleting_dtor

// @f4 0x140399210
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESClimate_58_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESClimate;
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

ConcreteFormFactory<TESClimate, 58>* ConcreteFormFactory_TESClimate_58_scalar_deleting_dtor(ConcreteFormFactory<TESClimate, 58>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESClimate, 58>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140399280
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESClimate_58_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESClimate; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESClimate(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESClimate_58_vftable;
    IFormFactory_UnregisterFormFactory(58);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_scalar_deleting_dtor

// @f4 0x1403992f0
namespace ns_TESClimate_scalar_deleting_dtor {
struct TESClimate;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESClimate_dtor(TESClimate* climate);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

TESClimate* TESClimate_scalar_deleting_dtor(TESClimate* climate, uint32_t deleteFlags)
{
    TESClimate_dtor(climate);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, climate, false);
    }
    return climate;
}
}   // namespace ns_TESClimate_scalar_deleting_dtor

// @f4 0x140399350
namespace ns_BSSimpleList_WeatherEntry_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_WeatherEntry_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_WeatherEntry_AddHead

// @f4 0x1403993f0
namespace ns_ConcreteFormFactory_TESClimate_58_Create {
class MemoryManager;
class TESClimate;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESClimate* TESClimate_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESClimate, static_cast<ENUM_FORM_ID>(58)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESClimate* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESClimate* ConcreteFormFactory<TESClimate, static_cast<ENUM_FORM_ID>(58)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x88;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESClimate_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_Create

// @f4 0x140399450
namespace ns_ConcreteFormFactory_TESClimate_58_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESClimateFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3a);
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_GetFormID

// @f4 0x140399460
namespace ns_ConcreteFormFactory_TESClimate_58_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESClimate_58_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESClimate_58_GetFormName

// @f4 0x140399470
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESClimateFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectCategory

// @f4 0x140399480
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectName

// @f4 0x140399490
namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESClimate factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESClimateFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x38);
}
}   // namespace ns_ConcreteObjectFormFactory_TESClimate_58_56_7_GetObjectType

// @f4 0x1403994a0
namespace ns_Sky_InvalidateCachedValues {
struct Object
{
    void Sky_InvalidateCachedValues();

    uint8_t unk00[0x394];
    uint32_t flags; // 0x394
};

// Sets flag 0x7e00.
void Object::Sky_InvalidateCachedValues()
{
    flags |= 0x7e00;
}
}   // namespace ns_Sky_InvalidateCachedValues

// @f4 0x1403994b0
namespace ns_BSSimpleList_WeatherEntry_RemoveAll {
struct MemoryManager;
struct ChainNode;

typedef void (*NodeVisitor)(ChainNode* node, void* context);

// A singly linked chain node: only the link at offset 8 is used here.
struct ChainNode
{
    ChainNode* head;
    ChainNode* next;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t flags);

inline void FreeNode(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

void BSSimpleList_WeatherEntry_RemoveAll(ChainNode* chain, NodeVisitor visitor, void* context);

// Walks the chain from its first link, passing each link to the visitor (or destroying it when there is none).
void BSSimpleList_WeatherEntry_RemoveAll(ChainNode* chain, NodeVisitor visitor, void* context)
{
    if (chain->next)
    {
        do
        {
            ChainNode* following = chain->next->next;
            chain->next->next = 0;
            if (visitor)
            {
                visitor(chain->next, context);
            }
            else
            {
                ChainNode* node = chain->next;
                if (node)
                {
                    BSSimpleList_WeatherEntry_RemoveAll(node, 0, 0);
                    FreeNode(node);
                }
            }
            chain->next = following;
        } while (chain->next);
    }
    chain->head = 0;
}
}   // namespace ns_BSSimpleList_WeatherEntry_RemoveAll

// @f4 0x1429cb2b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate

// @f4 0x1429cb2e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESClimate {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESClimate()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESClimate

// @f4 0x1429cb2f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate

// @f4 0x1429cb300
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate

// @f4 0x1429cb310
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESClimate {
extern unsigned char EmptyIdentifierSC_TESClimate[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESClimate()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESClimate, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESClimate

// @f4 0x1429cb320
namespace ns_init_sClimateFactory {
extern void* sClimateFactory;
extern void* ConcreteObjectFormFactory_TESClimate_58_56_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sClimateFactory();
int atexit_atonexit(void (*apFunc)());

void init_sClimateFactory()
{
	IFormFactory_RegisterFormFactory(0x3a, &sClimateFactory);
	sClimateFactory = ConcreteObjectFormFactory_TESClimate_58_56_7_vftable;
	atexit_atonexit(atexit_sClimateFactory);
}
}   // namespace ns_init_sClimateFactory

// @f4 0x142b687c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESClimate

// @f4 0x142b68820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESClimate

// @f4 0x142b68830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESClimate
