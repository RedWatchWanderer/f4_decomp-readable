// Functions of shared/tesforms/world/BGSReferenceEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x14038d6c0
namespace ns_BGSReferenceEffect_ctor {
struct Object
{
	void** pVtable;
	char pad08[0x12];
	volatile unsigned char u1a;
	char pad1b[0x5];
	volatile unsigned __int64 u20;
	volatile unsigned __int64 u28;
	volatile unsigned int u30;
};
void TESForm_ctor(Object* apThis);
extern void* BGSReferenceEffect_vftable[];

Object* BGSReferenceEffect_ctor(Object* apThis)
{
	TESForm_ctor(apThis);
	apThis->u1a = 0x3c;
	apThis->pVtable = BGSReferenceEffect_vftable;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace ns_BGSReferenceEffect_ctor

// @f4 0x14038d720
namespace ns_BGSReferenceEffect_Load {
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
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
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

class BGSArtObject;
class TESEffectShader;

// src: PC_PDB_2019
class BGSReferenceEffect : public TESForm
{
public:
    // src: PC_PDB_2019 (BGSReferenceEffect::Data); field names: modding community
    struct Data
    {
        BGSArtObject* pArtObject;           // 00
        TESEffectShader* pEffectShader;     // 08
        uint32_t uiFlags;                   // 10
    };

    virtual bool Load(TESFile* file);

    Data tData;                             // 20 DATA
};

// src: PC_PDB_2019 (BGSReferenceEffect::Load)
bool BGSReferenceEffect::Load(TESFile* file)
{
    LoadForm(file);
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
        case CHUNK_DATA:
            file->GetChunkDataStructStream(tData);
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
}   // namespace ns_BGSReferenceEffect_Load

// @f4 0x14038d8f0
namespace ns_BGSReferenceEffect_InitItemImpl {
extern "C" {
extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char TESEffectShader_RTTI_Type_Descriptor[];
extern unsigned char BGSArtObject_RTTI_Type_Descriptor[];

void* TESForm_GetFile(void* pForm, int fileIndex);
void TESForm_AddCompileIndex(unsigned int* puiID, void* pFile);
void* TESForm_GetFormByNumericID(unsigned int uiID);
void TESForm_SetInitialized(void* pForm, bool bInitialized);
__int64 RTDynamicCast(__int64 object, int, __int64, __int64, int);
}

struct BGSReferenceEffectData  // src: PDB 1.10.155
{
    void* pArtObject;      // 0x00
    void* pEffectShader;   // 0x08
    unsigned int uiFlags;  // 0x10
};

struct BGSReferenceEffect  // src: PDB 1.10.155
{
    void* pVtbl;                     // 0x00
    void* pSourceFiles;              // 0x08
    unsigned int iFormFlags;         // 0x10
    unsigned int iFormID;            // 0x14
    unsigned short sInGameFormFlags; // 0x18
    unsigned char cFormType;         // 0x1A
    BGSReferenceEffectData tData;    // 0x20
};

// BGSReferenceEffect::InitItemImpl  // src: PDB 1.10.155
void BGSReferenceEffect_InitItemImpl(BGSReferenceEffect* self)
{
    unsigned char initByte = (unsigned char)(self->iFormFlags >> 3);
    if ((initByte & 1) == 0)
    {
        unsigned int uiID = (unsigned int)self->tData.pArtObject;
        if (uiID != 0)
        {
            void* pFile = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&uiID, pFile);
            void* pForm = TESForm_GetFormByNumericID(uiID);
            self->tData.pArtObject = (void*)RTDynamicCast((__int64)pForm, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)BGSArtObject_RTTI_Type_Descriptor, 0);
        }

        uiID = (unsigned int)self->tData.pEffectShader;
        if (uiID != 0)
        {
            void* pFile = TESForm_GetFile(self, -1);
            TESForm_AddCompileIndex(&uiID, pFile);
            void* pForm = TESForm_GetFormByNumericID(uiID);
            self->tData.pEffectShader = (void*)RTDynamicCast((__int64)pForm, 0, (__int64)TESForm_RTTI_Type_Descriptor, (__int64)TESEffectShader_RTTI_Type_Descriptor, 0);
        }

        TESForm_SetInitialized(self, true);
    }
}
}   // namespace ns_BGSReferenceEffect_InitItemImpl

// @f4 0x14038d9c0
namespace ns_BGSReferenceEffect_InitializeData {
struct FormSourceFiles;
struct BGSArtObject;
struct TESEffectShader;

struct TESForm
{
    void* vtable;
    FormSourceFiles* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct BGSReferenceEffect : TESForm
{
    BGSArtObject* effectArt;
    TESEffectShader* effectShader;
    uint32_t effectFlags;

    void InitializeData();
};

void BGSReferenceEffect::InitializeData()
{
    effectArt = 0;
    effectShader = 0;
    effectFlags = 0;
}
}   // namespace ns_BGSReferenceEffect_InitializeData

// @f4 0x14038d9e0
namespace ns_BGSReferenceEffect_Data_Clear {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields0And8And10(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
}
}   // namespace ns_BGSReferenceEffect_Data_Clear

// @f4 0x14038da00
namespace ns_BGSReferenceEffect_Data_LoadFrom {
// src: RTTI
class BGSArtObject;
// src: RTTI
class TESEffectShader;

namespace BSStreamer
{
    // src: PC_PDB_2019 BSStreamer::ScrapAllocator
    class ScrapAllocator
    {
    public:
        unsigned char* BufferA;
        unsigned int uiSize;
    };

    // src: PC_PDB_2019 BSStreamer::BaseT
    template<class Allocator>
    class BaseT : public Allocator
    {
    public:
        mutable unsigned char* pLoc;
        unsigned short usVersion;
    };

    // src: PC_PDB_2019 BSStreamer::ScrapStreamer
    class ScrapStreamer : public BaseT<ScrapAllocator>
    {
    };
}

// src: RTTI
class BGSReferenceEffect
{
public:
    // src: PC_PDB_2019 0x14038da00
    struct Data
    {
        BGSArtObject* pArtObject;
        TESEffectShader* pEffectShader;
        unsigned int uiFlags;

        void LoadFrom(const BSStreamer::ScrapStreamer& arStreamer);
    };
};

// src: PC_PDB_2019 0x14038da00
void BGSReferenceEffect::Data::LoadFrom(const BSStreamer::ScrapStreamer& arStreamer)
{
    unsigned int uiartObject = 0;
    unsigned int uieffectShader = 0;
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiartObject)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uieffectShader)[i] = *arStreamer.pLoc++;
    }
    for (int i = 0; i < 4; ++i)
    {
        reinterpret_cast<uint8_t*>(&uiFlags)[i] = *arStreamer.pLoc++;
    }
    pArtObject = reinterpret_cast<BGSArtObject*>(static_cast<uintptr_t>(uiartObject));
    pEffectShader = reinterpret_cast<TESEffectShader*>(static_cast<uintptr_t>(uieffectShader));
}
}   // namespace ns_BGSReferenceEffect_Data_LoadFrom

// @f4 0x14038dae0
namespace ns_BGSReferenceEffect_lambda_4a57735c_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSReferenceEffect_lambda_4a57735c_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSReferenceEffect_lambda_4a57735c_ctor

// @f4 0x14038daf0
namespace ns_BGSReferenceEffect_lambda_4a57735c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSReferenceEffect_lambda_4a57735c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSReferenceEffect_lambda_4a57735c_operator_call

// @f4 0x14038db60
namespace ns_BGSReferenceEffect_lambda_7bb9a946_operator_call {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSReferenceEffect_lambda_7bb9a946_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSReferenceEffect_lambda_7bb9a946_operator_call

// @f4 0x14038dbb0
namespace ns_BGSReferenceEffect_lambda_7bb9a946_helper_func_cdecl {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* owner, RefTarget* target);

bool BGSReferenceEffect_lambda_7bb9a946_helper_func_cdecl(RefTarget** targetRef)
{
    char* owner = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    RefTarget* target = *targetRef;
    uint32_t kind = target->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(owner + 0x100, target);
        target->flags;
    }
    return true;
}
}   // namespace ns_BGSReferenceEffect_lambda_7bb9a946_helper_func_cdecl

// @f4 0x14038dd40
namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_ctor {
class TESForm;
class BGSReferenceEffect;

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
ConcreteFormFactory<BGSReferenceEffect, 60>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(60, this);
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_ctor

// @f4 0x14038de20
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* ConcreteFormFactory_BGSReferenceEffect_60_scalar_deleting_dtor(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038de90
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceEffect {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSReferenceEffect;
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

ConcreteFormFactory<BGSReferenceEffect, 60>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceEffect(ConcreteFormFactory<BGSReferenceEffect, 60>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSReferenceEffect, 60>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSReferenceEffect
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14038df00
namespace ns_BGSReferenceEffect_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESForm_dtor(void* object);

// src: RTTI (BGSReferenceEffect, vtable slot 0 is its scalar deleting destructor)
class BGSReferenceEffect
{
public:
	virtual ~BGSReferenceEffect() { TESForm_dtor(this); }

	void* BGSReferenceEffect_scalar_deleting_dtor(unsigned int flags);
};

void* BGSReferenceEffect::BGSReferenceEffect_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSReferenceEffect::~BGSReferenceEffect();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSReferenceEffect_scalar_deleting_dtor

// @f4 0x14038df60
namespace ns_BGSReferenceEffect_ClearData {
// Clears a reference effect form's data: no art object, no effect shader, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSArtObject;
class TESEffectShader;

struct BGSReferenceEffectData
{
    BGSArtObject* artObject;
    TESEffectShader* effectShader;
    uint32_t flags;
};

// src: RTTI (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    void ClearData();

    unsigned char unknown000[0x20];
    BGSReferenceEffectData data;
};

void BGSReferenceEffect::ClearData()
{
    data.artObject = 0;
    data.effectShader = 0;
    data.flags = 0;
}
}   // namespace ns_BGSReferenceEffect_ClearData

// @f4 0x14038df70
namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void TESForm_ctor(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    explicit TESForm(unsigned char type) { TESForm_ctor(this); formType = type; }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BGSArtObject;
class TESEffectShader;

class BGSReferenceEffect : public TESForm {
    struct Data {
        BGSArtObject* artObject;
        TESEffectShader* effectShader;
        unsigned flags;
        Data() : artObject(0), effectShader(0), flags(0) {}
    };
    Data data;
public:
    BGSReferenceEffect() : TESForm(60) {}
    virtual ~BGSReferenceEffect();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x14038df70
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSReferenceEffect, 60>::Create();
}   // namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_Create

// @f4 0x14038dff0
namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSReferenceEffectFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3c);
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_GetFormID

// @f4 0x14038e000
namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSReferenceEffect_60_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSReferenceEffect_60_GetFormName

// @f4 0x14038e010
namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSReferenceEffect factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSReferenceEffectFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectCategory

// @f4 0x14038e020
namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectName

// @f4 0x14038e030
namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectType {
class ReferenceEffectFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectType() const;
};

// The factory's registered object type for BGSReferenceEffect.
unsigned int ReferenceEffectFormFactory::ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectType() const
{
    return 89;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_GetObjectType

// @f4 0x1429cb040
namespace ns_init_sRefEffectFactory {
extern void* sRefEffectFactory;
extern void* ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sRefEffectFactory();
int atexit_atonexit(void (*apFunc)());

void init_sRefEffectFactory()
{
	IFormFactory_RegisterFormFactory(0x3c, &sRefEffectFactory);
	sRefEffectFactory = ConcreteObjectFormFactory_BGSReferenceEffect_60_89_7_vftable;
	atexit_atonexit(atexit_sRefEffectFactory);
}
}   // namespace ns_init_sRefEffectFactory
