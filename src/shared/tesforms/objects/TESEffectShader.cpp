// Functions of shared/tesforms/objects/TESEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <math.h>
#include <new>
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "shared/ScrapBuffer.h"
#include "types/EffectShaderData.h"
#include "types/TESTexture.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "layout/NiPointer_BSGeometry.h"
#include "layout/TESEffectShader.h"
#include "fields/BSEffectShaderData.h"

// @f4 0x14030fe40  bsmain/BSModelDB.h:365
namespace ns_TESEffectShader_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_3763db3e_ctor

// @f4 0x14030fe60  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESEffectShader_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::TESEffectShader_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x14030fea0  bsmain/Setting.h:704
namespace ns_TESEffectShader_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* bres;
    void* __this;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_b4f61d57_ctor(PairB220* self, void* _Bres, void* _This)
{
    self->bres = _Bres;
    self->__this = _This;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_b4f61d57_ctor

// @f4 0x14030fec0  bsmain/Setting.h:704
struct VisitEntry;
struct EntryPredicate
{
    virtual void Destroy();
    virtual void Begin();
    virtual void End();
    virtual bool Accept(const VisitEntry* entry);
};

struct AccumulatingVisitor
{
    bool* bres;
    EntryPredicate* __this;

    uint32_t TESEffectShader_lambda_b4f61d57_operator_call(const void* collection, const VisitEntry* entry);
};

uint32_t AccumulatingVisitor::TESEffectShader_lambda_b4f61d57_operator_call(const void*, const VisitEntry* entry)
{
    if (entry)
        *bres &= __this->Accept(entry);
    return 1;
}

// @f4 0x14030ff20  bsmain/Setting.h:728
// TESEffectShader_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item* a_item);  // 20
};

struct Callback {
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x14030ff80  shared/tesforms/objects/TESEffectShader.cpp:759
struct SoundDescriptor;

struct ShaderData {
    uint32_t eTextureBlendModeSource;
    uint32_t eTextureBlendOperation;
    uint32_t eTextureZTestFunction;
    uint32_t fillColor1;
    float fillFadeInTime;
    float fillHoldTime;
    float fillFadeOutTime;
    float fillPersistentAlpha;
    float fillPulseAmplitude;
    float fillPulseFrequency;
    float fillScrollU;
    float fillScrollV;
    float fEdgeExponentValue;
    uint32_t uiEdgeColor;
    float fEdgeAlphaFadeInTime;
    float fEdgeAlphaFullTime;
    float fEdgeAlphaFadeOutTime;
    float fEdgeAlphaPersistentPercent;
    float fEdgeAlphaPulseAmplitude;
    float fEdgeAlphaPulseFrequency;
    float fillFullAlpha;
    float fEdgeAlphaFullPercent;
    uint32_t eTextureBlendModeDest;
    float fAlphaTestStartTime;
    float fAlphaTestEndTime;
    float fAlphaTestStartValue;
    float fAlphaTestEndValue;
    SoundDescriptor* pAmbientSound;
    uint32_t fillColor2;
    uint32_t fillColor3;
    float fillColorScales[3];
    float fillColorTimes[3];
    uint32_t uiFlags;
    float fFillTextureUScale;
    float fFillTextureVScale;
    uint8_t ucBoneDepth;
};

namespace BSStreamer {
struct ScrapStreamer {
    const uint8_t* BufferA;
    uint32_t uiSize;
    const uint8_t* pLoc;
    uint16_t usVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *pLoc;
            ++pLoc;
        }
    }

    void Skip(size_t size)
    {
        pLoc += size;
    }
};
}

void EffectShaderData_LoadFrom(ShaderData* shader, BSStreamer::ScrapStreamer& reader)
{
    uint32_t ambientSoundId = 0;
    if (reader.usVersion >= 106) {
        reader.Read(shader->eTextureBlendModeSource);
        reader.Read(shader->eTextureBlendOperation);
        reader.Read(shader->eTextureZTestFunction);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->fEdgeExponentValue);
        reader.Read(shader->uiEdgeColor);
        reader.Read(shader->fEdgeAlphaFadeInTime);
        reader.Read(shader->fEdgeAlphaFullTime);
        reader.Read(shader->fEdgeAlphaFadeOutTime);
        reader.Read(shader->fEdgeAlphaPersistentPercent);
        reader.Read(shader->fEdgeAlphaPulseAmplitude);
        reader.Read(shader->fEdgeAlphaPulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->fEdgeAlphaFullPercent);
        reader.Read(shader->eTextureBlendModeDest);
        reader.Read(shader->fAlphaTestStartTime);
        reader.Read(shader->fAlphaTestEndTime);
        reader.Read(shader->fAlphaTestStartValue);
        reader.Read(shader->fAlphaTestEndValue);
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        reader.Read(shader->ucBoneDepth);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Read(shader->uiFlags);
        reader.Read(shader->fFillTextureUScale);
        reader.Read(shader->fFillTextureVScale);
    } else {
        reader.Skip(1);
        reader.Read(shader->eTextureBlendModeSource);
        reader.Read(shader->eTextureBlendOperation);
        reader.Read(shader->eTextureZTestFunction);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->fEdgeExponentValue);
        reader.Read(shader->uiEdgeColor);
        reader.Read(shader->fEdgeAlphaFadeInTime);
        reader.Read(shader->fEdgeAlphaFullTime);
        reader.Read(shader->fEdgeAlphaFadeOutTime);
        reader.Read(shader->fEdgeAlphaPersistentPercent);
        reader.Read(shader->fEdgeAlphaPulseAmplitude);
        reader.Read(shader->fEdgeAlphaPulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->fEdgeAlphaFullPercent);
        reader.Read(shader->eTextureBlendModeDest);
        reader.Skip(152); // Legacy particle and add-on fields.
        reader.Read(shader->fAlphaTestStartTime);
        reader.Read(shader->fAlphaTestEndTime);
        reader.Read(shader->fAlphaTestStartValue);
        reader.Read(shader->fAlphaTestEndValue);
        reader.Skip(44); // Legacy edge and add-on animation fields.
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Skip(40); // Legacy particle color and frame settings.
        reader.Read(shader->uiFlags);
        reader.Read(shader->fFillTextureUScale);
        reader.Read(shader->fFillTextureVScale);
        reader.Skip(2); // Legacy emit depth.
    }
    shader->pAmbientSound = reinterpret_cast<SoundDescriptor*>(static_cast<uintptr_t>(ambientSoundId));
}

// @f4 0x1403110f0  shared/tesforms/objects/TESEffectShader.cpp:116
namespace ns_TESEffectShader_ctor {
uint64_t TESForm_ctor();
uint64_t TESModel_ctor(uint64_t);
uint64_t TESTexture_ctor(uint64_t);

extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];

layout::TESEffectShader* TESEffectShader_ctor(layout::TESEffectShader* self)
{
    TESForm_ctor();
    TESModel_ctor(reinterpret_cast<uint64_t>(self) + 0x20);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESForm);
    *reinterpret_cast<uint64_t*>(reinterpret_cast<uint64_t>(self) + 0x20) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESModel);
    TESTexture_ctor(reinterpret_cast<uint64_t>(&self->TextureShaderTexture));
    TESTexture_ctor(reinterpret_cast<uint64_t>(&self->BlockOutTexture));
    TESTexture_ctor(reinterpret_cast<uint64_t>(&self->PaletteTexture));
    self->spShareableGeometry.m_pObject = nullptr;
    self->cFormType = 0x58;
    return self;
}
}   // namespace ns_TESEffectShader_ctor

// @f4 0x140311170  shared/tesforms/objects/TESEffectShader.cpp:130
namespace ns_TESEffectShader_dtor {
struct TESEffectShader;
struct BSGeometry;

struct TESEffectShader
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0xd0];
    unsigned char mf8; // +0xf8
    uint8_t padf9[0xf];
    unsigned char m108; // +0x108
    uint8_t pad109[0xf];
    unsigned char m118; // +0x118
    uint8_t pad119[0xf];
    BSGeometry* spShareableGeometry; // +0x128
};

struct BSGeometry
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];
void TESForm_dtor(void*);
void TESModel_dtor(void*);
void TESTexture_dtor(void*);

void TESEffectShader_dtor(TESEffectShader* apArg1)
{
    apArg1->m0 = TESEffectShader_vftable_TESForm;
    apArg1->m20 = TESEffectShader_vftable_TESModel;
    if (apArg1->spShareableGeometry != 0)
    {
        BSGeometry* value = apArg1->spShareableGeometry;
        long count0 = _InterlockedDecrement((long*)&apArg1->spShareableGeometry->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    TESTexture_dtor(&apArg1->m118);
    TESTexture_dtor(&apArg1->m108);
    TESTexture_dtor(&apArg1->mf8);
    TESModel_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESEffectShader_dtor

// @f4 0x140311200  shared/tesforms/objects/TESEffectShader.cpp:142
// Does nothing (an empty override or callback).
void TESEffectShader_InitializeData()
{
}

// @f4 0x140311210  shared/tesforms/objects/TESEffectShader.cpp:223
namespace ns_TESEffectShader_Load {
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
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_NAM7 = 0x374D414E,
    CHUNK_NAM8 = 0x384D414E,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void TESFile_GetChunkData_char(char* buffer);                             // reads the chunk as a string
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
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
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
    void LoadData(TESFile* file, void* data, uint16_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                           // looks a form up by its form ID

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
    void LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString TextureName;    // 08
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

namespace BSStreamer
{
    // src: symbol map (BSStreamer::ScrapAllocator::Allocate / Free)
    struct ScrapAllocator
    {
        void Allocate();                                     // Allocate
        void Free();                                     // Free

        char* m_data;       // 00
        uint32_t m_size;    // 08
    };

    // src: symbol map (BSStreamer::ScrapStreamer): a chunk loaded into scrap memory, read value by value
    class ScrapStreamer : public ScrapAllocator
    {
    public:
        void Start(uint16_t version)
        {
            m_cur = m_data;
            m_version = version;
        }

        char* m_cur;            // 10
        uint16_t m_version;     // 18
    };
}

// src: symbol map (EffectShaderData::LoadFrom)
struct EffectShaderData
{
    void LoadFrom(const BSStreamer::ScrapStreamer& stream);

    uint8_t pad00[0xa8];
};

// src: RTTI (TESEffectShader)
class TESEffectShader : public TESForm, public TESModel
{
public:
    virtual bool Load(TESFile* file);

    EffectShaderData Data;                // 50 DATA / DNAM
    TESTexture m_fillTexture;               // f8 ICON
    TESTexture BlockOutTexture;              // 108 NAM7
    TESTexture PaletteTexture;    // 118 NAM8
};

// src: symbol map (TESEffectShader::Load)
bool TESEffectShader::Load(TESFile* apFile)
{
    if (apFile->GetTESForm() != 0x58)
        return false;
    ClearData();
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
        case CHUNK_MODL:
        case CHUNK_MODT:
            LoadModelChunk(apFile);
            break;
        case CHUNK_ICON:
            m_fillTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_NAM7:
            BlockOutTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_NAM8:
            PaletteTexture.LoadTextureChunk(apFile);
            break;
        case CHUNK_DATA:
            if (apFile->m_currentform_sFormVersion < 0x3e)
                LoadData(apFile, &Data, sizeof(Data));
            else
                LoadData(apFile, 0, 0);
            break;
        case CHUNK_DNAM: {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = apFile->m_actualChunkSize;
            stream.Allocate();
            stream.Start(apFile->m_currentform_sFormVersion);
            if (apFile->GetChunkData(stream.m_data, stream.m_size))
                Data.LoadFrom(stream);
            stream.Free();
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
}   // namespace ns_TESEffectShader_Load

// @f4 0x140311510  shared/tesforms/objects/TESEffectShader.cpp:148
namespace ns_TESEffectShader_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t BGSAudio_GetSoundDescriptor_uint(uint32_t);

void TESEffectShader_InitItemImpl(uint64_t self, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    if ((static_cast<uint8_t>((value61 >> 3)) & 1) == 0) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(self + 0xc0);
        outputValue1 = value191;
        if (value191 != 0) {
            outputValue1 = value191;
            const uint64_t callResult401 = TESForm_GetFile(self, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult401);
            const uint32_t value581 = outputValue1;
            const uint64_t callResult621 = BGSAudio_GetSoundDescriptor_uint(value581);
            *reinterpret_cast<uint64_t*>(self + 0xc0) = callResult621;
        }
        TESForm_SetInitialized(self, 1);
    }
}
}   // namespace ns_TESEffectShader_InitItemImpl

// @f4 0x140311af0  shared/tesforms/objects/TESEffectShader.cpp:538
namespace ns_TESEffectShader_StartEffectShader {
struct NiAVObject;
struct BSShaderProperty;
struct ChildObject;


struct BSShaderProperty {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void Type();
    virtual void Update();
    virtual void SetupGeometry();
    virtual void GetRenderPasses();
    virtual void GetRenderPasses_ShadowMapOrMask();
    virtual void GetRenderPasses_LocalMap();
    virtual void CreateVatsMaskRenderPass();
    virtual void GetNumberofPasses();
    virtual void GetRenderDepthPass();
    virtual void CanMerge();
    virtual void SetMaterialAlpha();
    virtual void QMaterialAlpha();
    virtual void GetRootName();
    virtual void ForEachTexture();
    virtual void QShader();
    virtual void ClearUnusedMaterialValues();
    virtual void ClarifyShader();
    virtual void GetBaseTexture();
    virtual void GetWaterFogPassList();
    virtual bool AcceptsEffectData();

    uint8_t unk08Pad[0x28];
    uint64_t ulFlags;
};

struct BSEffectShaderData {
    void* unk00;
    bool (*pNodeFilterFunction)(void* target);
};

struct ChildObject {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x110];
    NiAVObject** items;
    uint16_t unk130;
    uint16_t count;
};

struct NiAVObject {
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual ChildObject* IsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void* IsGeometry();

    void* unk08Data;
    BSFixedString m_kName;
    uint8_t unk18Pad[0x120];
    BSShaderProperty* unk138;
};

struct TESEffectShader {
    uint8_t unk00[0xe8];
    uint32_t Data_uiFlags;
    uint32_t StartEffectShader(NiAVObject* object, BSEffectShaderData* effectData, bool useAll);
};

extern BSFixedString screenGeomName;
extern uint32_t S19_TESEffectShader;
extern BSFixedString screenDustGeomName_TESEffectShader;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenGeomName;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenDustGeomName;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_atonexit(void* table);
void BSShaderProperty_SetEffectShaderData(BSShaderProperty* user, BSEffectShaderData* block);

static inline bool ReadFlag(const bool* flag)
{
    return *flag;
}

uint32_t TESEffectShader::StartEffectShader(NiAVObject* apObject,
                       BSEffectShaderData* apEffectShaderData, bool abBloodGeometry)
{
    BSShaderProperty* pshaderprop;
    uint32_t uicount = 0;
    if (apObject == 0)
        goto done;

    if (apObject->IsGeometry() != 0)
    {
        uint32_t flags = S19_TESEffectShader;
        pshaderprop = apObject->unk138;
        if ((flags & 1) == 0)
        {
            S19_TESEffectShader = flags | 1;
            BSFixedString_ctor_char(&screenGeomName, "Screen:0");
            atexit_atonexit(&atexit_TESEffectShader_StartEffectShader_screenGeomName);
            flags = S19_TESEffectShader;
        }
        if ((flags & 2) == 0)
        {
            S19_TESEffectShader = flags | 2;
            BSFixedString_ctor_char(&screenDustGeomName_TESEffectShader, "ScreenDust:0");
            atexit_atonexit(&atexit_TESEffectShader_StartEffectShader_screenDustGeomName);
        }
        if (pshaderprop == 0)
            goto done;
        if (!pshaderprop->AcceptsEffectData())
            goto done;
        if (apObject->m_kName.pData == screenGeomName.pData)
            goto done;
        if (apObject->m_kName.pData == screenDustGeomName_TESEffectShader.pData)
            goto done;

        unsigned char flagByte = static_cast<unsigned char>(this->Data_uiFlags >> 5);
        if ((flagByte & 1) != 0)
        {
            uint64_t value = pshaderprop->ulFlags;
            if ((value & 0x400) > 0)
                goto checkFlag;
            if ((value & 0x200000) <= 0)
                goto done;
        }

checkFlag:
        if (ReadFlag(&abBloodGeometry))
        {
            if ((pshaderprop->ulFlags & 0x2000000000000ULL) <= 0)
                goto done;
        }
        uicount = 1;
        BSShaderProperty_SetEffectShaderData(pshaderprop, apEffectShaderData);
        goto done;
    }

    {
        ChildObject* pnode = apObject->IsNode();
        if (pnode == 0)
            goto done;
        if (apEffectShaderData != 0)
        {
            if (apEffectShaderData->pNodeFilterFunction != 0)
            {
                if (apEffectShaderData->pNodeFilterFunction(&pnode->unk10))
                    goto done;
            }
        }
        for (uint32_t i = 0; i < pnode->count; ++i)
        {
            NiAVObject* child = pnode->items[i];
            uicount += StartEffectShader(child, apEffectShaderData, ReadFlag(&abBloodGeometry));
        }
    }

done:
    return uicount;
}
}   // namespace ns_TESEffectShader_StartEffectShader

// @f4 0x140311cc0  shared/tesforms/objects/TESEffectShader.cpp:579
namespace ns_TESEffectShader_StopEffectShader {
// BSEffectShaderData  // src: PDB 1.10.155
struct BSEffectShaderData {
    volatile long uiRefCount;   // 0x0
    char pad0[0x4];
    bool (*pNodeFilterFunction)(const BSFixedString* name);   // 0x8
};

// BSShaderProperty  // src: PDB 1.10.155
struct BSShaderProperty {
    char pad0[0x2c];
    int iLastRenderPassState;   // 0x2c
    char pad1[0x20];
    BSEffectShaderData* pEffectData;   // 0x50
};

// BSEffectShaderData::`scalar deleting destructor'  // src: PDB 1.10.155
void BSEffectShaderData_scalar_deleting_dtor(BSEffectShaderData* pEffectData, int flags);

// BSShaderProperty::ClearRenderPasses  // src: PDB 1.10.155
void BSShaderProperty_ClearRenderPasses(BSShaderProperty* pShaderProperty);

struct NiNode;

// NiAVObject  // src: PDB 1.10.155
struct NiAVObject {
    virtual void* slot0() {}
    virtual void* DeleteThis() {}
    virtual void* GetRTTI() {}
    virtual void* slot3() {}
    virtual NiNode* IsNode() { return nullptr; }   // slot 4, vtable +0x20
    virtual void* IsSwitchNode() {}
    virtual void* IsFadeNode() {}
    virtual void* IsMultiBoundNode() {}
    virtual NiAVObject* IsGeometry() { return nullptr; }   // slot 8, vtable +0x40

    char pad[0x130];
    BSShaderProperty* m_spControllers;   // 0x138
};

// NiNode  // src: PDB 1.10.155
struct NiNode {
    char pad0[0x10];
    BSFixedString m_kName;   // 0x10
    char pad1[0x110];
    NiAVObject** m_kChildren_m_pBase;   // 0x128
    char pad2[0x2];
    unsigned short m_usSize;   // 0x132
};

// TESEffectShader  // src: PDB 1.10.155
struct TESEffectShader {
    void StopEffectShader(NiAVObject* apObject, BSEffectShaderData* apEffectShaderData);
};

extern "C" long _InterlockedDecrement(volatile long* value);

// TESEffectShader::StopEffectShader  // src: PDB 1.10.155
void TESEffectShader::StopEffectShader(NiAVObject* apObject,
                   BSEffectShaderData* apEffectShaderData)
{
    if (apObject == nullptr)
        return;

    if (apObject->IsGeometry() != nullptr) {
        BSShaderProperty* pshaderprop = apObject->m_spControllers;
        if (pshaderprop == nullptr)
            return;
        BSEffectShaderData* pEffectData = pshaderprop->pEffectData;
        if (pEffectData != apEffectShaderData)
            return;
        pshaderprop->iLastRenderPassState = 0x7FFFFFFF;
        if (pEffectData != nullptr && _InterlockedDecrement(&pEffectData->uiRefCount) == 0) {
            BSEffectShaderData* pToDelete = pshaderprop->pEffectData;
            if (pToDelete != nullptr)
                BSEffectShaderData_scalar_deleting_dtor(pToDelete, 1);
        }
        pshaderprop->pEffectData = nullptr;
        BSShaderProperty_ClearRenderPasses(pshaderprop);
    } else {
        NiNode* pNode = apObject->IsNode();
        if (pNode == nullptr)
            return;
        if (apEffectShaderData != nullptr) {
            bool (*pFilter)(const BSFixedString*) = apEffectShaderData->pNodeFilterFunction;
            if (pFilter != nullptr && pFilter(&pNode->m_kName))
                return;
        }
        for (unsigned int i = 0; i < pNode->m_usSize;
             StopEffectShader(pNode->m_kChildren_m_pBase[i++], apEffectShaderData))
        {
        }
    }
}
}   // namespace ns_TESEffectShader_StopEffectShader

// @f4 0x140312270  shared/tesforms/objects/TESEffectShader.cpp:651
// src: PC_PDB_2019 0x140312270
// Forwards fill-alpha envelope fields into AnimateValue with the min fade rate literal.

// Q5: private type the shared headers lack; field offsets from the PDB.
class TESEffectShader {
public:
	float AnimateValue(
		float afCurrentValue,
		float afTimeDelta,
		float afTime,
		bool abFade,
		float afFadeIn,
		float afFadeOut,
		float afFullTime,
		float afFullValue,
		float afPersistentValue,
		float afMinFadeRate);

	float AnimateFillEffectAlpha(
		float afCurrentAlpha,
		float afTimeDelta,
		float afTime,
		bool abFade);

private:
	uint8_t _pad0[0x60];
	float Data_fFillAlphaFadeInTime;       // +0x60
	float Data_fFillAlphaFullTime;         // +0x64
	float Data_fFillAlphaFadeOutTime;      // +0x68
	float Data_fFillAlphaPersistentPercent;  // +0x6c
	uint8_t _pad1[0x30];
	float Data_fFillAlphaFullPercent;        // +0xa0
};

float TESEffectShader::AnimateFillEffectAlpha(
	float afCurrentAlpha,
	float afTimeDelta,
	float afTime,
	bool abFade)
{
	return AnimateValue(
		afCurrentAlpha,
		afTimeDelta,
		afTime,
		abFade,
		Data_fFillAlphaFadeInTime,
		Data_fFillAlphaFadeOutTime,
		Data_fFillAlphaFullTime,
		Data_fFillAlphaFullPercent,
		Data_fFillAlphaPersistentPercent,
		0.05f);
}

// @f4 0x1403122e0  shared/tesforms/objects/TESEffectShader.cpp:659
extern float fEffectShaderFillEdgeMinFadeRate_uValue_str;

struct ObjectState {
    uint8_t unk00[0x88];
    float Data_fEdgeAlphaFadeInTime;
    float Data_fEdgeAlphaFullTime;
    float Data_fEdgeAlphaFadeOutTime;
    volatile float Data_fEdgeAlphaPersistentPercent;
    uint8_t unk98[0xc];
    float Data_fEdgeAlphaFullPercent;
    __forceinline ObjectState(const ObjectState& rhs_) { Data_fEdgeAlphaFadeInTime = rhs_.Data_fEdgeAlphaFadeInTime; Data_fEdgeAlphaFullTime = rhs_.Data_fEdgeAlphaFullTime; Data_fEdgeAlphaFadeOutTime = rhs_.Data_fEdgeAlphaFadeOutTime; Data_fEdgeAlphaPersistentPercent = rhs_.Data_fEdgeAlphaPersistentPercent; Data_fEdgeAlphaFullPercent = rhs_.Data_fEdgeAlphaFullPercent; memcpy(unk00, rhs_.unk00, sizeof(unk00)); memcpy(unk98, rhs_.unk98, sizeof(unk98)); }
    ObjectState() {}
};

void TESEffectShader_AnimateValue(ObjectState* state, float f1, float f2, float f3,
                   uint8_t flag, float v1, float v2, float v3, float v4,
                   float v5, float v6);

void TESEffectShader_AnimateEdgeEffectAlpha(ObjectState* state, float f1, float f2, float f3, uint8_t flag)
{
    TESEffectShader_AnimateValue(state, f1, f2, f3, flag,
                  state->Data_fEdgeAlphaFadeInTime, state->Data_fEdgeAlphaFadeOutTime, state->Data_fEdgeAlphaFullTime, state->Data_fEdgeAlphaFullPercent,
                  state->Data_fEdgeAlphaPersistentPercent, fEffectShaderFillEdgeMinFadeRate_uValue_str);
}

// @f4 0x140312450  shared/tesforms/objects/TESEffectShader.cpp:667
// src: PDB 1.10.155 name TESEffectShader::CalculateEdgeEffectPulse.
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float TESEffectShader_CalculateEdgeEffectPulse(const layout::TESEffectShader* object, float phase) {
  const layout::TESEffectShader* data = object;
  return sinf(NI_TWO_PI_TESEffectShader * phase *
              data->Data.fEdgeAlphaPulseFrequency) *
         data->Data.fEdgeAlphaPulseAmplitude;
}

// @f4 0x140312490  shared/tesforms/objects/TESEffectShader.cpp:673
namespace ns_TESEffectShader_CalculateFillEffectPulse {
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateSecondarySineWave(const layout::TESEffectShader* object, float afTime) {
  const layout::TESEffectShader* data = object;
  return sinf(NI_TWO_PI_TESEffectShader * afTime *
              data->Data.fFillAlphaPulseFrequency) *
         data->Data.fFillAlphaPulseAmplitude;
}
}   // namespace ns_TESEffectShader_CalculateFillEffectPulse

// @f4 0x1403124c0  shared/tesforms/objects/TESEffectShader.cpp:737
namespace ns_TESEffectShader_GetFullEffectTime {
struct TESEffectShader
{
    char pad00[0x60];
    float Data_fFillAlphaFadeInTime;
    float Data_fFillAlphaFullTime;
    float Data_fFillAlphaFadeOutTime;
    char pad6c[0x1c];
    float Data_fEdgeAlphaFadeInTime;
    float Data_fEdgeAlphaFullTime;
    float Data_fEdgeAlphaFadeOutTime;
    float GetFullEffectTime() const;
};

float TESEffectShader::GetFullEffectTime() const
{
    float fedgeTime = Data_fEdgeAlphaFullTime + Data_fEdgeAlphaFadeInTime + Data_fEdgeAlphaFadeOutTime;
    float ffillTime = Data_fFillAlphaFullTime + Data_fFillAlphaFadeInTime + Data_fFillAlphaFadeOutTime;
    if (fedgeTime > ffillTime)
        return fedgeTime;
    return ffillTime;
}
}   // namespace ns_TESEffectShader_GetFullEffectTime

// @f4 0x140312500  shared/tesforms/objects/TESEffectShader.cpp:747
namespace ns_TESEffectShader_GetFadeInTime {
struct TESEffectShader {
    uint8_t unk00[0x60];
    float Data_fFillAlphaFadeInTime;
    float Data_fFillAlphaFullTime;
    uint8_t unk68[0x20];
    float Data_fEdgeAlphaFadeInTime;
    float Data_fEdgeAlphaFullTime;
    float GetFadeInTime();
};

// The larger of the two sums.
float TESEffectShader::GetFadeInTime()
{
    float fedgeTime = Data_fEdgeAlphaFullTime + Data_fEdgeAlphaFadeInTime;
    float ffillTime = Data_fFillAlphaFullTime + Data_fFillAlphaFadeInTime;
    return fedgeTime > ffillTime ? fedgeTime : ffillTime;
}
}   // namespace ns_TESEffectShader_GetFadeInTime

// @f4 0x140312530  shared/tesforms/objects/TESEffectShader.cpp:109
class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;

    NiColorA() {}

    NiColorA(float afR, float afG, float afB, float afA)
        : r(afR), g(afG), b(afB), a(afA)
    {
    }

    NiColorA& operator*=(float afScalar)
    {
        r *= afScalar;
        g *= afScalar;
        b *= afScalar;
        a *= afScalar;
        return *this;
    }
};

// src: PC_PDB_2019 0x140312530
NiColorA CreateNiColorA(unsigned int auiPackedRGB)
{
    NiColorA color;
    color = NiColorA(
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB)),
        static_cast<float>(static_cast<unsigned char>(static_cast<unsigned short>(auiPackedRGB) >> 8)),
        static_cast<float>(static_cast<unsigned char>(auiPackedRGB >> 16)),
        0.0f);
    color *= (1.0f / 255.0f);
    return color;
}

// @f4 0x1403125c0  shared/tesforms/objects/TESEffectShader.cpp:184
// src: PDB 1.10.155 name OldEffectShaderFlags::MapShaderFlag.
// src: PC_PDB_2019 0x1403125c0
unsigned int OldEffectShaderFlags_MapShaderFlag(int flag) {
    unsigned int eresult = 1;
    switch (flag) {
    case 1:
        eresult = 1;
        break;
    case 2:
        eresult = 2;
        break;
    case 4:
        eresult = 4;
        break;
    case 8:
        eresult = 8;
        break;
    case 16:
        eresult = 16;
        break;
    case 32:
        eresult = 32;
        break;
    case 64:
        eresult = 64;
        break;
    case 128:
        eresult = 128;
        break;
    default:
        break;
    }
    return eresult;
}

// @f4 0x1403126d0  shared/tesforms/objects/TESEffectShader.cpp:522
struct CheckNodeFilter_Object
{
    uint8_t unk00[0x08];
    void* pNodeFilterFunction;
};

extern "C" uint8_t CheckNodeFilter(CheckNodeFilter_Object* apData, void* arNodeName)
{
    if (apData != nullptr)
    {
        void* func = apData->pNodeFilterFunction;
        if (func != nullptr)
        {
            typedef uint8_t (*FuncPtr)(void*);
            return ((FuncPtr)func)(arNodeName);
        }
    }

    return 0;
}

// @f4 0x1403126f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESEffectShader_lambda_af771232_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140312700  bsmain/BSQueuedResourceCollection.h:216
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEffectShader_lambda_af771232_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}

// @f4 0x140312780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESEffectShader_lambda_e3f69281_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEffectShader_lambda_e3f69281_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESEffectShader_lambda_e3f69281_operator_call

// @f4 0x140312810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_da7e51ac_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESEffectShader_lambda_da7e51ac_operator_call

// @f4 0x140312860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl

// @f4 0x1403128e0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESEffectShader_lambda_e833d366_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140312900  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESEffectShader_lambda_e833d366_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl

// @f4 0x140312d90  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor {
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(88, this);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor

// @f4 0x140312e10  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESEffectShader_88_dtor {
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(88);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_dtor

// @f4 0x140312ec8
namespace ns_TESEffectShader_vector_deleting_dtor {
struct TESEffectShaderPrimaryBase {
    virtual ~TESEffectShaderPrimaryBase();
    char pad[0x18];
};

struct TESEffectShaderSecondaryBase {
    virtual ~TESEffectShaderSecondaryBase();
};

class TESEffectShader : public TESEffectShaderPrimaryBase, public TESEffectShaderSecondaryBase {
public:
    // src: RTTI 0x140312ec8
    virtual ~TESEffectShader();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESEffectShader>();
}   // namespace ns_TESEffectShader_vector_deleting_dtor

// @f4 0x140312ee0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESEffectShader;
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

ConcreteFormFactory<TESEffectShader, 88>* ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312f50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESEffectShader;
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

ConcreteFormFactory<TESEffectShader, 88>* ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor(ConcreteFormFactory<TESEffectShader, 88>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESEffectShader, 88>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140312fc0
namespace ns_TESEffectShader_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESEffectShader_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESEffectShader_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESEffectShader_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESEffectShader_scalar_deleting_dtor

// @f4 0x140313020  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_TESEffectShader_88_Create {
class MemoryManager;
class TESEffectShader;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESEffectShader* TESEffectShader_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)> {
public:
    virtual TESEffectShader* Create();
};

// src: RTTI identifies the form factory specialization.
TESEffectShader* ConcreteFormFactory<TESEffectShader, static_cast<ENUM_FORM_ID>(88)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x130;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESEffectShader_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_Create

// @f4 0x140313200  shared/formcomponents/TESForm.h:219
// src: PDB 1.10.155 name ConcreteFormFactory::GetFormID.
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID ConcreteFormFactory_TESEffectShader_GetFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x58);
}

// @f4 0x140313210  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName {
struct ConcreteFormFactory_TESEffectShader_88 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESEffectShader_88_GetFormName(ConcreteFormFactory_TESEffectShader_88* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName

// @f4 0x140313220  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESEffectShaderFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory

// @f4 0x140313230  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName {
struct ConcreteObjectFormFactory_TESEffectShader_88_31_6 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName(ConcreteObjectFormFactory_TESEffectShader_88_31_6* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName

// @f4 0x140313240  shared/formcomponents/TESForm.h:234
int ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectType()
{
    return 31;
}

// @f4 0x140313250  shared/tesforms/objects/TESEffectShader.h:163
struct C {
    long long unk00;
    long long SourceFiles;
    long long unk10;
    long long unk18;
    long long unk20;
    long long cModel;
    long long pTexturesA;
    long long pMaterialsA;
    long long pAddonsA;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    unsigned int Data_eTextureBlendModeDest;
};

unsigned int TESEffectShader_GetTextureBlendModeDest(C* self)
{
    return self->Data_eTextureBlendModeDest;
}

// @f4 0x140313260  shared/tesforms/objects/TESEffectShader.h:160
namespace ns_TESEffectShader_GetTextureBlendModeSource {
// Stand-in for the pointed-to type until include/ defines it.
struct TESEffectShader {
    uint8_t unknown0[80];
    int Data_eTextureBlendModeSource;
    int GetTextureBlendModeSource();
};

// Reads the value through argument 1.
int TESEffectShader::GetTextureBlendModeSource() { return Data_eTextureBlendModeSource; }
}   // namespace ns_TESEffectShader_GetTextureBlendModeSource

// @f4 0x140313270  shared/tesforms/objects/TESEffectShader.h:169
namespace ns_TESEffectShader_GetTextureZTestFunction {
// Stand-in for the pointed-to type until include/ defines it.
struct TESEffectShader {
    uint8_t unknown0[88];
    int Data_eTextureZTestFunction;
    int GetTextureZTestFunction();
};

// Reads the value through argument 1.
int TESEffectShader::GetTextureZTestFunction() { return Data_eTextureZTestFunction; }
}   // namespace ns_TESEffectShader_GetTextureZTestFunction

// @f4 0x140313280  shared/tesforms/objects/TESEffectShader.h:306
namespace ns_TESEffectShader_IsFlagSet {
// TESEffectShader::IsFlagSet  // src: PDB 1.10.155
struct TESEffectShader
{
    char pad_0x00[0xE8];
    unsigned int uiFlags;
};

bool __fastcall TESEffectShader_IsFlagSet(const TESEffectShader* a_this, unsigned int aeFlag)
{
    return (aeFlag & a_this->uiFlags) != 0;
}
}   // namespace ns_TESEffectShader_IsFlagSet

// @f4 0x140313290  gamebryo/corelibs/nimain/win32/NiMath.inl:132
// The larger of two floats (the second when they are equal or unordered).
float NiMax(float fA, float fB)
{
	return fA > fB ? fA : fB;
}

// @f4 0x1403132b0  shared/tesforms/objects/TESEffectShader.h:261
namespace ns_TESEffectShader_QAmbientSound {
class BGSSoundDescriptorForm;
struct TESEffectShader {
    char m_pad_0x0[0xc0];
    BGSSoundDescriptorForm* Data_pAmbientSound;
    BGSSoundDescriptorForm* QAmbientSound();
};

BGSSoundDescriptorForm* TESEffectShader::QAmbientSound() { return Data_pAmbientSound; }
}   // namespace ns_TESEffectShader_QAmbientSound

// @f4 0x1403132c0  bsshader/shaders/BSEffectShaderData.h:145
// Stand-in for the object this getter reads.
struct ValueHolderC0
{
    uint64_t unk00; // 00
    uint64_t pNodeFilterFunction; // 08
    uint64_t spBaseTexture; // 10
    uint64_t spPaletteTexture; // 18
    uint64_t spBlockOutTexture; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float fBaseFillAlpha;    // 50
};

float BSEffectShaderData_QBaseFillAlpha(ValueHolderC0* holder)
{
    return holder->fBaseFillAlpha;
}

// @f4 0x1403132d0  bsshader/shaders/BSEffectShaderData.h:175
// Stand-in for the object this getter reads.
struct ValueHolder
{
    uint64_t unk00; // 00
    uint64_t pNodeFilterFunction; // 08
    uint64_t spBaseTexture; // 10
    uint64_t spPaletteTexture; // 18
    uint64_t spBlockOutTexture; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float fBaseFillAlpha;    // 50
    float fBaseRimAlpha;    // 54
};

float BSEffectShaderData_QBaseRimAlpha(ValueHolder* holder)
{
    return holder->fBaseRimAlpha;
}

// @f4 0x1403132e0  bsshader/shaders/BSEffectShaderData.h:340
namespace ns_BSEffectShaderData_QNodeFilterFunction {
struct BSEffectShaderData {
    uint64_t unk00;
    void* pNodeFilterFunction;
    void* QNodeFilterFunction();
};

void* BSEffectShaderData::QNodeFilterFunction() {
    return pNodeFilterFunction;
}
}   // namespace ns_BSEffectShaderData_QNodeFilterFunction

// @f4 0x1403132f0  bsshader/shaders/BSEffectShaderData.h:185
// Stand-in for the object this getter reads.
struct ValueHolderF0
{
    uint64_t unk00; // 00
    uint64_t pNodeFilterFunction; // 08
    uint64_t spBaseTexture; // 10
    uint64_t spPaletteTexture; // 18
    uint64_t spBlockOutTexture; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float fBaseFillAlpha;    // 50
    float fBaseRimAlpha;    // 54
    float fUOffset;    // 58
};

float BSEffectShaderData_QUOffset(ValueHolderF0* holder)
{
    return holder->fUOffset;
}

// @f4 0x140313300  bsshader/shaders/BSEffectShaderData.h:195
// Stand-in for the object this getter reads.
struct ValueHolder00
{
    uint64_t unk00; // 00
    uint64_t pNodeFilterFunction; // 08
    uint64_t spBaseTexture; // 10
    uint64_t spPaletteTexture; // 18
    uint64_t spBlockOutTexture; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    float fUOffset;    // 58
    float fVOffset;    // 5C
};

float BSEffectShaderData_QVOffset(ValueHolder00* holder)
{
    return holder->fVOffset;
}

// @f4 0x140313310  bsshader/shaders/BSEffectShaderData.h:334
namespace ns_BSEffectShaderData_SetAlpha {
struct BSEffectShaderData {
    char m_pad[0x83];
    unsigned char bAlpha;
    void SetAlpha(bool v);
};

void BSEffectShaderData::SetAlpha(bool abAlpha) { bAlpha = abAlpha; }
}   // namespace ns_BSEffectShaderData_SetAlpha

// @f4 0x140313320  bsshader/shaders/BSEffectShaderData.h:260
namespace ns_BSEffectShaderData_SetAlphaDestBlend {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[116];
    int eDestBlend;
    void SetAlphaDestBlend(unsigned int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaDestBlend(unsigned int auiBlend) { eDestBlend = auiBlend; }
}   // namespace ns_BSEffectShaderData_SetAlphaDestBlend

// @f4 0x140313330  bsshader/shaders/BSEffectShaderData.h:250
namespace ns_BSEffectShaderData_SetAlphaSrcBlend {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[112];
    int eSrcBlend;
    void SetAlphaSrcBlend(unsigned int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaSrcBlend(unsigned int auiBlend) { eSrcBlend = auiBlend; }
}   // namespace ns_BSEffectShaderData_SetAlphaSrcBlend

// @f4 0x140313340  bsshader/shaders/BSEffectShaderData.h:280
namespace ns_BSEffectShaderData_SetAlphaTestRef {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[124];
    bool ucAlphaTestRef;
    void SetAlphaTestRef(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetAlphaTestRef(bool auiRef) { ucAlphaTestRef = auiRef; }
}   // namespace ns_BSEffectShaderData_SetAlphaTestRef

// @f4 0x140313350  bsshader/shaders/BSEffectShaderData.h:150
namespace ns_BSEffectShaderData_SetBaseFillAlpha {
// BSEffectShaderData::SetBaseFillAlpha: float setter at offset 0x50.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    float fBaseFillAlpha;
    void SetBaseFillAlpha(float v);
};
void BSEffectShaderData::SetBaseFillAlpha(float afAlpha) { fBaseFillAlpha = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetBaseFillAlpha

// @f4 0x140313360  bsshader/shaders/BSEffectShaderData.h:130
namespace ns_BSEffectShaderData_SetBaseFillScale {
// BSEffectShaderData::SetBaseFillScale: float setter at offset 0x4c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    int RimColor_a;
    float fBaseFillScale;
    void SetBaseFillScale(float v);
};
void BSEffectShaderData::SetBaseFillScale(float afBaseFillScale) { fBaseFillScale = afBaseFillScale; }
}   // namespace ns_BSEffectShaderData_SetBaseFillScale

// @f4 0x140313370  bsshader/shaders/BSEffectShaderData.h:180
namespace ns_BSEffectShaderData_SetBaseRimAlpha {
// BSEffectShaderData::SetBaseRimAlpha: float setter at offset 0x54.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int fBaseFillAlpha;
    float fBaseRimAlpha;
    void SetBaseRimAlpha(float v);
};
void BSEffectShaderData::SetBaseRimAlpha(float afAlpha) { fBaseRimAlpha = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetBaseRimAlpha

// @f4 0x140313380  bsshader/shaders/BSEffectShaderData.h:315
namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs {
struct BSEffectShaderData {
    char m_pad[0x80];
    unsigned char bBaseTextureProjectedUVs;
    void SetBaseTextureProjectedUVs(bool v);
};

void BSEffectShaderData::SetBaseTextureProjectedUVs(bool abProjected) { bBaseTextureProjectedUVs = abProjected; }
}   // namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs

// @f4 0x140313390  bsshader/shaders/BSEffectShaderData.h:99
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void BSEffectShaderData_SetBlockOutTexture(RefObject* rcx, RefObject* apTex)
{
    RefObject* self = rcx;
    RefObject* other = apTex;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}

// @f4 0x1403133c0  bsshader/shaders/BSEffectShaderData.h:240
namespace ns_BSEffectShaderData_SetBoundDiameter {
// BSEffectShaderData::SetBoundDiameter: float setter at offset 0x6c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    int fEdgeExponent;
    float fBoundDiameter;
    void SetBoundDiameter(float v);
};
void BSEffectShaderData::SetBoundDiameter(float afBoundDiameter) { fBoundDiameter = afBoundDiameter; }
}   // namespace ns_BSEffectShaderData_SetBoundDiameter

// @f4 0x1403133d0  bsshader/shaders/BSEffectShaderData.h:230
namespace ns_BSEffectShaderData_SetEdgeExponent {
// BSEffectShaderData::SetEdgeExponent: float setter at offset 0x68.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    float fEdgeExponent;
    void SetEdgeExponent(float v);
};
void BSEffectShaderData::SetEdgeExponent(float afEdgeExponent) { fEdgeExponent = afEdgeExponent; }
}   // namespace ns_BSEffectShaderData_SetEdgeExponent

// @f4 0x1403133e0  bsshader/shaders/BSEffectShaderData.h:140
namespace ns_BSEffectShaderData_SetFillAlpha {
// BSEffectShaderData::SetFillAlpha: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    float FillColor_a;
    void SetFillAlpha(float v);
};
void BSEffectShaderData::SetFillAlpha(float afAlpha) { FillColor_a = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetFillAlpha

// @f4 0x1403133f0  bsshader/shaders/BSEffectShaderData.h:295
namespace ns_BSEffectShaderData_SetGrayscaleToAlpha {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[126];
    bool bGrayscaleToAlpha;
    void SetGrayscaleToAlpha(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetGrayscaleToAlpha(bool abGrayscaleToAlpha) { bGrayscaleToAlpha = abGrayscaleToAlpha; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToAlpha

// @f4 0x140313400  bsshader/shaders/BSEffectShaderData.h:285
namespace ns_BSEffectShaderData_SetGrayscaleToColor {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[125];
    bool bGrayscaleToColor;
    void SetGrayscaleToColor(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetGrayscaleToColor(bool abGrayscaleToColor) { bGrayscaleToColor = abGrayscaleToColor; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToColor

// @f4 0x140313410  bsshader/shaders/BSEffectShaderData.h:326
namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha {
struct BSEffectShaderData {
    char m_pad[0x81];
    unsigned char bIgnoreBaseGeomTexAlpha;
    void SetIgnoreBaseGeometryTextureAlpha(bool v);
};

void BSEffectShaderData::SetIgnoreBaseGeometryTextureAlpha(bool abIgnore) { bIgnoreBaseGeomTexAlpha = abIgnore; }
}   // namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha

// @f4 0x140313420  bsshader/shaders/BSEffectShaderData.h:305
namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[127];
    bool bIgnoreTextureAlpha;
    void SetIgnoreTextureAlpha(bool value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetIgnoreTextureAlpha(bool abIgnore) { bIgnoreTextureAlpha = abIgnore; }
}   // namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha

// @f4 0x140313430  bsshader/shaders/BSEffectShaderData.h:330
namespace ns_BSEffectShaderData_SetLighting {
struct BSEffectShaderData {
    char m_pad[0x82];
    unsigned char bLighting;
    void SetLighting(bool v);
};

void BSEffectShaderData::SetLighting(bool abLit) { bLighting = abLit; }
}   // namespace ns_BSEffectShaderData_SetLighting

// @f4 0x140313440  bsshader/shaders/BSEffectShaderData.h:89
namespace ns_BSEffectShaderData_SetPaletteTexture {
// A reference-counted object that frees itself.  src: PDB 1.10.155 (name)
struct NiTexture {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long m_uiRefCount;
};

// src: PDB 1.10.155 (name)
struct BSEffectShaderData {
    char unknown000[0x18];
    NiTexture* spPaletteTexture;

    void BSEffectShaderData_SetPaletteTexture(NiTexture* other);
};

// Takes a reference to the new object and releases the old one.
void BSEffectShaderData::BSEffectShaderData_SetPaletteTexture(NiTexture* apTex)
{
    NiTexture* old = spPaletteTexture;
    if (old != apTex) {
        if (apTex)
            _InterlockedIncrement(&apTex->m_uiRefCount);
        spPaletteTexture = apTex;
        if (old && _InterlockedDecrement(&old->m_uiRefCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSEffectShaderData_SetPaletteTexture

// @f4 0x140313470  bsshader/shaders/BSEffectShaderData.h:170
namespace ns_BSEffectShaderData_SetRimAlpha {
// BSEffectShaderData::SetRimAlpha: float setter at offset 0x48.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    float RimColor_a;
    void SetRimAlpha(float v);
};
void BSEffectShaderData::SetRimAlpha(float afAlpha) { RimColor_a = afAlpha; }
}   // namespace ns_BSEffectShaderData_SetRimAlpha

// @f4 0x140313480  bsshader/shaders/BSEffectShaderData.h:160
// src: PDB 1.10.155 name BSEffectShaderData::SetRimColor; description (ours): copies the observed fields in order.
void BSEffectShaderData_SetRimColor(uint32_t* dest, const uint32_t* aColor) {
    fields::BSEffectShaderData* pThis = reinterpret_cast<fields::BSEffectShaderData*>(dest);
    reinterpret_cast<uint32_t&>(pThis->RimColor_r) = aColor[0];
    reinterpret_cast<uint32_t&>(pThis->RimColor_g) = aColor[1];
    reinterpret_cast<uint32_t&>(pThis->RimColor_b) = aColor[2];
    reinterpret_cast<uint32_t&>(pThis->RimColor_a) = aColor[3];
}

// @f4 0x1403134a0  bsshader/shaders/BSEffectShaderData.h:190
namespace ns_BSEffectShaderData_SetUOffset {
// BSEffectShaderData::SetUOffset: float setter at offset 0x58.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    float fUOffset;
    void SetUOffset(float v);
};
void BSEffectShaderData::SetUOffset(float afOffset) { fUOffset = afOffset; }
}   // namespace ns_BSEffectShaderData_SetUOffset

// @f4 0x1403134b0  bsshader/shaders/BSEffectShaderData.h:210
namespace ns_BSEffectShaderData_SetUScale {
// BSEffectShaderData::SetUScale: float setter at offset 0x60.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    float fUScale;
    void SetUScale(float v);
};
void BSEffectShaderData::SetUScale(float afScale) { fUScale = afScale; }
}   // namespace ns_BSEffectShaderData_SetUScale

// @f4 0x1403134c0  bsshader/shaders/BSEffectShaderData.h:200
namespace ns_BSEffectShaderData_SetVOffset {
// BSEffectShaderData::SetVOffset: float setter at offset 0x5c.
// src: reasoned â€” movss setter shape.
class NiTexture;
struct BSEffectShaderData {
    void* f00;
    void* pNodeFilterFunction;
    NiTexture* spBaseTexture;
    NiTexture* spPaletteTexture;
    NiTexture* spBlockOutTexture;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    int fUOffset;
    float fVOffset;
    void SetVOffset(float v);
};
void BSEffectShaderData::SetVOffset(float afOffset) { fVOffset = afOffset; }
}   // namespace ns_BSEffectShaderData_SetVOffset

// @f4 0x1403134d0  bsshader/shaders/BSEffectShaderData.h:220
struct ObjectWithFloat64 {
  void *unk00;
  void *pNodeFilterFunction;
  void *spBaseTexture;
  void *spPaletteTexture;
  void *spBlockOutTexture;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  float fUScale;
  float fVScale;
};

void BSEffectShaderData_SetVScale(ObjectWithFloat64 *object, float afScale) {
  object->fVScale = afScale;
}

// @f4 0x1403134e0  bsshader/shaders/BSEffectShaderData.h:270
namespace ns_BSEffectShaderData_SetZTestFunc {
// Stand-in for the owner class until include/ defines it.
struct BSEffectShaderData {
    uint8_t unknown0[120];
    int eZTestFunc;
    void SetZTestFunc(int value);
};

// Stores the incoming value into the object's field.
void BSEffectShaderData::SetZTestFunc(int aeTest) { eZTestFunc = aeTest; }
}   // namespace ns_BSEffectShaderData_SetZTestFunc

// @f4 0x1429c3380  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESEffectShader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESEffectShader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESEffectShader, 0);
}

// @f4 0x1429c3400  shared/tesforms/objects/TESEffectShader.cpp:66
namespace ns_init_sEffectShaderFactory {
extern void* sEffectShaderFactory;
extern void* ConcreteObjectFormFactory_TESEffectShader_88_31_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEffectShaderFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEffectShaderFactory()
{
	IFormFactory_RegisterFormFactory(0x58, &sEffectShaderFactory);
	sEffectShaderFactory = ConcreteObjectFormFactory_TESEffectShader_88_31_6_vftable;
	atexit_atonexit(atexit_sEffectShaderFactory);
}
}   // namespace ns_init_sEffectShaderFactory

// @f4 0x142b63cf0
namespace ns_atexit_TESEffectShader_StartEffectShader_screenDustGeomName {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'TESEffectShader::StartEffectShader::screenDustGeomName'

extern char screenDustGeomName_TESEffectShader;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenDustGeomName() { BSFixedString_dtor(&screenDustGeomName_TESEffectShader); }
}   // namespace ns_atexit_TESEffectShader_StartEffectShader_screenDustGeomName

// @f4 0x142b63d00
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'TESEffectShader::StartEffectShader::screenGeomName'

extern char screenGeomName;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenGeomName() { BSFixedString_dtor(&screenGeomName); }
