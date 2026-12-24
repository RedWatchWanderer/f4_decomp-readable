// Functions of shared/tesforms/gameplay/BGSAcousticSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"

// @f4 0x14049e970
namespace ns_BGSAcousticSpace_ctor {
struct TESFileArray;
struct TemplateItem;
struct BGSTransform;
struct BGSSoundDescriptorForm;
struct TESRegion;
struct BGSReverbParameters;

struct FormHeader {
    const void* dispatch;
    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

struct TemplateItemAllocation {
    TemplateItem** data;
    uint32_t capacity;
};

struct TemplateItems {
    const void* dispatch;
    TemplateItemAllocation storage;
    uint32_t size;
};

struct PreviewTransform {
    const void* dispatch;
    BGSTransform* transform;
};

struct TESBoundObject : FormHeader {
    int16_t boundMin[3];
    int16_t boundMax[3];
    TemplateItems objectTemplate;
    PreviewTransform previewTransform;
    const void* soundTagDispatch;
};

struct BGSAcousticSpace : TESBoundObject {
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

extern const void* const BGSAcousticSpace_vftable[];
TESBoundObject* TESBoundObject_ctor(TESBoundObject* object);

// RTTI: BGSAcousticSpace.
extern "C" BGSAcousticSpace* BGSAcousticSpace_ctor(BGSAcousticSpace* space)
{
    const uint8_t acousticSpaceFormType = 0x13;
    TESBoundObject_ctor(space);
    space->dispatch = BGSAcousticSpace_vftable;
    space->formType = acousticSpaceFormType;
    space->loopingSound = nullptr;
    space->soundRegion = nullptr;
    space->reverbType = nullptr;
    space->weatherAttenMillibels = 0;
    space->isInterior = false;
    return space;
}
}   // namespace ns_BGSAcousticSpace_ctor

// @f4 0x14049e9e0
namespace ns_BGSAcousticSpace_InitializeData {
// Sets an acoustic space form's data to its defaults: no sounds, region or reverb, no weather attenuation, not
// interior.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

// src: RTTI (BGSAcousticSpace)
class BGSAcousticSpace
{
public:
    void InitializeData();

    unsigned char unknown000[0x68];
    BGSSoundDescriptorForm* loopingSound;
    TESRegion* soundRegion;
    BGSReverbParameters* reverbType;
    uint16_t weatherAttenMillibels;
    bool isInterior;
};

void BGSAcousticSpace::InitializeData()
{
    loopingSound = 0;
    soundRegion = 0;
    reverbType = 0;
    weatherAttenMillibels = 0;
    isInterior = false;
}
}   // namespace ns_BGSAcousticSpace_InitializeData

// @f4 0x14049ea10
namespace ns_BGSAcousticSpace_Load {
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
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_RDAT = 0x54414452,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_WNAM = 0x4D414E57,
    CHUNK_XTRI = 0x49525458,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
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
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(uint32_t size, uint32_t alignment);       // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t etMemContextS_2;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS_2) { etMemContextS_2 = type; }
    void Restore() { etMemContextS_2 = m_saved; }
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
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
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
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    uint8_t pad08[0x10 - 0x08];
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void TESFullName_LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class BGSAcousticSpace : public TESBoundObject
{
public:
    bool Load(TESFile* file);

    BGSSoundDescriptorForm* m_loopingSound;     // 68
    TESRegion* m_soundRegion;                   // 70
    BGSReverbParameters* m_reverbParameters;    // 78
    uint16_t m_weatherAttenuation;              // 80
    bool m_isInterior;                          // 82
};

// src: RTTI (BGSAcousticSpace vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAcousticSpace::Load(TESFile* file)
{
    uint32_t formID = 0;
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
            buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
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
        case CHUNK_SNAM:
            formID = 0;
            file->GetChunkData(&formID, 4);
            m_loopingSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        case CHUNK_RDAT:
            formID = 0;
            file->GetChunkData(&formID, 4);
            m_soundRegion = (TESRegion*)(uintptr_t)formID;
            break;
        case CHUNK_BNAM:
            formID = 0;
            file->GetChunkData(&formID, 4);
            m_reverbParameters = (BGSReverbParameters*)(uintptr_t)formID;
            break;
        case CHUNK_WNAM:
            file->GetChunkData(&m_weatherAttenuation, 2);
            break;
        case CHUNK_XTRI: {
            uint8_t isInterior = 0;
            file->GetChunkData(&isInterior, 1);
            m_isInterior = isInterior != 0;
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
}   // namespace ns_BGSAcousticSpace_Load

// @f4 0x14049ecf0
namespace ns_BGSAcousticSpace_InitItemImpl {
// src: RTTI
class TESFile;

// src: RTTI - the engine's form base.
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& index, TESFile* file);
};

// src: RTTI
class TESRegion : public TESForm
{
public:
    virtual ~TESRegion();
};

// src: RTTI
class BGSReverbParameters : public TESForm
{
public:
    virtual ~BGSReverbParameters();
};

union FormSlot
{
    uint32_t formID;
    TESForm* form;
};

void* BGSAudio_GetSoundDescriptor_u_int(uint32_t formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(TESForm* form, bool value);

// src: RTTI
class BGSAcousticSpace : public TESForm
{
public:
    void InitItemImpl();

    uint64_t unk08;
    uint32_t flags10;
    uint32_t unk14;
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
    FormSlot unk68;
    FormSlot region;
    FormSlot reverb;
};

void BGSAcousticSpace::InitItemImpl()
{
    if ((uint8_t)(flags10 >> 3) & 1)
        return;

    uint32_t formID = unk68.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        unk68.form = (TESForm*)BGSAudio_GetSoundDescriptor_u_int(formID);
    }

    formID = region.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        region.form = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(formID));
    }

    formID = reverb.formID;
    if (formID)
    {
        TESForm::AddCompileIndex(formID, GetFile(-1));
        reverb.form = dynamic_cast<BGSReverbParameters*>(TESForm_GetFormByNumericID(formID));
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace ns_BGSAcousticSpace_InitItemImpl

// @f4 0x14049edf0
namespace ns_BGSAcousticSpace_Clone3D {
class BGSAcousticSpace_Clone3D_Object
{
public:
    virtual void Unk000();
    virtual void DeleteThis(); // 0x08
    volatile long refCount;    // 0x08
};

// Reasoned: clears the held pointer and drops its reference.
void BGSAcousticSpace_Clone3D(void* unused1, void* unused2, BGSAcousticSpace_Clone3D_Object** held)
{
    BGSAcousticSpace_Clone3D_Object* object = *held;
    if (object)
    {
        *held = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
    }
}
}   // namespace ns_BGSAcousticSpace_Clone3D

// @f4 0x14049ee20
namespace ns_BGSAcousticSpace_UnClone3D {
class BGSAcousticSpace;
void TESObject_ClearRequesterHandle(BGSAcousticSpace* space);

class BGSAcousticSpace {
public:
    virtual void UnClone3D();
};

void BGSAcousticSpace::UnClone3D()
{
    TESObject_ClearRequesterHandle(this);
}
}   // namespace ns_BGSAcousticSpace_UnClone3D

// @f4 0x14049ee30
namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int {
void TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm(void* b, void* c, void* a);

void TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int(void* a, void* b, void* c)
{
    TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm(b, c, a);
}
}   // namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int

// @f4 0x14049ee50
namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int_TESForm {
void TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm();

void TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int_TESForm(void)
{
    TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm();
    return;
}
}   // namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSReverbParameters_u_int_TESForm

// @f4 0x14049ee60
namespace ns_TESForm_InitItemT_TESRegion_TESRegion_u_int {
extern "C" {
    extern void TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(void* rcx, void* rdx, void* r8);
}

void TESForm_InitItemT_TESRegion_TESRegion_u_int(void* rcx, void* rdx, void* r8) {
    void* target_rcx = rdx;
    void* target_rdx = r8;
    void* target_r8 = rcx;

    TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(target_rcx, target_rdx, target_r8);
}
}   // namespace ns_TESForm_InitItemT_TESRegion_TESRegion_u_int

// @f4 0x14049ee80
namespace ns_TESForm_InitItemT_TESRegion_TESRegion_u_int_TESForm {
void TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion();

void TESForm_InitItemT_TESRegion_TESRegion_u_int_TESForm(void)
{
    TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion();
    return;
}
}   // namespace ns_TESForm_InitItemT_TESRegion_TESRegion_u_int_TESForm

// @f4 0x14049ee90
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")
namespace ns_TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSReverbParameters_DEFINED
#define F4_FORM_REFERENCE_BGSReverbParameters_DEFINED
class BGSReverbParameters : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm(FormReference<BGSReverbParameters>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSReverbParameters*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSReverbParameters_u_int_TESForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")

// @f4 0x14049ef10
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESRegion_DEFINED")
namespace ns_TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESRegion_DEFINED
#define F4_FORM_REFERENCE_TESRegion_DEFINED
class TESRegion : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(FormReference<TESRegion>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESRegion*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESRegion_DEFINED")

// @f4 0x14049ef90
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_ctor {
class TESForm;
class BGSAcousticSpace;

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
ConcreteFormFactory<BGSAcousticSpace, 19>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(19, this);
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_ctor

// @f4 0x14049f000
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_dtor {
class TESForm;
class BGSAcousticSpace;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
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
ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(19);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_dtor

// @f4 0x14049f060
namespace ns_TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call {
// src: RTTI
class BGSReverbParameters : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSReverbParameters.
BGSReverbParameters* TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSReverbParameters*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call

// @f4 0x14049f090
namespace ns_TESForm_DefaultFormIDResolver_TESRegion_operator_call {
// src: RTTI
class TESRegion : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRegion.
TESRegion* TESForm_DefaultFormIDResolver_TESRegion_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESRegion_operator_call

// @f4 0x14049f0c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAcousticSpace;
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

ConcreteFormFactory<BGSAcousticSpace, 19>* ConcreteFormFactory_BGSAcousticSpace_19_scalar_deleting_dtor(ConcreteFormFactory<BGSAcousticSpace, 19>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049f130
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSAcousticSpace;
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

ConcreteFormFactory<BGSAcousticSpace, 19>* ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_scalar_deleting_dtor(ConcreteFormFactory<BGSAcousticSpace, 19>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSAcousticSpace, 19>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14049f1a0
namespace ns_BGSAcousticSpace_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void TESBoundObject_dtor(void* object);

// src: RTTI (BGSAcousticSpace, vtable slot 0 is its scalar deleting destructor)
class BGSAcousticSpace
{
public:
	virtual ~BGSAcousticSpace() { TESBoundObject_dtor(this); }

	void* BGSAcousticSpace_scalar_deleting_dtor(unsigned int flags);
};

void* BGSAcousticSpace::BGSAcousticSpace_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSAcousticSpace::~BGSAcousticSpace();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSAcousticSpace_scalar_deleting_dtor

// @f4 0x14049f200
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* BGSAcousticSpace_vftable[];

class BGSAcousticSpace
{
public:
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    const void* const* templateItemsVtable;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* loopingSound;
    void* soundRegion;
    void* reverbType;
    uint16_t unk80;
    uint8_t unk82;

    BGSAcousticSpace* TESBoundObject_ctor();
};

template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual T* DoCreate();
};

// src: RTTI
template <>
BGSAcousticSpace* ConcreteFormFactory<BGSAcousticSpace, 0x13>::DoCreate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BGSAcousticSpace* form = static_cast<BGSAcousticSpace*>(MemoryManager_Instance_cbuffer.Allocate(0x88, 0, false));
    if (form)
    {
        form->TESBoundObject_ctor();
        form->formType = 0x13;
        form->vtable = BGSAcousticSpace_vftable;
        form->loopingSound = 0;
        form->soundRegion = 0;
        form->reverbType = 0;
        form->unk80 = 0;
        form->unk82 = 0;
        return form;
    }
    return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_Create

// @f4 0x14049f290
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAcousticSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x13);
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormID

// @f4 0x14049f2a0
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSAcousticSpace_19_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormName

// @f4 0x14049f2b0
namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAcousticSpaceFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectCategory

// @f4 0x14049f2c0
namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName

// @f4 0x14049f2d0
namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType {
class AcousticSpaceFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType() const;
};

// The factory's registered object type for BGSAcousticSpace.
unsigned int AcousticSpaceFormFactory::ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType() const
{
    return 64;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType

// @f4 0x14049f2e0
namespace ns_BGSAcousticSpace_SetIsInterior {
struct Obj {
    char m_pad[0x82];
    unsigned char m_value;
};

void BGSAcousticSpace_SetIsInterior(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BGSAcousticSpace_SetIsInterior

// @f4 0x14049f2f0
namespace ns_BGSAcousticSpace_SetLoopingSound {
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
    void* unk68;
};

void BGSAcousticSpace_SetLoopingSound(UnkObject* self, void* value) {
    self->unk68 = value;
}
}   // namespace ns_BGSAcousticSpace_SetLoopingSound

// @f4 0x14049f300
namespace ns_BGSAcousticSpace_SetRegion {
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
    void* unk70;
};

void BGSAcousticSpace_SetRegion(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace ns_BGSAcousticSpace_SetRegion

// @f4 0x14049f310
namespace ns_BGSAcousticSpace_SetReverbType {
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
    uint64_t unk70;
    void* unk78;
};

void BGSAcousticSpace_SetReverbType(UnkObject* self, void* value) {
    self->unk78 = value;
}
}   // namespace ns_BGSAcousticSpace_SetReverbType

// @f4 0x1429cf5a0
namespace ns_init_sAcousticSpaceFactory {
extern void* sAcousticSpaceFactory;
extern void* ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAcousticSpaceFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAcousticSpaceFactory()
{
	IFormFactory_RegisterFormFactory(0x13, &sAcousticSpaceFactory);
	sAcousticSpaceFactory = ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_vftable;
	atexit_atonexit(atexit_sAcousticSpaceFactory);
}
}   // namespace ns_init_sAcousticSpaceFactory
