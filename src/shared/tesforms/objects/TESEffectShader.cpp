// Functions of shared/tesforms/objects/TESEffectShader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <math.h>
#include <new>

// @f4 0x14030fe40
namespace ns_TESEffectShader_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_3763db3e_ctor

// @f4 0x14030fe60
namespace ns_TESEffectShader_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESEffectShader_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESEffectShader_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESEffectShader_lambda_3763db3e_operator_call

// @f4 0x14030fea0
namespace ns_TESEffectShader_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESEffectShader_lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_b4f61d57_ctor

// @f4 0x14030fec0
namespace ns_TESEffectShader_lambda_b4f61d57_operator_call {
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
    bool* passed;
    EntryPredicate* predicate;

    uint32_t TESEffectShader_lambda_b4f61d57_operator_call(const void* collection, const VisitEntry* entry);
};

uint32_t AccumulatingVisitor::TESEffectShader_lambda_b4f61d57_operator_call(const void*, const VisitEntry* entry)
{
    if (entry)
        *passed &= predicate->Accept(entry);
    return 1;
}
}   // namespace ns_TESEffectShader_lambda_b4f61d57_operator_call

// @f4 0x14030ff20
namespace ns_TESEffectShader_lambda_8070c6ed_operator_call {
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
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESEffectShader_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_TESEffectShader_lambda_8070c6ed_operator_call

// @f4 0x14030ff80
namespace ns_EffectShaderData_LoadFrom {
struct SoundDescriptor;

struct ShaderData {
    uint32_t sourceBlend;
    uint32_t blendOperation;
    uint32_t depthTest;
    uint32_t fillColor1;
    float fillFadeInTime;
    float fillHoldTime;
    float fillFadeOutTime;
    float fillPersistentAlpha;
    float fillPulseAmplitude;
    float fillPulseFrequency;
    float fillScrollU;
    float fillScrollV;
    float edgeFalloff;
    uint32_t edgeColor;
    float edgeFadeInTime;
    float edgeHoldTime;
    float edgeFadeOutTime;
    float edgePersistentAlpha;
    float edgePulseAmplitude;
    float edgePulseFrequency;
    float fillFullAlpha;
    float edgeFullAlpha;
    uint32_t destinationBlend;
    float holeStartTime;
    float holeEndTime;
    float holeStartValue;
    float holeEndValue;
    SoundDescriptor* ambientSound;
    uint32_t fillColor2;
    uint32_t fillColor3;
    float fillColorScales[3];
    float fillColorTimes[3];
    uint32_t flags;
    float textureScaleU;
    float textureScaleV;
    uint8_t extraShaderOption;
};

struct ShaderRecordReader {
    const uint8_t* buffer;
    uint32_t size;
    const uint8_t* cursor;
    uint16_t formVersion;

    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = reinterpret_cast<uint8_t*>(&value);
        for (size_t index = 0; index < sizeof(value); ++index) {
            bytes[index] = *cursor;
            ++cursor;
        }
    }

    void Skip(size_t size)
    {
        cursor += size;
    }
};

void EffectShaderData_LoadFrom(ShaderData* shader, ShaderRecordReader& reader)
{
    uint32_t ambientSoundId = 0;
    if (reader.formVersion >= 106) {
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        reader.Read(shader->extraShaderOption);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
    } else {
        reader.Skip(1);
        reader.Read(shader->sourceBlend);
        reader.Read(shader->blendOperation);
        reader.Read(shader->depthTest);
        reader.Read(shader->fillColor1);
        reader.Read(shader->fillFadeInTime);
        reader.Read(shader->fillHoldTime);
        reader.Read(shader->fillFadeOutTime);
        reader.Read(shader->fillPersistentAlpha);
        reader.Read(shader->fillPulseAmplitude);
        reader.Read(shader->fillPulseFrequency);
        reader.Read(shader->fillScrollU);
        reader.Read(shader->fillScrollV);
        reader.Read(shader->edgeFalloff);
        reader.Read(shader->edgeColor);
        reader.Read(shader->edgeFadeInTime);
        reader.Read(shader->edgeHoldTime);
        reader.Read(shader->edgeFadeOutTime);
        reader.Read(shader->edgePersistentAlpha);
        reader.Read(shader->edgePulseAmplitude);
        reader.Read(shader->edgePulseFrequency);
        reader.Read(shader->fillFullAlpha);
        reader.Read(shader->edgeFullAlpha);
        reader.Read(shader->destinationBlend);
        reader.Skip(152); // Legacy particle and add-on fields.
        reader.Read(shader->holeStartTime);
        reader.Read(shader->holeEndTime);
        reader.Read(shader->holeStartValue);
        reader.Read(shader->holeEndValue);
        reader.Skip(44); // Legacy edge and add-on animation fields.
        reader.Read(ambientSoundId);
        reader.Read(shader->fillColor2);
        reader.Read(shader->fillColor3);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorScales[key]);
        for (size_t key = 0; key < 3; ++key)
            reader.Read(shader->fillColorTimes[key]);
        reader.Skip(40); // Legacy particle color and frame settings.
        reader.Read(shader->flags);
        reader.Read(shader->textureScaleU);
        reader.Read(shader->textureScaleV);
        reader.Skip(2); // Legacy emit depth.
    }
    shader->ambientSound = reinterpret_cast<SoundDescriptor*>(static_cast<uintptr_t>(ambientSoundId));
}
}   // namespace ns_EffectShaderData_LoadFrom

// @f4 0x1403110f0
namespace ns_TESEffectShader_ctor {
uint64_t TESForm_ctor();
uint64_t TESModel_ctor(uint64_t);
uint64_t TESTexture_ctor(uint64_t);

extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];

uint64_t TESEffectShader_ctor(uint64_t arg1)
{
    TESForm_ctor();
    TESModel_ctor(arg1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESForm);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(TESEffectShader_vftable_TESModel);
    TESTexture_ctor(arg1 + 0xf8);
    TESTexture_ctor(arg1 + 0x108);
    TESTexture_ctor(arg1 + 0x118);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = 0;
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x58;
    return arg1;
}
}   // namespace ns_TESEffectShader_ctor

// @f4 0x140311170
namespace ns_TESEffectShader_dtor {
struct Object;
struct Object2;

struct Object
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
    Object2* m128; // +0x128
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char TESEffectShader_vftable_TESForm[];
extern unsigned char TESEffectShader_vftable_TESModel[];
void TESForm_dtor(void*);
void TESModel_dtor(void*);
void TESTexture_dtor(void*);

void TESEffectShader_dtor(Object* apArg1)
{
    apArg1->m0 = TESEffectShader_vftable_TESForm;
    apArg1->m20 = TESEffectShader_vftable_TESModel;
    if (apArg1->m128 != 0)
    {
        Object2* value = apArg1->m128;
        long count0 = _InterlockedDecrement((long*)&apArg1->m128->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    TESTexture_dtor(&apArg1->m118);
    TESTexture_dtor(&apArg1->m108);
    TESTexture_dtor(&apArg1->mf8);
    TESModel_dtor(&apArg1->m20);
    TESForm_dtor(apArg1);
}
}   // namespace ns_TESEffectShader_dtor

// @f4 0x140311200
namespace ns_TESEffectShader_InitializeData {
// Does nothing (an empty override or callback).
void TESEffectShader_InitializeData()
{
}
}   // namespace ns_TESEffectShader_InitializeData

// @f4 0x140311210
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

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

    EffectShaderData m_data;                // 50 DATA / DNAM
    TESTexture m_fillTexture;               // f8 ICON
    TESTexture m_holesTexture;              // 108 NAM7
    TESTexture m_membranePaletteTexture;    // 118 NAM8
};

// src: symbol map (TESEffectShader::Load)
bool TESEffectShader::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x58)
        return false;
    ClearData();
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
        case CHUNK_MODL:
        case CHUNK_MODT:
            LoadModelChunk(file);
            break;
        case CHUNK_ICON:
            m_fillTexture.LoadTextureChunk(file);
            break;
        case CHUNK_NAM7:
            m_holesTexture.LoadTextureChunk(file);
            break;
        case CHUNK_NAM8:
            m_membranePaletteTexture.LoadTextureChunk(file);
            break;
        case CHUNK_DATA:
            if (file->m_formVersion < 0x3e)
                LoadData(file, &m_data, sizeof(m_data));
            else
                LoadData(file, 0, 0);
            break;
        case CHUNK_DNAM: {
            BSStreamer::ScrapStreamer stream;
            stream.m_size = file->m_chunkSize;
            stream.Allocate();
            stream.Start(file->m_formVersion);
            if (file->GetChunkData(stream.m_data, stream.m_size))
                m_data.LoadFrom(stream);
            stream.Free();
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
}   // namespace ns_TESEffectShader_Load

// @f4 0x140311510
namespace ns_TESEffectShader_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t BGSAudio_GetSoundDescriptor_uint(uint32_t);

void TESEffectShader_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc0);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            outputValue1 = value191;
            const uint64_t callResult401 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult401);
            const uint32_t value581 = outputValue1;
            const uint64_t callResult621 = BGSAudio_GetSoundDescriptor_uint(value581);
            *reinterpret_cast<uint64_t*>(arg1 + 0xc0) = callResult621;
        }
        TESForm_SetInitialized(arg1, 1);
    }
}
}   // namespace ns_TESEffectShader_InitItemImpl

// @f4 0x140311af0
namespace ns_TESEffectShader_StartEffectShader {
struct NiAVObject;
struct EffectTarget;
struct ChildObject;

struct LocalBSFixedString {
    const char* unk00;
};

struct EffectTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual bool unk1d8();

    uint8_t unk08Pad[0x28];
    uint64_t unk30Value;
};

struct BSEffectShaderData {
    void* unk00;
    bool (*unk08)(void* target);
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
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual ChildObject* unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void* unk40();

    void* unk08Data;
    LocalBSFixedString name;
    uint8_t unk18Pad[0x120];
    EffectTarget* unk138;
};

struct TESEffectShader {
    uint8_t unk00[0xe8];
    uint32_t flags;
};

extern LocalBSFixedString screenGeomName;
extern uint32_t S19_TESEffectShader;
extern LocalBSFixedString screenDustGeomName_TESEffectShader;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenGeomName;
extern uint8_t atexit_TESEffectShader_StartEffectShader_screenDustGeomName;

void BSFixedString_ctor_char(LocalBSFixedString* string, const char* value);
void atexit_atonexit(void* table);
void BSShaderProperty_SetEffectShaderData(EffectTarget* user, BSEffectShaderData* block);

static inline bool ReadFlag(const bool* flag)
{
    return *flag;
}

uint32_t TESEffectShader_StartEffectShader(TESEffectShader* shader, NiAVObject* object,
                       BSEffectShaderData* effectData, bool useAll)
{
    EffectTarget* target;
    uint32_t result = 0;
    if (object == 0)
        goto done;

    if (object->unk40() != 0)
    {
        uint32_t flags = S19_TESEffectShader;
        target = object->unk138;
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
        if (target == 0)
            goto done;
        if (!target->unk1d8())
            goto done;
        if (object->name.unk00 == screenGeomName.unk00)
            goto done;
        if (object->name.unk00 == screenDustGeomName_TESEffectShader.unk00)
            goto done;

        unsigned char flagByte = static_cast<unsigned char>(shader->flags >> 5);
        if ((flagByte & 1) != 0)
        {
            uint64_t value = target->unk30Value;
            if ((value & 0x400) > 0)
                goto checkFlag;
            if ((value & 0x200000) <= 0)
                goto done;
        }

checkFlag:
        if (ReadFlag(&useAll))
        {
            if ((target->unk30Value & 0x2000000000000ULL) <= 0)
                goto done;
        }
        result = 1;
        BSShaderProperty_SetEffectShaderData(target, effectData);
        goto done;
    }

    {
        ChildObject* children = object->unk20();
        if (children == 0)
            goto done;
        if (effectData != 0)
        {
            if (effectData->unk08 != 0)
            {
                if (effectData->unk08(&children->unk10))
                    goto done;
            }
        }
        for (uint32_t index = 0; index < children->count; ++index)
        {
            NiAVObject* child = children->items[index];
            result += TESEffectShader_StartEffectShader(shader, child, effectData, ReadFlag(&useAll));
        }
    }

done:
    return result;
}
}   // namespace ns_TESEffectShader_StartEffectShader

// @f4 0x140311cc0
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
    virtual void* slot1() {}
    virtual void* slot2() {}
    virtual void* slot3() {}
    virtual NiNode* IsNode_2() { return nullptr; }   // slot 4, vtable +0x20
    virtual void* slot5() {}
    virtual void* slot6() {}
    virtual void* slot7() {}
    virtual NiAVObject* IsGeometry() { return nullptr; }   // slot 8, vtable +0x40

    char pad[0x130];
    BSShaderProperty* m_spControllers;   // 0x138
};

// NiNode  // src: PDB 1.10.155
struct NiNode {
    char pad0[0x10];
    BSFixedString m_kName;   // 0x10
    char pad1[0x110];
    NiAVObject** m_pChildren;   // 0x128
    char pad2[0x2];
    unsigned short m_usSize;   // 0x132
};

// TESEffectShader  // src: PDB 1.10.155
struct TESEffectShader {};

extern "C" long _InterlockedDecrement(volatile long* value);

// TESEffectShader::StopEffectShader  // src: PDB 1.10.155
void TESEffectShader_StopEffectShader(TESEffectShader* apEffectShader, NiAVObject* apObject,
                   BSEffectShaderData* apEffectShaderData)
{
    if (apObject == nullptr)
        return;

    if (apObject->IsGeometry() != nullptr) {
        BSShaderProperty* pShader = apObject->m_spControllers;
        if (pShader == nullptr)
            return;
        BSEffectShaderData* pEffectData = pShader->pEffectData;
        if (pEffectData != apEffectShaderData)
            return;
        pShader->iLastRenderPassState = 0x7FFFFFFF;
        if (pEffectData != nullptr && _InterlockedDecrement(&pEffectData->uiRefCount) == 0) {
            BSEffectShaderData* pToDelete = pShader->pEffectData;
            if (pToDelete != nullptr)
                BSEffectShaderData_scalar_deleting_dtor(pToDelete, 1);
        }
        pShader->pEffectData = nullptr;
        BSShaderProperty_ClearRenderPasses(pShader);
    } else {
        NiNode* pNode = apObject->IsNode_2();
        if (pNode == nullptr)
            return;
        if (apEffectShaderData != nullptr) {
            bool (*pFilter)(const BSFixedString*) = apEffectShaderData->pNodeFilterFunction;
            if (pFilter != nullptr && pFilter(&pNode->m_kName))
                return;
        }
        for (unsigned int i = 0; i < pNode->m_usSize;
             TESEffectShader_StopEffectShader(apEffectShader, pNode->m_pChildren[i++], apEffectShaderData))
        {
        }
    }
}
}   // namespace ns_TESEffectShader_StopEffectShader

// @f4 0x140312270
namespace ns_TESEffectShader_AnimateFillEffectAlpha {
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
	float fFillEffectFadeInTime;       // +0x60
	float fFillEffectFullTime;         // +0x64
	float fFillEffectFadeOutTime;      // +0x68
	float fFillEffectPersistentAlpha;  // +0x6c
	uint8_t _pad1[0x30];
	float fFillEffectFullAlpha;        // +0xa0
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
		fFillEffectFadeInTime,
		fFillEffectFadeOutTime,
		fFillEffectFullTime,
		fFillEffectFullAlpha,
		fFillEffectPersistentAlpha,
		0.05f);
}
}   // namespace ns_TESEffectShader_AnimateFillEffectAlpha

// @f4 0x1403122e0
namespace ns_TESEffectShader_AnimateEdgeEffectAlpha {
extern float fEffectShaderFillEdgeMinFadeRate_uValue_str;

struct ObjectState {
    uint8_t unk00[0x88];
    float unk88;
    float unk8c;
    float unk90;
    volatile float unk94;
    uint8_t unk98[0xc];
    float unka4;
    __forceinline ObjectState(const ObjectState& rhs_) { unk88 = rhs_.unk88; unk8c = rhs_.unk8c; unk90 = rhs_.unk90; unk94 = rhs_.unk94; unka4 = rhs_.unka4; memcpy(unk00, rhs_.unk00, sizeof(unk00)); memcpy(unk98, rhs_.unk98, sizeof(unk98)); }
    ObjectState() {}
};

void TESEffectShader_AnimateValue(ObjectState* state, float f1, float f2, float f3,
                   uint8_t flag, float v1, float v2, float v3, float v4,
                   float v5, float v6);

void TESEffectShader_AnimateEdgeEffectAlpha(ObjectState* state, float f1, float f2, float f3, uint8_t flag)
{
    TESEffectShader_AnimateValue(state, f1, f2, f3, flag,
                  state->unk88, state->unk90, state->unk8c, state->unka4,
                  state->unk94, fEffectShaderFillEdgeMinFadeRate_uValue_str);
}
}   // namespace ns_TESEffectShader_AnimateEdgeEffectAlpha

// @f4 0x140312450
namespace ns_TESEffectShader_CalculateEdgeEffectPulse {
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateObjectSineWave(const void *object, float phase) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(NI_TWO_PI_TESEffectShader * phase *
              *reinterpret_cast<const float *>(data + 0x9C)) *
         *reinterpret_cast<const float *>(data + 0x98);
}
}   // namespace ns_TESEffectShader_CalculateEdgeEffectPulse

// @f4 0x140312490
namespace ns_TESEffectShader_CalculateFillEffectPulse {
extern float NI_TWO_PI_TESEffectShader;
// src: reasoned — evaluates a sine wave from frequency and amplitude
// parameters.
float EvaluateSecondarySineWave(const void *object, float phase) {
  const uint8_t *data = static_cast<const uint8_t *>(object);
  return sinf(NI_TWO_PI_TESEffectShader * phase *
              *reinterpret_cast<const float *>(data + 0x74)) *
         *reinterpret_cast<const float *>(data + 0x70);
}
}   // namespace ns_TESEffectShader_CalculateFillEffectPulse

// @f4 0x1403124c0
namespace ns_TESEffectShader_GetFullEffectTime {
struct Bounds
{
    char pad00[0x60];
    float minX;
    float minY;
    float minZ;
    char pad6c[0x1c];
    float maxX;
    float maxY;
    float maxZ;
};

float TESEffectShader_GetFullEffectTime(const Bounds* bounds)
{
    float maxSum = bounds->maxY + bounds->maxX + bounds->maxZ;
    float minSum = bounds->minY + bounds->minX + bounds->minZ;
    if (maxSum > minSum)
        return maxSum;
    return minSum;
}
}   // namespace ns_TESEffectShader_GetFullEffectTime

// @f4 0x140312500
namespace ns_TESEffectShader_GetFadeInTime {
struct Bounds {
    uint8_t unk00[0x60];
    float x60;
    float y64;
    uint8_t unk68[0x20];
    float x88;
    float y8C;
};

// The larger of the two sums.
float TESEffectShader_GetFadeInTime(Bounds* bounds)
{
    float second = bounds->y8C + bounds->x88;
    float first = bounds->y64 + bounds->x60;
    return second > first ? second : first;
}
}   // namespace ns_TESEffectShader_GetFadeInTime

// @f4 0x140312530
namespace ns_CreateNiColorA {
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
}   // namespace ns_CreateNiColorA

// @f4 0x1403125c0
namespace ns_OldEffectShaderFlags_MapShaderFlag {
// src: PC_PDB_2019 0x1403125c0
unsigned int LocalFn(int flag) {
    unsigned int res = 1;
    switch (flag) {
    case 1:
        res = 1;
        break;
    case 2:
        res = 2;
        break;
    case 4:
        res = 4;
        break;
    case 8:
        res = 8;
        break;
    case 16:
        res = 16;
        break;
    case 32:
        res = 32;
        break;
    case 64:
        res = 64;
        break;
    case 128:
        res = 128;
        break;
    default:
        break;
    }
    return res;
}
}   // namespace ns_OldEffectShaderFlags_MapShaderFlag

// @f4 0x1403126d0
namespace ns_CheckNodeFilter {
struct CheckNodeFilter_Object
{
    uint8_t unk00[0x08];
    void* func;
};

extern "C" uint8_t CheckNodeFilter(CheckNodeFilter_Object* rcx, void* rdx)
{
    if (rcx != nullptr)
    {
        void* func = rcx->func;
        if (func != nullptr)
        {
            typedef uint8_t (*FuncPtr)(void*);
            return ((FuncPtr)func)(rdx);
        }
    }

    return 0;
}
}   // namespace ns_CheckNodeFilter

// @f4 0x1403126f0
namespace ns_TESEffectShader_lambda_af771232_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESEffectShader_lambda_af771232_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESEffectShader_lambda_af771232_ctor

// @f4 0x140312700
namespace ns_TESEffectShader_lambda_af771232_operator_call {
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
}   // namespace ns_TESEffectShader_lambda_af771232_operator_call

// @f4 0x140312780
namespace ns_TESEffectShader_lambda_e3f69281_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESEffectShader_lambda_e3f69281_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESEffectShader_lambda_e3f69281_operator_call

// @f4 0x140312810
namespace ns_TESEffectShader_lambda_da7e51ac_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESEffectShader_lambda_da7e51ac_operator_call

// @f4 0x140312860
namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESEffectShader_lambda_da7e51ac_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESEffectShader_lambda_da7e51ac_helper_func_cdecl

// @f4 0x1403128e0
namespace ns_TESEffectShader_lambda_e833d366_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESEffectShader_lambda_e833d366_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESEffectShader_lambda_e833d366_operator_call

// @f4 0x140312900
namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESEffectShader_lambda_e833d366_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESEffectShader_lambda_e833d366_helper_func_cdecl

// @f4 0x140312d90
namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor {
class TESForm;
class TESEffectShader;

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
ConcreteFormFactory<TESEffectShader, 88>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(88, this);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_ctor

// @f4 0x140312e10
namespace ns_ConcreteFormFactory_TESEffectShader_88_dtor {
class TESForm;
class TESEffectShader;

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

// @f4 0x140313020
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

// @f4 0x140313200
namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESEffectShaderFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x58);
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormID

// @f4 0x140313210
namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESEffectShader_88_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESEffectShader_88_GetFormName

// @f4 0x140313220
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESEffectShader factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESEffectShaderFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectCategory

// @f4 0x140313230
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectName

// @f4 0x140313240
namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectType {
int ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectType()
{
    return 31;
}
}   // namespace ns_ConcreteObjectFormFactory_TESEffectShader_88_31_6_GetObjectType

// @f4 0x140313250
namespace ns_TESEffectShader_GetTextureBlendModeDest {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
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
    unsigned int unka8;
};

unsigned int TESEffectShader_GetTextureBlendModeDest(C* self)
{
    return self->unka8;
}
}   // namespace ns_TESEffectShader_GetTextureBlendModeDest

// @f4 0x140313260
namespace ns_TESEffectShader_GetTextureBlendModeSource {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[80];
    int value;
};

// Reads the value through argument 1.
int TESEffectShader_GetTextureBlendModeSource(Owner* p) { return p->value; }
}   // namespace ns_TESEffectShader_GetTextureBlendModeSource

// @f4 0x140313270
namespace ns_TESEffectShader_GetTextureZTestFunction {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[88];
    int value;
};

// Reads the value through argument 1.
int TESEffectShader_GetTextureZTestFunction(Owner* p) { return p->value; }
}   // namespace ns_TESEffectShader_GetTextureZTestFunction

// @f4 0x140313280
namespace ns_TESEffectShader_IsFlagSet {
// TESEffectShader::IsFlagSet  // src: PDB 1.10.155
struct TESEffectShader
{
    char pad_0x00[0xE8];
    unsigned int uiFlags;
};

bool __fastcall TESEffectShader_IsFlagSet(TESEffectShader *a_this, unsigned int aeFlag)
{
    return (aeFlag & a_this->uiFlags) != 0;
}
}   // namespace ns_TESEffectShader_IsFlagSet

// @f4 0x140313290
namespace ns_NiMax_float {
// The larger of two floats (the second when they are equal or unordered).
float NiMax(float a_first, float a_second)
{
	return a_first > a_second ? a_first : a_second;
}
}   // namespace ns_NiMax_float

// @f4 0x1403132b0
namespace ns_TESEffectShader_QAmbientSound {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* TESEffectShader_QAmbientSound(Obj* self) { return self->m_value; }
}   // namespace ns_TESEffectShader_QAmbientSound

// @f4 0x1403132c0
namespace ns_BSEffectShaderData_QBaseFillAlpha {
// Stand-in for the object this getter reads.
struct ValueHolderC0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
};

float BSEffectShaderData_QBaseFillAlpha(ValueHolderC0* holder)
{
    return holder->unk50;
}
}   // namespace ns_BSEffectShaderData_QBaseFillAlpha

// @f4 0x1403132d0
namespace ns_BSEffectShaderData_QBaseRimAlpha {
// Stand-in for the object this getter reads.
struct ValueHolder
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
};

float BSEffectShaderData_QBaseRimAlpha(ValueHolder* holder)
{
    return holder->unk54;
}
}   // namespace ns_BSEffectShaderData_QBaseRimAlpha

// @f4 0x1403132e0
namespace ns_BSEffectShaderData_QNodeFilterFunction {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSEffectShaderData_QNodeFilterFunction(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSEffectShaderData_QNodeFilterFunction

// @f4 0x1403132f0
namespace ns_BSEffectShaderData_QUOffset {
// Stand-in for the object this getter reads.
struct ValueHolderF0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    float unk50;    // 50
    float unk54;    // 54
    float unk58;    // 58
};

float BSEffectShaderData_QUOffset(ValueHolderF0* holder)
{
    return holder->unk58;
}
}   // namespace ns_BSEffectShaderData_QUOffset

// @f4 0x140313300
namespace ns_BSEffectShaderData_QVOffset {
// Stand-in for the object this getter reads.
struct ValueHolder00
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    uint64_t unk38; // 38
    uint64_t unk40; // 40
    uint64_t unk48; // 48
    uint64_t unk50; // 50
    float unk58;    // 58
    float unk5c;    // 5C
};

float BSEffectShaderData_QVOffset(ValueHolder00* holder)
{
    return holder->unk5c;
}
}   // namespace ns_BSEffectShaderData_QVOffset

// @f4 0x140313310
namespace ns_BSEffectShaderData_SetAlpha {
struct Obj {
    char m_pad[0x83];
    unsigned char m_value;
};

void BSEffectShaderData_SetAlpha(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSEffectShaderData_SetAlpha

// @f4 0x140313320
namespace ns_BSEffectShaderData_SetAlphaDestBlend {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[116];
    int value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetAlphaDestBlend(Owner* p, int value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetAlphaDestBlend

// @f4 0x140313330
namespace ns_BSEffectShaderData_SetAlphaSrcBlend {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[112];
    int value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetAlphaSrcBlend(Owner* p, int value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetAlphaSrcBlend

// @f4 0x140313340
namespace ns_BSEffectShaderData_SetAlphaTestRef {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[124];
    bool value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetAlphaTestRef(Owner* p, bool value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetAlphaTestRef

// @f4 0x140313350
namespace ns_BSEffectShaderData_SetBaseFillAlpha {
// BSEffectShaderData_SetBaseFillAlpha: float setter at offset 0x50.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    float value;
};
void BSEffectShaderData_SetBaseFillAlpha(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetBaseFillAlpha

// @f4 0x140313360
namespace ns_BSEffectShaderData_SetBaseFillScale {
// BSEffectShaderData_SetBaseFillScale: float setter at offset 0x4c.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    int pad48;
    float value;
};
void BSEffectShaderData_SetBaseFillScale(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetBaseFillScale

// @f4 0x140313370
namespace ns_BSEffectShaderData_SetBaseRimAlpha {
// BSEffectShaderData_SetBaseRimAlpha: float setter at offset 0x54.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int pad50;
    float value;
};
void BSEffectShaderData_SetBaseRimAlpha(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetBaseRimAlpha

// @f4 0x140313380
namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs {
struct Obj {
    char m_pad[0x80];
    unsigned char m_value;
};

void BSEffectShaderData_SetBaseTextureProjectedUVs(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSEffectShaderData_SetBaseTextureProjectedUVs

// @f4 0x140313390
namespace ns_BSEffectShaderData_SetBlockOutTexture {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void BSEffectShaderData_SetBlockOutTexture(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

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
}   // namespace ns_BSEffectShaderData_SetBlockOutTexture

// @f4 0x1403133c0
namespace ns_BSEffectShaderData_SetBoundDiameter {
// BSEffectShaderData_SetBoundDiameter: float setter at offset 0x6c.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    int pad68;
    float value;
};
void BSEffectShaderData_SetBoundDiameter(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetBoundDiameter

// @f4 0x1403133d0
namespace ns_BSEffectShaderData_SetEdgeExponent {
// BSEffectShaderData_SetEdgeExponent: float setter at offset 0x68.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    void* f60;
    float value;
};
void BSEffectShaderData_SetEdgeExponent(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetEdgeExponent

// @f4 0x1403133e0
namespace ns_BSEffectShaderData_SetFillAlpha {
// BSEffectShaderData_SetFillAlpha: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    float value;
};
void BSEffectShaderData_SetFillAlpha(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetFillAlpha

// @f4 0x1403133f0
namespace ns_BSEffectShaderData_SetGrayscaleToAlpha {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[126];
    bool value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetGrayscaleToAlpha(Owner* p, bool value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToAlpha

// @f4 0x140313400
namespace ns_BSEffectShaderData_SetGrayscaleToColor {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[125];
    bool value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetGrayscaleToColor(Owner* p, bool value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetGrayscaleToColor

// @f4 0x140313410
namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha {
struct Obj {
    char m_pad[0x81];
    unsigned char m_value;
};

void BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSEffectShaderData_SetIgnoreBaseGeometryTextureAlpha

// @f4 0x140313420
namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[127];
    bool value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetIgnoreTextureAlpha(Owner* p, bool value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetIgnoreTextureAlpha

// @f4 0x140313430
namespace ns_BSEffectShaderData_SetLighting {
struct Obj {
    char m_pad[0x82];
    unsigned char m_value;
};

void BSEffectShaderData_SetLighting(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace ns_BSEffectShaderData_SetLighting

// @f4 0x140313440
namespace ns_BSEffectShaderData_SetPaletteTexture {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void BSEffectShaderData_SetPaletteTexture(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSEffectShaderData_SetPaletteTexture(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSEffectShaderData_SetPaletteTexture

// @f4 0x140313470
namespace ns_BSEffectShaderData_SetRimAlpha {
// BSEffectShaderData_SetRimAlpha: float setter at offset 0x48.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    float value;
};
void BSEffectShaderData_SetRimAlpha(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetRimAlpha

// @f4 0x140313480
namespace ns_BSEffectShaderData_SetRimColor {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44AndCTo48(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
    dest[18] = src[3];
}
}   // namespace ns_BSEffectShaderData_SetRimColor

// @f4 0x1403134a0
namespace ns_BSEffectShaderData_SetUOffset {
// BSEffectShaderData_SetUOffset: float setter at offset 0x58.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    float value;
};
void BSEffectShaderData_SetUOffset(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetUOffset

// @f4 0x1403134b0
namespace ns_BSEffectShaderData_SetUScale {
// BSEffectShaderData_SetUScale: float setter at offset 0x60.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    void* f58;
    float value;
};
void BSEffectShaderData_SetUScale(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetUScale

// @f4 0x1403134c0
namespace ns_BSEffectShaderData_SetVOffset {
// BSEffectShaderData_SetVOffset: float setter at offset 0x5c.
// src: reasoned â€” movss setter shape.
struct Self {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    void* f50;
    int pad58;
    float value;
};
void BSEffectShaderData_SetVOffset(Self* self, float v) { self->value = v; }
}   // namespace ns_BSEffectShaderData_SetVOffset

// @f4 0x1403134d0
namespace ns_BSEffectShaderData_SetVScale {
struct ObjectWithFloat64 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  void *unk20;
  void *unk28;
  void *unk30;
  void *unk38;
  void *unk40;
  void *unk48;
  void *unk50;
  void *unk58;
  uint32_t unk60;
  float value64;
};

void BSEffectShaderData_SetVScale(ObjectWithFloat64 *object, float value) {
  object->value64 = value;
}
}   // namespace ns_BSEffectShaderData_SetVScale

// @f4 0x1403134e0
namespace ns_BSEffectShaderData_SetZTestFunc {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[120];
    int value;
};

// Stores the incoming value into the object's field.
void BSEffectShaderData_SetZTestFunc(Owner* p, int value) { p->value = value; }
}   // namespace ns_BSEffectShaderData_SetZTestFunc

// @f4 0x1429c3380
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESEffectShader {
extern unsigned char EmptyIdentifierSC_TESEffectShader[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESEffectShader()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESEffectShader, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESEffectShader

// @f4 0x1429c3400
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
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenDustGeomName_TESEffectShader;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenDustGeomName() { BSFixedString_dtor(&screenDustGeomName_TESEffectShader); }
}   // namespace ns_atexit_TESEffectShader_StartEffectShader_screenDustGeomName

// @f4 0x142b63d00
namespace ns_atexit_TESEffectShader_StartEffectShader_screenGeomName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char screenGeomName;
void BSFixedString_dtor(void *object);

void atexit_TESEffectShader_StartEffectShader_screenGeomName() { BSFixedString_dtor(&screenGeomName); }
}   // namespace ns_atexit_TESEffectShader_StartEffectShader_screenGeomName
