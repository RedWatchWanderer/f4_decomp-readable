// Functions of shared/tesforms/gameplay/BGSAcousticSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "shared/IFormFactory.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "types/BGSReverbParameters.h"
#include "types/TESRegion.h"
#include "types/BGSTransform.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSPreviewTransform.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x14049e970  shared/tesforms/gameplay/BGSAcousticSpace.cpp:35
namespace ns_BGSAcousticSpace_ctor {
struct TESFileArray;
struct TemplateItem;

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

struct Items {
    const void* dispatch;
    TemplateItemAllocation ItemA;
    uint32_t ItemA_iSize;
};


struct TESBoundObject : FormHeader {
    int16_t boundMin[3];
    int16_t boundMax[3];
    Items objectTemplate;
    BGSPreviewTransform previewTransform;
    const void* soundTagDispatch;
};

struct BGSAcousticSpace : TESBoundObject {
    BGSSoundDescriptorForm* pLoopingSound;
    TESRegion* pSoundRegion;
    BGSReverbParameters* pReverbType;
    uint16_t WeatherAttenMillibels;
    bool bIsInterior;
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
    space->pLoopingSound = nullptr;
    space->pSoundRegion = nullptr;
    space->pReverbType = nullptr;
    space->WeatherAttenMillibels = 0;
    space->bIsInterior = false;
    return space;
}
}   // namespace ns_BGSAcousticSpace_ctor

// @f4 0x14049e9e0  shared/tesforms/gameplay/BGSAcousticSpace.cpp:47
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
    BGSSoundDescriptorForm* pLoopingSound;
    TESRegion* pSoundRegion;
    BGSReverbParameters* pReverbType;
    uint16_t WeatherAttenMillibels;
    bool bIsInterior;
};

void BGSAcousticSpace::InitializeData()
{
    pLoopingSound = 0;
    pSoundRegion = 0;
    pReverbType = 0;
    WeatherAttenMillibels = 0;
    bIsInterior = false;
}
}   // namespace ns_BGSAcousticSpace_InitializeData

// @f4 0x14049ea10  shared/tesforms/gameplay/BGSAcousticSpace.cpp:80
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
    uint16_t m_currentform_sFormVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_actualChunkSize;   // 2b8
};

namespace BGSMod {
namespace Template {
class Items
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
};
}
}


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
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf005();
    virtual void vf006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadBoundData(TESFile* file);
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf032();
    virtual void vf033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual BGSMod::Template::Items* GetObjectTemplate();

    void LoadForm(TESFile* file);                            // loads the record header
    void TESForm_SetInitialized(bool initialized);                         // sets the initialized flag (0x8)
    void LoadVMData(TESFile* file);                            // loads VMAD
    void LoadSoundTagComponent(TESFile* file);                            // loads STCP
    void TESForm_LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x20 - 0x18];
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
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void fn05();
    virtual void fn06();
    virtual void GetFullNameLength();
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

    BGSSoundDescriptorForm* pLoopingSound;     // 68
    TESRegion* pSoundRegion;                   // 70
    BGSReverbParameters* pReverbType;    // 78
    uint16_t WeatherAttenMillibels;              // 80
    bool bIsInterior;                          // 82
};

// src: RTTI (BGSAcousticSpace vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSAcousticSpace::Load(TESFile* apFile)
{
    uint32_t itempint = 0;
    LoadForm(apFile);
    TESForm_SetInitialized(false);
    ChunkID chunk = apFile->GetTESChunk();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(apFile);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_actualChunkSize, 8);
            char* editorID = buffer.m_data;
            apFile->GetChunkData(editorID, apFile->m_actualChunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            LoadVMData(apFile);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSMod::Template::Items* ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->BGSMod_Template_Items_Load(apFile);
            break;
        }
        case CHUNK_SNAM:
            itempint = 0;
            apFile->GetChunkData(&itempint, 4);
            pLoopingSound = (BGSSoundDescriptorForm*)(uintptr_t)itempint;
            break;
        case CHUNK_RDAT:
            itempint = 0;
            apFile->GetChunkData(&itempint, 4);
            pSoundRegion = (TESRegion*)(uintptr_t)itempint;
            break;
        case CHUNK_BNAM:
            itempint = 0;
            apFile->GetChunkData(&itempint, 4);
            pReverbType = (BGSReverbParameters*)(uintptr_t)itempint;
            break;
        case CHUNK_WNAM:
            apFile->GetChunkData(&WeatherAttenMillibels, 2);
            break;
        case CHUNK_XTRI: {
            uint8_t ucisInterior = 0;
            apFile->GetChunkData(&ucisInterior, 1);
            bIsInterior = ucisInterior != 0;
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(apFile);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(apFile);
            break;
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSAcousticSpace_Load

// @f4 0x14049ecf0  shared/tesforms/gameplay/BGSAcousticSpace.cpp:57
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

void* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_SetInitialized(TESForm* form, bool value);

// src: RTTI
class BGSAcousticSpace : public TESForm
{
public:
    void InitItemImpl();

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    FormSlot pLoopingSound;
    FormSlot pSoundRegion;
    FormSlot pReverbType;
};

void BGSAcousticSpace::InitItemImpl()
{
    if ((uint8_t)(iFormFlags >> 3) & 1)
        return;

    uint32_t uitempID = pLoopingSound.formID;
    if (uitempID)
    {
        TESForm::AddCompileIndex(uitempID, GetFile(-1));
        pLoopingSound.form = (TESForm*)BGSAudio_GetSoundDescriptor_uint(uitempID);
    }

    uitempID = pSoundRegion.formID;
    if (uitempID)
    {
        TESForm::AddCompileIndex(uitempID, GetFile(-1));
        pSoundRegion.form = dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(uitempID));
    }

    uitempID = pReverbType.formID;
    if (uitempID)
    {
        TESForm::AddCompileIndex(uitempID, GetFile(-1));
        pReverbType.form = dynamic_cast<BGSReverbParameters*>(TESForm_GetFormByNumericID(uitempID));
    }

    TESForm_SetInitialized(this, true);
}
}   // namespace ns_BGSAcousticSpace_InitItemImpl

// @f4 0x14049edf0  shared/tesforms/gameplay/BGSAcousticSpace.cpp:144
class BGSAcousticSpace_Clone3D_Object
{
public:
    virtual void Unk000();
    virtual void DeleteThis(); // 0x08
    volatile long m_uiRefCount;    // 0x08
};

// Reasoned: clears the held pointer and drops its reference.
void BGSAcousticSpace_Clone3D(void* unused1, void* apRequester, BGSAcousticSpace_Clone3D_Object** arsp3d)
{
    BGSAcousticSpace_Clone3D_Object* object = *arsp3d;
    if (object)
    {
        *arsp3d = NULL;
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
}

// @f4 0x14049ee20  shared/tesforms/gameplay/BGSAcousticSpace.cpp:157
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

// @f4 0x14049ee30  shared/formcomponents/TESForm.h:1236
namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSAcousticSpace {
void TESForm_InitItemTT_BGSReverbParameters(void* b, void* c, void* a);

void TESForm_InitItemT_BGSReverbParameters_BGSAcousticSpace(void* a, void* apData, void* auiID)
{
    TESForm_InitItemTT_BGSReverbParameters(apData, auiID, a);
}
}   // namespace ns_TESForm_InitItemT_BGSReverbParameters_BGSAcousticSpace

// @f4 0x14049ee50  shared/formcomponents/TESForm.h:1195
void TESForm_InitItemTT_BGSReverbParameters(BGSReverbParameters*&, unsigned int&, TESForm*);

void TESForm_InitItemT_BGSReverbParameters_BGSAcousticSpace_2(BGSReverbParameters*& apData, unsigned int& auiID, TESForm* apOwner)
{
    TESForm_InitItemTT_BGSReverbParameters(apData, auiID, apOwner);
    return;
}

// @f4 0x14049ee60  shared/formcomponents/TESForm.h:1236
extern "C" {
    extern void TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(void* rcx, void* rdx, void* r8);
}

void TESForm_InitItemT_TESRegion_BGSAcousticSpace(void* rcx, void* apData, void* auiID) {
    void* target_rcx = apData;
    void* target_rdx = auiID;
    void* target_r8 = rcx;

    TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(target_rcx, target_rdx, target_r8);
}

// @f4 0x14049ee80  shared/formcomponents/TESForm.h:1195
void TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(TESRegion*&, unsigned int&, TESForm*);

void TESForm_InitItemT_TESRegion_BGSAcousticSpace_2(TESRegion*& apData, unsigned int& auiID, TESForm* apOwner)
{
    TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(apData, auiID, apOwner);
    return;
}

// @f4 0x14049ee90  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")
namespace ns_TESForm_InitItemTT_BGSReverbParameters {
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
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSReverbParameters(FormReference<BGSReverbParameters>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSReverbParameters*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSReverbParameters
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReverbParameters_DEFINED")

// @f4 0x14049ef10  shared/formcomponents/TESForm.h:1165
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
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion(FormReference<TESRegion>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESRegion*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_TESRegion_TESForm_DefaultFormIDResolver_TESRegion
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESRegion_DEFINED")

// @f4 0x14049ef90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_ctor {
class BGSAcousticSpace;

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

// @f4 0x14049f000  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_dtor {
class BGSAcousticSpace;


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

// @f4 0x14049f060  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSReverbParameters.
BGSReverbParameters* TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSReverbParameters*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSReverbParameters_operator_call

// @f4 0x14049f090  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESRegion_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESRegion.
TESRegion* TESForm_DefaultFormIDResolver_TESRegion_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<TESRegion*>(TESForm_GetFormByNumericID(*auiID));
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

// @f4 0x14049f200  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_Create {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

extern const void* BGSAcousticSpace_vftable[];

class TESFileArray;
class BGSSoundDescriptorForm;
class TESRegion;
class BGSReverbParameters;
class BGSAcousticSpace
{
public:
    const void* const* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    const void* const* templateItemsVtable;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    BGSSoundDescriptorForm* pLoopingSound;
    TESRegion* pSoundRegion;
    BGSReverbParameters* pReverbType;
    uint16_t WeatherAttenMillibels;
    uint8_t bIsInterior;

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
        form->cFormType = 0x13;
        form->vtable = BGSAcousticSpace_vftable;
        form->pLoopingSound = 0;
        form->pSoundRegion = 0;
        form->pReverbType = 0;
        form->WeatherAttenMillibels = 0;
        form->bIsInterior = 0;
        return form;
    }
    return 0;
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_Create

// @f4 0x14049f290  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAcousticSpaceFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(ASPC_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormID

// @f4 0x14049f2a0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormName {
struct ConcreteFormFactory_BGSAcousticSpace_19 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSAcousticSpace_19_GetFormName(ConcreteFormFactory_BGSAcousticSpace_19* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSAcousticSpace_19_GetFormName

// @f4 0x14049f2b0  shared/formcomponents/TESForm.h:235
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectCategory.
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAcousticSpace factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory_BGSAcousticSpace_GetObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}

// @f4 0x14049f2c0  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName {
struct ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName(ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectName

// @f4 0x14049f2d0  shared/formcomponents/TESForm.h:234
class AcousticSpaceFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType() const;
};

// The factory's registered object type for BGSAcousticSpace.
unsigned int AcousticSpaceFormFactory::ConcreteObjectFormFactory_BGSAcousticSpace_19_64_8_GetObjectType() const
{
    return OBJECT_ACOUSTICSPACE;
}

// @f4 0x14049f2e0  shared/tesforms/gameplay/BGSAcousticSpace.h:45
struct BGSAcousticSpace {
    char m_pad[0x82];
    unsigned char bIsInterior;
};

void BGSAcousticSpace_SetIsInterior(BGSAcousticSpace* self, unsigned char v) { self->bIsInterior = v; }

// @f4 0x14049f2f0  shared/tesforms/gameplay/BGSAcousticSpace.h:42
namespace ns_BGSAcousticSpace_SetLoopingSound {
class BGSSoundDescriptorForm;
struct BGSAcousticSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    void* pLoopingSound;
    void SetLoopingSound(BGSSoundDescriptorForm* value);
};

void BGSAcousticSpace::SetLoopingSound(BGSSoundDescriptorForm* apSound) {
    pLoopingSound = apSound;
}
}   // namespace ns_BGSAcousticSpace_SetLoopingSound

// @f4 0x14049f300  shared/tesforms/gameplay/BGSAcousticSpace.h:39
namespace ns_BGSAcousticSpace_SetRegion {
class TESRegion;
struct BGSAcousticSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t pLoopingSound;
    void* pSoundRegion;
    void SetRegion(TESRegion* value);
};

void BGSAcousticSpace::SetRegion(TESRegion* apRegion) {
    pSoundRegion = apRegion;
}
}   // namespace ns_BGSAcousticSpace_SetRegion

// @f4 0x14049f310  shared/tesforms/gameplay/BGSAcousticSpace.h:36
namespace ns_BGSAcousticSpace_SetReverbType {
class BGSReverbParameters;
struct BGSAcousticSpace {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t pLoopingSound;
    uint64_t pSoundRegion;
    void* pReverbType;
    void SetReverbType(BGSReverbParameters* value);
};

void BGSAcousticSpace::SetReverbType(BGSReverbParameters* apType) {
    pReverbType = apType;
}
}   // namespace ns_BGSAcousticSpace_SetReverbType

// @f4 0x1429cf5a0  shared/tesforms/gameplay/BGSAcousticSpace.cpp:30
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
