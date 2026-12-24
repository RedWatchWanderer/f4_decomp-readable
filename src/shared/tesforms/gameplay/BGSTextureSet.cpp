// Functions of shared/tesforms/gameplay/BGSTextureSet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <stdlib.h>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1404c2cc0
namespace ns_BGSTextureSet_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTextureSet_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSTextureSet_lambda_3917b636_ctor

// @f4 0x1404c2cd0
namespace ns_BGSTextureSet_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTextureSet_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSTextureSet_lambda_3917b636_operator_call

// @f4 0x1404c2d20
namespace ns_BGSTextureSet_lambda_4b841932_operator_call {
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

bool BGSTextureSet_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSTextureSet_lambda_4b841932_operator_call

// @f4 0x1404c2ea0
namespace ns_BGSTextureSet_dtor {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    uint8_t pad8[0x60];
    void* __restrict m68; // +0x68
    int m70; // +0x70
    uint8_t pad74[0x4];
    unsigned char m78; // +0x78
    uint8_t pad79[0x87];
    unsigned char m100; // +0x100
    uint8_t pad101[0x6f];
    unsigned char m170; // +0x170
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char NiRefObject_vftable[];
extern unsigned char BGSTextureSet_vftable_TESBoundObject[];
extern unsigned char BGSTextureSet_vftable_BSTextureSet[];
void TESTexture_dtor(void*);
void TESBoundObject_dtor(void*);
void BSShaderData_dtor(void*);
void BGSTextureSet_ClearData(Object*);
void BSFixedString_dtor(void*);

void BGSTextureSet_dtor(Object* apArg1)
{
    (&apArg1->m0)[0] = BGSTextureSet_vftable_TESBoundObject;
    (&apArg1->m68)[0] = BGSTextureSet_vftable_BSTextureSet;
    BGSTextureSet_ClearData(apArg1);
    apArg1->m70 = 0;
    BSShaderData_dtor(&apArg1->m170);
    void* __restrict cur = &apArg1->m100;
    int cur2;
    cur2 = 7;
    do
    {
        auto t1 = (uint8_t*)cur;
        cur = (uint8_t*)cur - 0x10;
        TESTexture_dtor(t1 - 0x10);
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    BSFixedString_dtor(&apArg1->m78);
    apArg1->m68 = NiRefObject_vftable;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
    TESBoundObject_dtor(apArg1);
}
}   // namespace ns_BGSTextureSet_dtor

// @f4 0x1404c2f40
namespace ns_BGSTextureSet_InitializeData {
typedef void (*StoredCallback1)(uint64_t);

void BGSTextureSet_InitializeData(int64_t argument1)

{

  int64_t *value1;

  int64_t value2;

  int64_t *value3;

  value1 = (int64_t *)(argument1 + 0x80);

  value2 = 8;

  value3 = value1;

  do {

    (*reinterpret_cast<const StoredCallback1*>((*value1 + 0x10)))((uint64_t)(value3));

    value3 = value3 + 2;

    value1 = value1 + 2;

    value2 = value2 + -1;

  } while (value2 != 0);

  *(uint64_t *)(argument1 + 0x100) = 0;

  *(uint16_t *)(argument1 + 0x108) = 0;

  return;

}
}   // namespace ns_BGSTextureSet_InitializeData

// @f4 0x1404c30a0
namespace ns_BGSTextureSet_Load {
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
    CHUNK_TX00 = 0x30305854,
    CHUNK_TX01 = 0x31305854,
    CHUNK_TX02 = 0x32305854,
    CHUNK_TX03 = 0x33305854,
    CHUNK_TX04 = 0x34305854,
    CHUNK_TX05 = 0x35305854,
    CHUNK_TX06 = 0x36305854,
    CHUNK_TX07 = 0x37305854,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_DODT = 0x54444F44,
};

class TESFile
{
public:
    uint8_t TESFile_GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    void GetChunkData(char* buffer);                             // reads the chunk as a string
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
    void TESModel_LoadModelChunk(TESFile* file);                            // loads MODL/MODT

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

// Decal data of a texture set (DODT).  src: symbol map (LoadDecalData takes a DecalData&)
class DecalData
{
public:
    DecalData* DecalData_ctor();                                 // constructor, returns this

    uint8_t pad00[0x24];
};

bool LoadDecalData(DecalData& data, TESFile* file);

void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);   // creates the singleton

extern MemoryManager MemoryManager_Instance_cbuffer;                             // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                  // its initialization state (2 = ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// A resource ID (directory, file and extension hashes).  src: modding community (BSResource::ID)
struct ResourceID
{
    uint32_t m_file;
    uint32_t m_extension;
    uint32_t m_directory;
};

void BSTextureDB_GetDBID(const char* path, ResourceID* id);             // hashes a path into an ID

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

// The renderer-side texture set.  src: modding community (BSTextureSet)
class BSTextureSet
{
public:
    virtual ~BSTextureSet();

    uint32_t m_refCount;            // 08
};

class BGSTextureSet : public TESBoundObject, public BSTextureSet
{
public:
    bool Load(TESFile* file);

    BSFixedString m_materialName;   // 78
    TESTexture m_textures[8];       // 80
    DecalData* m_decalData;         // 100
    uint16_t m_flags;               // 108
    ResourceID m_textureIDs[8];     // 10c
};

// src: RTTI (BGSTextureSet vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSTextureSet::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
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
        case CHUNK_TX00:
            m_textures[0].LoadTextureChunk(file);
            break;
        case CHUNK_TX01:
            m_textures[1].LoadTextureChunk(file);
            break;
        case CHUNK_TX03:
            m_textures[2].LoadTextureChunk(file);
            break;
        case CHUNK_TX04:
            m_textures[3].LoadTextureChunk(file);
            break;
        case CHUNK_TX05:
            m_textures[4].LoadTextureChunk(file);
            break;
        case CHUNK_TX02:
            m_textures[5].LoadTextureChunk(file);
            break;
        case CHUNK_TX06:
            m_textures[6].LoadTextureChunk(file);
            break;
        case CHUNK_TX07:
            m_textures[7].LoadTextureChunk(file);
            break;
        case CHUNK_DNAM:
            file->GetChunkData(&m_flags, 2);
            break;
        case CHUNK_MNAM: {
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(file->m_chunkSize, 8);
            char* name = buffer.m_data;
            file->GetChunkData(name);
            m_materialName = name;
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            break;
        }
        case CHUNK_DODT:
            if (!m_decalData) {
                void* memory = GetMemoryManager().Allocate(sizeof(DecalData), 0, false);
                m_decalData = memory ? static_cast<DecalData*>(memory)->DecalData_ctor() : 0;
            }
            LoadDecalData(*m_decalData, file);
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
    for (uint32_t i = 0; i < 8; ++i)
        BSTextureDB_GetDBID(m_textures[i].m_textureName.BSFixedString_QString(), &m_textureIDs[i]);
    SetInitialized(true);
    outer.Restore();
    return true;
}
}   // namespace ns_BGSTextureSet_Load

// @f4 0x1404c3460
namespace ns_BGSTextureSet_InitItemImpl {
void BGSTextureSet_GetTexturesFromMaterial();

void BGSTextureSet_InitItemImpl(void)
{
    BGSTextureSet_GetTexturesFromMaterial();
    return;
}
}   // namespace ns_BGSTextureSet_InitItemImpl

// @f4 0x1404c3560
namespace ns_BGSTextureSet_UnClone3D {
struct Form;
struct Reference;

extern __declspec(thread) int32_t etMemContextS;

void TESObject_ClearRequesterHandle(Form* form, Reference* reference);

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

void BGSTextureSet_UnClone3D(Form* form, Reference* reference)
{
    AllocationContextScope context;
    context.Enter(0x5c);
    TESObject_ClearRequesterHandle(form, reference);
    context.Leave();
}
}   // namespace ns_BGSTextureSet_UnClone3D

// @f4 0x1404c35b0
namespace ns_BGSTextureSet_GetTESTexture {
uint64_t BGSTextureSet_GetTESTexture(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<int32_t>(static_cast<uint32_t>(arg2)) >= static_cast<int32_t>(8))) {
        return (((static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) + 8) << 4) + arg1);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_BGSTextureSet_GetTESTexture

// @f4 0x1404c35d0
namespace ns_BGSTextureSet_GetBGSTextureFilename {
struct SlotEntry {
    uint8_t flag;
    uint8_t unk01[15];
};

struct SlotOwner {
    uint8_t unk00[0x88];
    SlotEntry entries[8];
};

void* BSFixedString_QString(void* entry);

SlotEntry* BGSTextureSet_GetBGSTextureFilename(SlotOwner* owner, int index)
{
    SlotEntry* result = 0;
    if (index < 8)
    {
        SlotEntry* entry = &owner->entries[index];
        result = (SlotEntry*)BSFixedString_QString(entry);
        if (result != 0 && result->flag == 0)
            result = 0;
    }
    return result;
}
}   // namespace ns_BGSTextureSet_GetBGSTextureFilename

// @f4 0x1404c3690
namespace ns_BGSTextureSet_GetAsShaderTextureSet {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28, field30, field38, field40, field48, field50, field58, field60;
    unsigned char member;
};

// src: reasoned - returns the embedded member address, preserving null inputs.
void* GetOptionalEmbeddedMember(Record* record)
{
    if (record)
        return &record->member;
    return 0;
}
}   // namespace ns_BGSTextureSet_GetAsShaderTextureSet

// @f4 0x1404c3800
namespace ns_BGSTextureSet_GetTextureFilenameFS {
class BSFixedString {
public:
    BSFixedString(const char* text);
    void* pData;
};

struct TextureEntry {
    BSFixedString name;
    uint64_t unk08;
};

extern "C" unsigned int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char str_empty[];
extern "C" void atexit_BSFixedString_QEmptyString_empty(void);

// src: PC_PDB_2019 0x1404c3800
BSFixedString const& BGSTextureSet_GetTextureFilenameFS(TextureEntry const* self, int aiType)
{
    unsigned int idx;
    switch (aiType)
    {
    case 0: idx = 0; break;
    case 1: idx = 1; break;
    case 2: idx = 2; break;
    case 3: idx = 3; break;
    case 4: idx = 4; break;
    case 6: idx = 6; break;
    case 7: idx = 7; break;
    case 5: idx = 5; break;
    default:
        if (!(BSFixedString_QEmptyString_local_static_guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            (&BSFixedString_QEmptyString_empty)->BSFixedString::BSFixedString(str_empty);
            atexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        return BSFixedString_QEmptyString_empty;
    }
    return self[(size_t)idx + 2].name;
}
}   // namespace ns_BGSTextureSet_GetTextureFilenameFS

// @f4 0x1404c3940
namespace ns_BGSTextureSet_GetTextureFilename {
struct TexturePath
{
    const char* path;
    uint64_t pathState;
};

struct TextureSet
{
    void* dispatch;
    void* formState;
    void* editorState;
    void* textureState;
    TexturePath diffuse;
    TexturePath normal;
    TexturePath specular;
    TexturePath glow;
    TexturePath height;
    TexturePath environment;
    TexturePath environmentMask;
    TexturePath auxiliary;

    const char* BGSTextureSet_GetTextureFilename(int32_t slot) const;
};

const char* BSFixedString_QString(const TexturePath* path);

const char* TextureSet::BGSTextureSet_GetTextureFilename(int32_t slot) const
{
    const char* path = 0;
    switch (slot)
    {
    case 0: path = BSFixedString_QString(&diffuse); break;
    case 1: path = BSFixedString_QString(&normal); break;
    case 2: path = BSFixedString_QString(&specular); break;
    case 3: path = BSFixedString_QString(&glow); break;
    case 4: path = BSFixedString_QString(&height); break;
    case 6: path = BSFixedString_QString(&environmentMask); break;
    case 7: path = BSFixedString_QString(&auxiliary); break;
    case 5: path = BSFixedString_QString(&environment); break;
    }
    if (path && !*path)
        path = 0;
    return path;
}
}   // namespace ns_BGSTextureSet_GetTextureFilename

// @f4 0x1404c3b50
namespace ns_BGSTextureSet_SetTextureFilename {
// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSShaderProperty, reduced)
class BSShaderProperty
{
public:
    // src: PC_PDB_2019 (BSShaderProperty::TextureTypeEnum)
    enum TextureTypeEnum
    {
        BSTT_DIFFUSE = 0,
        BSTT_NORMAL = 1,
        BSTT_SMOOTHSPEC = 2,
        BSTT_GREYSCALE = 3,
        BSTT_GLOW = 4,
        BSTT_WRINKLES = 5,
        BSTT_SPECULAR = 6,
        BSTT_LIGHTING = 7
    };
};

// src: PC_PDB_2019 (TESTexture, reduced)
class TESTexture
{
public:
    virtual ~TESTexture();

    void SetTextureName(char* apName) throw();

    void* textureName;   // 08
};

// src: PC_PDB_2019 (TESBoundObject, reduced)
class TESBoundObject
{
public:
    virtual ~TESBoundObject();

    char pad08[0x68 - 0x08];
};

// src: PC_PDB_2019 (BSTextureSet, reduced)
class BSTextureSet
{
public:
    virtual ~BSTextureSet();
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename) = 0;

    char pad08[0x10 - 0x08];
};

// src: PC_PDB_2019 (BGSTextureSet, reduced)
class BGSTextureSet : public TESBoundObject, public BSTextureSet
{
public:
    virtual void SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename);

    void* cMaterialName;       // 78
    TESTexture TexturesA[8];   // 80
};

// src: PC_PDB_2019 0x1404c3b50
void BGSTextureSet::SetTextureFilename(BSShaderProperty::TextureTypeEnum aiType, const char* aFilename)
{
    MemoryContextScope scope(0x62);
    switch (aiType)
    {
    case BSShaderProperty::BSTT_DIFFUSE:
        TexturesA[0].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_NORMAL:
        TexturesA[1].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_SMOOTHSPEC:
        TexturesA[2].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_GREYSCALE:
        TexturesA[3].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_GLOW:
        TexturesA[4].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_SPECULAR:
        TexturesA[6].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_LIGHTING:
        TexturesA[7].SetTextureName(const_cast<char*>(aFilename));
        break;
    case BSShaderProperty::BSTT_WRINKLES:
        TexturesA[5].SetTextureName(const_cast<char*>(aFilename));
        break;
    }
}
}   // namespace ns_BGSTextureSet_SetTextureFilename

// @f4 0x1404c3c10
namespace ns_BGSTextureSet_GetTexturesFromMaterial {
// src: PC_PDB_2019 0x1404c3c10

extern "C" __declspec(thread) char tlsLead[0x9c0];
extern "C" __declspec(thread) int32_t etMemContextS;
extern char str_empty[];

class BSFixedString
{
public:
    const char* data;

    BSFixedString& operator=(const char* text);
    unsigned int QLength() const;
    const char* QString() const;
};

struct NameProvider
{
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
    virtual const char* unk148(uint32_t index);
};

struct StringSlot
{
    BSFixedString value;
    uint64_t unk08;
};

struct BGSTextureSet
{
    uint8_t unk00[0x78];
    BSFixedString name;
    uint64_t unk80;
    StringSlot slots[8];
    uint16_t flags;
    uint8_t unk10a[0x66];
    BSFixedString secondaryName;
    uint8_t flag178;
    uint8_t unk179[0x4f];
    BSFixedString tertiaryName;
    uint8_t unk1d0[0x30];
    uint8_t flag200;
    uint8_t unk201[0x13f];
    NameProvider* provider;
    void GetTexturesFromMaterial();
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

namespace BSResource { enum ErrorCode { Okay = 0, Fail = 1 }; }
class BSShaderData { public: char data[8]; };
namespace BSMaterialDB
{
    BSResource::ErrorCode Demand(const char* text, BSShaderData& data, bool flag);
}

void BGSTextureSet::GetTexturesFromMaterial()
{
    if (!name.QLength())
        return;

    const char* text = name.QString();
    if (BSMaterialDB::Demand(text, *(BSShaderData*)&secondaryName, false) == 0)
        ;
    else
    {
        name = str_empty;
        return;
    }

    uint32_t index = 0;
    while (index < 8)
    {
        const char* slotText = provider ? provider->unk148(index) : 0;
        AllocationContextScope outer;
        outer.Enter(0x62);
        if ((int)index < 8)
        {
            AllocationContextScope inner;
            inner.Enter(0x62);
            slots[(int)index].value = slotText;
            inner.Leave();
        }
        ++index;
        outer.Leave();
    }

    if (flag200)
        flags |= 4;
    else
    {
        uint32_t clearMask = 0xfffb;
        flags &= clearMask;
    }

    if (flag178)
    {
        uint32_t clearMask = 0xfffe;
        flags &= clearMask;
    }
    else
        flags |= 1;

    if (tertiaryName.QLength())
        BSMaterialDB::Demand(tertiaryName.QString(), *(BSShaderData*)&secondaryName, false);
}
}   // namespace ns_BGSTextureSet_GetTexturesFromMaterial

// @f4 0x1404c4100
namespace ns_BGSTextureSet_ClearNullTextureSet {
extern void* BGSTextureSet_pNullTextureSet;

void BGSTextureSet_ClearNullTextureSet()
{
    BGSTextureSet_pNullTextureSet = 0;
}
}   // namespace ns_BGSTextureSet_ClearNullTextureSet

// @f4 0x1404c4120
namespace ns_BGSTextureSet_GetNullTextureSet {
extern void* BGSTextureSet_pNullTextureSet;

void* BGSTextureSet_GetNullTextureSet()
{
    return BGSTextureSet_pNullTextureSet;
}
}   // namespace ns_BGSTextureSet_GetNullTextureSet

// @f4 0x1404c4130
namespace ns_BGSTextureSet_lambda_247f27db_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSTextureSet_lambda_247f27db_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSTextureSet_lambda_247f27db_ctor

// @f4 0x1404c4140
namespace ns_BGSTextureSet_lambda_247f27db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTextureSet_lambda_247f27db_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSTextureSet_lambda_247f27db_operator_call

// @f4 0x1404c41c0
namespace ns_BGSTextureSet_lambda_6b0a56a9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSTextureSet_lambda_6b0a56a9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSTextureSet_lambda_6b0a56a9_operator_call

// @f4 0x1404c4250
namespace ns_BGSTextureSet_lambda_32b20dc3_operator_call {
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

bool BGSTextureSet_lambda_32b20dc3_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSTextureSet_lambda_32b20dc3_operator_call

// @f4 0x1404c42a0
namespace ns_BGSTextureSet_lambda_32b20dc3_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSTextureSet_lambda_32b20dc3_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSTextureSet_lambda_32b20dc3_helper_func_cdecl

// @f4 0x1404c4320
namespace ns_BGSTextureSet_lambda_d3f0b109_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSTextureSet_lambda_d3f0b109_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSTextureSet_lambda_d3f0b109_operator_call

// @f4 0x1404c4340
namespace ns_BGSTextureSet_lambda_d3f0b109_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSTextureSet_lambda_d3f0b109_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSTextureSet_lambda_d3f0b109_helper_func_cdecl

// @f4 0x1404c4370
namespace ns_ConcreteFormFactory_BGSTextureSet_9_ctor {
class TESForm;
class BGSTextureSet;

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
ConcreteFormFactory<BGSTextureSet, 9>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(9, this);
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_ctor

// @f4 0x1404c43e0
namespace ns_BSShaderTextureSet_ctor {
// A shader texture set: a vtable, then ten 8-byte texture handles.
// src: RTTI (BSShaderTextureSet)
struct BSShaderTextureSet
{
    void* m_pVtable;               // +0x00
    uint8_t m_auGap08[8];          // +0x08
    uint8_t m_auTextures[10 * 8];  // +0x10
};

extern "C" void NiObject_ctor(void* self);
extern "C" void BSFixedString_ctor(void* apHandle);
extern "C" unsigned char BSShaderTextureSet_vftable[];  // ??_7BSShaderTextureSet@@6B@

// Constructs the texture set: initialises the base, installs the vtable and
// default-constructs the ten texture handles.  src: RTTI (BSShaderTextureSet)
BSShaderTextureSet* BSShaderTextureSet_Construct(BSShaderTextureSet* self)
{
    NiObject_ctor(self);
    self->m_pVtable = BSShaderTextureSet_vftable;

    void** pTexture = (void**)self->m_auTextures;
    for (int i = 9; i >= 0; --i)
        BSFixedString_ctor(pTexture++);

    return self;
}
}   // namespace ns_BSShaderTextureSet_ctor

// @f4 0x1404c4440
namespace ns_BSTextureSet_ctor {
extern char BSTextureSet_vftable;

struct VtableObject {
    void* vtable;
};

void NiObject_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BSTextureSet_ctor(VtableObject* object)
{
    NiObject_ctor(object);
    object->vtable = &BSTextureSet_vftable;
    return object;
}
}   // namespace ns_BSTextureSet_ctor

// @f4 0x1404c4470
namespace ns_ConcreteFormFactory_BGSTextureSet_9_dtor {
class TESForm;
class BGSTextureSet;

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
ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(9);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_dtor

// @f4 0x1404c44d0
namespace ns_BSShaderTextureSet_dtor {
struct FixedStringHandle;
void BSFixedString_dtor(FixedStringHandle* str);

extern void* NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;

struct Derived {
    void* vtable;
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
};

void BSShaderTextureSet_dtor(Derived* self)
{
    char* cursor = (char*)self + 0x60;
    int i = 9;
    do {
        cursor -= 8;
        BSFixedString_dtor((FixedStringHandle*)cursor);
        --i;
    } while (i >= 0);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace ns_BSShaderTextureSet_dtor

// @f4 0x1404c4550
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSTextureSet_9_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTextureSet;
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

ConcreteFormFactory<BGSTextureSet, 9>* ConcreteFormFactory_BGSTextureSet_9_scalar_deleting_dtor(ConcreteFormFactory<BGSTextureSet, 9>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c45c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSTextureSet;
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

ConcreteFormFactory<BGSTextureSet, 9>* ConcreteObjectFormFactory_BGSTextureSet_9_35_4_scalar_deleting_dtor(ConcreteFormFactory<BGSTextureSet, 9>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTextureSet, 9>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404c4630
namespace ns_BGSTextureSet_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSTextureSet_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSTextureSet_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSTextureSet_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSTextureSet_scalar_deleting_dtor

// @f4 0x1404c4690
namespace ns_BSShaderTextureSet_scalar_deleting_dtor {
struct BSShaderTextureSet_scalar_deleting_dtor_Object {
    void** vtable;
    uint32_t refCount;
    void* textures[10];
};

void BSFixedString_dtor(void* string);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern void* NiRefObject_vftable[];
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Scalar deleting destructor of the texture set: releases the ten texture path strings, then the base object.
BSShaderTextureSet_scalar_deleting_dtor_Object* BSShaderTextureSet_scalar_deleting_dtor(BSShaderTextureSet_scalar_deleting_dtor_Object* object, uint32_t flags)
{
    void** texture = object->textures + 10;
    for (int i = 9; i >= 0; --i) {
        --texture;
        BSFixedString_dtor(texture);
    }
    object->vtable = NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSShaderTextureSet_scalar_deleting_dtor

// @f4 0x1404c4720
namespace ns_BSTextureSet_scalar_deleting_dtor {
extern char NiRefObject_vftable;
extern long NiRefObject_ms_uiObjects;
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;         // +0x00

    Cls* BSTextureSet_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSTextureSet_scalar_deleting_dtor(int flags)
{
    vtbl = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSTextureSet_scalar_deleting_dtor

// @f4 0x1404c4780
namespace ns_DecalData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void DecalData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* DecalData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    DecalData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_DecalData_scalar_deleting_dtor

// @f4 0x1404c47e0
namespace ns_ConcreteFormFactory_BGSTextureSet_9_Create {
struct MemoryManager;
struct AllocatedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
AllocatedObject* BGSTextureSet_ctor(void* memory);

AllocatedObject* ConcreteFormFactory_BGSTextureSet_9_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x350;
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    return memory ? BGSTextureSet_ctor(memory) : 0;
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_Create

// @f4 0x1404c4830
namespace ns_ConcreteFormFactory_BGSTextureSet_9_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSTextureSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x9);
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_GetFormID

// @f4 0x1404c4840
namespace ns_ConcreteFormFactory_BGSTextureSet_9_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSTextureSet_9_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSTextureSet_9_GetFormName

// @f4 0x1404c4850
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSTextureSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectCategory

// @f4 0x1404c4860
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectName

// @f4 0x1404c4870
namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSTextureSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSTextureSetFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x23);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSTextureSet_9_35_4_GetObjectType

// @f4 0x1404c4880
namespace ns_BSShaderTextureSet_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSShaderTextureSet_ms_RTTI;

class BSShaderTextureSet {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSShaderTextureSet::GetRTTI() const
{
    return &BSShaderTextureSet_ms_RTTI;
}
}   // namespace ns_BSShaderTextureSet_GetRTTI

// @f4 0x1404c4890
namespace ns_BSTextureSet_GetRTTI {
// src: reasoned name

extern unsigned char BSTextureSet_ms_RTTI[];

void* BSTextureSet_GetRTTI()
{
    return BSTextureSet_ms_RTTI;
}
}   // namespace ns_BSTextureSet_GetRTTI

// @f4 0x1404c48a0
namespace ns_BGSTextureSet_SetHasModelSpaceNormalMap {
// BGSTextureSet_SetHasModelSpaceNormalMap: sets or clears flag 0x4 of the 16-bit flags at +0x108.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint16_t flags;  // 108

    void BGSTextureSet_SetHasModelSpaceNormalMap(bool a_set);
};

void Object::BGSTextureSet_SetHasModelSpaceNormalMap(bool a_set)
{
    if (a_set) {
        flags |= 0x4;
    } else {
        flags &= ~0x4;
    }
}
}   // namespace ns_BGSTextureSet_SetHasModelSpaceNormalMap

// @f4 0x1429d0b70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet

// @f4 0x1429d0b80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet

// @f4 0x1429d0b90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet

// @f4 0x1429d0ba0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTextureSet {
extern unsigned char EmptyIdentifierSC_BGSTextureSet[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSTextureSet()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSTextureSet, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSTextureSet

// @f4 0x1429d0bb0
namespace ns_init_sTextureSetFactory {
extern void* sTextureSetFactory;
extern void* ConcreteObjectFormFactory_BGSTextureSet_9_35_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sTextureSetFactory();
int atexit_atonexit(void (*apFunc)());

void init_sTextureSetFactory()
{
	IFormFactory_RegisterFormFactory(9, &sTextureSetFactory);
	sTextureSetFactory = ConcreteObjectFormFactory_BGSTextureSet_9_35_4_vftable;
	atexit_atonexit(atexit_sTextureSetFactory);
}
}   // namespace ns_init_sTextureSetFactory

// @f4 0x142b6c090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSTextureSet

// @f4 0x142b6c0a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSTextureSet

// @f4 0x142b6c0b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSTextureSet
