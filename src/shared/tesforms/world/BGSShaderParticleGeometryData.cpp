// Functions of shared/tesforms/world/BGSShaderParticleGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>
#include "shared/BSFixedString_dtor_.h"
#include "shared/ScrapBuffer.h"
#include "shared/TESModel.h"
#include "TESForm.h"
#include "shared/IFormFactory.h"
#include "types/BSParticleShaderProperty.h"
#include "NiPoint3.h"
#include "types/BSEffectShaderProperty.h"
#include "types/BSParticleShaderEmitter.h"
#include "enums/OBJECT_TYPE.h"
#include "types/BGSShaderParticleGeometryData.h"
#include "layout/BSParticleShaderCubeEmitter.h"

// @f4 0x14038e7e0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:31
namespace ns_BGSShaderParticleGeometryData_ctor {
// addr: 0x14038e7e0
// src: reasoned constructor of a particle geometry form through member constructors

extern "C" void TESForm_ctor(void *p);
extern "C" void BSTArrayHeapAllocator_ctor(void *p);
extern "C" void BSTArrayBase_ctor(void *p);
extern "C" void TESTexture_ctor(void *p);
extern "C" void BSFixedString_ctor(void *p);
extern "C" void BGSShaderParticleGeometryData_InitializeData(void *p);
extern "C" void *BGSShaderParticleGeometryData_vftable[];

struct TESForm {
  TESForm() {
    TESForm_ctor(this);
    vptr = BGSShaderParticleGeometryData_vftable;
  }
  void *vptr;
  uint8_t pad08[0x12];
  uint8_t cFormType;
  uint8_t pad1b[5];
};
struct M20 {
  M20() { BSTArrayHeapAllocator_ctor(this); }
  uint8_t d[0x10];
};
struct M30 {
  M30() { BSTArrayBase_ctor(this); }
  uint8_t d[8];
};
struct Array : M20, M30 {
};
struct M38 {
  M38() { TESTexture_ctor(this); }
  uint8_t d[0x10];
};
struct M48 {
  M48() { BSFixedString_ctor(this); }
  uint8_t pData[8];
};

struct Obj : TESForm {
  Obj();
  Array Data;
  M38 rParticleTexture;
  M48 MaterialName;
};

Obj::Obj() {
  cFormType = 0x3b;
  BGSShaderParticleGeometryData_InitializeData(this);
}
}   // namespace ns_BGSShaderParticleGeometryData_ctor

// @f4 0x14038e840  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:41
namespace ns_BGSShaderParticleGeometryData_dtor {
struct ParticleProperties;
struct TESTexture;
struct BSFixedString
{
    const char* pData;
};
struct BGSShaderParticleGeometryData;

struct BSTArrayHeapAllocator
{
    ParticleProperties* pBuffer;
    uint32_t iAllocSize;
};

struct BSTArrayBase
{
    uint32_t iSize;
};

void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* storage);
void TESTexture_dtor(TESTexture* texture);
void BSFixedString_dtor(BSFixedString* name);
void TESForm_dtor(BGSShaderParticleGeometryData* form);
extern void* const BGSShaderParticleGeometryData_vftable[];

struct TESTexture
{
    void* vtable;
    const char* TextureName;
};

struct ParticlePropertyArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase size;

    void Destroy()
    {
        if (storage.pBuffer)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            size.iSize = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

class TESFileArray;
struct BGSShaderParticleGeometryData
{
    void* const* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    ParticlePropertyArray Data;
    TESTexture rParticleTexture;
    BSFixedString MaterialName;

    void BGSShaderParticleGeometryData_dtor();
};

void BGSShaderParticleGeometryData::BGSShaderParticleGeometryData_dtor()
{
    vtable = BGSShaderParticleGeometryData_vftable;
    BSFixedString_dtor(&MaterialName);
    TESTexture_dtor(&rParticleTexture);
    Data.Destroy();
    return TESForm_dtor(this);
}
}   // namespace ns_BGSShaderParticleGeometryData_dtor

// @f4 0x14038e8b0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:50
namespace ns_BGSShaderParticleGeometryData_Load {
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
    CHUNK_MNAM = 0x4D414E4D,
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
    uint16_t m_currentform_sFormVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_actualChunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void BGSMod_Template_Items_Load(TESFile* file);                            // loads an object template chunk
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


class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* BSFixedString_QString() const;                            // the string (c_str)

    const char* pData;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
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

// src: symbol map (BSTArray<SETTING_VALUE>::SetSize)
struct BSTArray_SETTING_VALUE
{
    bool BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(uint32_t size);                            // SetSize

    SETTING_VALUE* pBuffer;  // 00
    uint32_t iAllocSize;    // 08
    uint32_t pad0c;
    uint32_t iSize;        // 10
};

// stand-in storage for a TESTexture temporary (constructor, LoadTextureChunk and destructor called explicitly)
struct TextureTemp
{
    void TESTexture_ctor();                                         // TESTexture::TESTexture
    void TESTexture_LoadTextureChunk(TESFile* file);                            // TESTexture::LoadTextureChunk
    void TESTexture_dtor();                                         // TESTexture::~TESTexture

    void* m_vtable;             // 00
    BSFixedString TextureName;       // 08
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BSTArray_SETTING_VALUE Data;    // 20 DATA
    uint8_t pad38[0x48 - 0x38];
    BSFixedString MaterialName;   // 48 MNAM
};

// src: symbol map (BGSShaderParticleGeometryData::Load)
bool BGSShaderParticleGeometryData::Load(TESFile* apFile)
{
    LoadForm(apFile);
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
        case CHUNK_DATA: {
            const uint32_t icount = apFile->m_actualChunkSize / sizeof(SETTING_VALUE);
            if (Data.iSize < icount)
                Data.BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(icount);
            apFile->GetChunkData(Data.pBuffer, icount * sizeof(SETTING_VALUE));
            break;
        }
        case CHUNK_ICON: {
            TextureTemp dummy;
            dummy.TESTexture_ctor();
            dummy.TESTexture_LoadTextureChunk(apFile);
            dummy.TESTexture_dtor();
            break;
        }
        case CHUNK_MNAM:
            if (apFile->m_actualChunkSize) {
                ScrapBuffer buffer;
                buffer.MemoryManager_AutoScrapBuffer_ctor_uint64(apFile->m_actualChunkSize, 8);
                char* pmessage = buffer.m_data;
                apFile->GetChunkData(pmessage);
                const size_t uimessageSize = strlen(pmessage);
                if (uimessageSize && pmessage[0] == '\\') {
                    for (size_t i = 0; i < uimessageSize; ++i)
                        pmessage[i] = pmessage[i + 1];
                }
                MaterialName = pmessage;
                buffer.MemoryManager_AutoScrapBuffer_dtor();
            }
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* ptemplate = GetObjectTemplate();
            if (ptemplate)
                ptemplate->BGSMod_Template_Items_Load(apFile);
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
    if (Data.pBuffer[7].u <= 0)
        Data.pBuffer[7].u = 1;
    if (Data.pBuffer[8].u <= 0)
        Data.pBuffer[8].u = 1;
    if (Data.pBuffer[10].u <= 0)
        Data.pBuffer[10].u = 0x1000;
    if (Data.pBuffer[11].f <= 1.0f)
        Data.pBuffer[11].f = 1.0f;
    return true;
}
}   // namespace ns_BGSShaderParticleGeometryData_Load

// @f4 0x14038ebc0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:121
namespace ns_BGSShaderParticleGeometryData_InitializeData {
// A chunk data entry is 8 bytes.  src: PDB 1.10.155
struct SettingValue {
    uint32_t value;
    uint32_t reserved;
};

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> as laid out in the object.  src: PDB 1.10.155
struct BSTArray_SETTING_VALUE {
    SettingValue* pBuffer;   // +0x00
    uint32_t iAllocSize;     // +0x08
    uint32_t reserved;       // +0x0C
    uint32_t iSize;          // +0x10
};

struct BGSShaderParticleGeometryData {
    virtual void InitializeData(); // src: PC_PDB_2019 0x14038ebc0
    char placeholder[0x18];
    BSTArray_SETTING_VALUE Data;       // +0x20
};

// BSStringT<char, -1, DynamicMemoryManagementPol>.  src: PDB 1.10.155
struct BSStringT_char_1 {
    char* pString;           // +0x00
    unsigned short sLen;     // +0x08
    unsigned short sMaxLen;  // +0x0A
};

extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

extern "C" bool BSTArrayHeapAllocator_Allocate(void* pArray, uint32_t count, uint32_t itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(void* pArray, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(void* dst, const char* format, int value);
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, int zero);

void BGSShaderParticleGeometryData::InitializeData()
{
    uint32_t iSize = this->Data.iSize;
    BSTArray_SETTING_VALUE* pData = &this->Data;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (iSize == 12
        || pData->iAllocSize >= 12
        || (pData->iAllocSize == 0
            ? BSTArrayHeapAllocator_Allocate(pData, 12, 8)
            : BSTArrayHeapAllocator_Reallocate(pData, 12, iSize, 0, 0, 8)))
    {
        pData->iSize = 12;
    }

    int eid = 0;
    uint64_t offset = 0;
    do
    {
        if (eid == 10)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 4096;
        }
        else if ((uint32_t)eid <= 6 || eid == 11 || (uint32_t)(eid - 7) <= 3)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 0;
        }
        else
        {
            BSStringT_char_1 strtmp;
            strtmp.pString = nullptr;
            strtmp.sLen = 0;
            strtmp.sMaxLen = 0;
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&strtmp, "BGSShaderParticleGeometryData - Undefined data type found (id=%d)", (int)eid);
            char* pString = strtmp.pString;
            if (pString != nullptr)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pString, 0);
                strtmp.pString = nullptr;
            }
        }
        ++eid;
        offset += 8;
    } while (eid < 12);
}
}   // namespace ns_BGSShaderParticleGeometryData_InitializeData

// @f4 0x14038ecf0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:143
namespace ns_BGSShaderParticleGeometryData_ClearData {
// Clears a shader particle geometry form's data: frees its setting values.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SettingValueArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData
{
public:
    void ClearData();

    unsigned char unknown000[0x20];
    SettingValueArray data;
};

void BGSShaderParticleGeometryData::ClearData()
{
    data.FreeBlock();
}
}   // namespace ns_BGSShaderParticleGeometryData_ClearData

// @f4 0x14038fc60  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:403
namespace ns_BGSShaderParticleGeometryData_GetWindVector {
float cosf_2(float, float, float, float);
float sinf_2(float);

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

float BGSShaderParticleGeometryData_GetWindVector(float afWindMagnitude, float afWindAngle, NiPoint3* arWindVectorOut)
{
    const float value61 = NiPoint3_ZERO;
    arWindVectorOut->x = value61;
    const float value291 = NiPoint3_ZERO_y;
    arWindVectorOut->y = value291;
    const float value551 = NiPoint3_ZERO_z;
    arWindVectorOut->z = value551;
    const float callResult691 = cosf_2(afWindAngle, afWindAngle, value551, value291);
    arWindVectorOut->x = (callResult691 * afWindMagnitude);
    const float callResult851 = sinf_2(afWindAngle);
    const float value991 = arWindVectorOut->z;
    arWindVectorOut->y = (callResult851 * afWindMagnitude);
    arWindVectorOut->z = (afWindMagnitude * value991);
    return (callResult851 * afWindMagnitude);
}
}   // namespace ns_BGSShaderParticleGeometryData_GetWindVector

// @f4 0x14038fcf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_ctor

// @f4 0x14038fd10  shared/formcomponents/TESForm.h:206
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable[];

uint64_t ConcreteFormFactory_BGSShaderParticleGeometryData_59_ctor(uint64_t self, uint64_t apName)
{
    *reinterpret_cast<uint64_t*>(self + 0x8) = apName;
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable);
    IFormFactory_RegisterFormFactory(0x3b, self);
    return self;
}

// @f4 0x14038fd80  bsshader/shaders/BSParticleShaderEmitter.h:294
namespace ns_BSParticleShaderCubeEmitter_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const void* const BSParticleShaderCubeEmitter_vftable[];

void BSParticleShaderEmitter_ctor(void* self);


struct BSParticleShaderCubeEmitter
{
    const void* dispatch;
    uint8_t unk08[0xf08];
    NiPoint3 points[6];
    uint64_t unkF58;
    uint32_t fDensity;
    float fEnvCubeSize;
};

BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter_ctor(BSParticleShaderCubeEmitter* self)
{
    BSParticleShaderEmitter_ctor(self);
    self->dispatch = BSParticleShaderCubeEmitter_vftable;

    for (int i = 0; i < 6; ++i)
    {
        self->points[i].x = NiPoint3_ZERO;
        self->points[i].y = NiPoint3_ZERO_y;
        self->points[i].z = NiPoint3_ZERO_z;
    }

    self->unkF58 = 0;
    self->fDensity = 0;
    self->fEnvCubeSize = 1.0f;
    return self;
}
}   // namespace ns_BSParticleShaderCubeEmitter_ctor

// @f4 0x14038fee0  bsshader/shaders/BSParticleShaderEmitter.h:130
namespace ns_BSParticleShaderEmitter_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct ParticleData {
    ParticleData()
        : f00(0.0f), f04(0.0f), f08(0.0f), f0c(0.0f), f10(0.0f), f14(0.0f), f18(0.0f), f1c(0.0f), f20(0.0f), f24(0.0f),
          f28(0.0f), f2c(0.0f) {}

    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;
    float f20;
    float f24;
    float f28;
    float f2c;
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    enum EMITTER_TYPE {
        EMIT_GEOMETRY
    };

    virtual ~BSParticleShaderEmitter();

protected:
    BSParticleShaderEmitter(EMITTER_TYPE eType);

public:
    BSParticleShaderProperty* pProperty;
    uint16_t uiEmitterType;
    uint16_t uiParticleCount;
    float fAlpha;
    float fGenerateRemainder;
    float fMaxParticleRatio;
    void* pTextureAnims;
    ParticleData InstanceDataA[78];
};

// src: PC_PDB_2019 0x14038fee0
BSParticleShaderEmitter::BSParticleShaderEmitter(EMITTER_TYPE aeType)
    : pProperty(0), uiEmitterType(static_cast<uint16_t>(aeType)), uiParticleCount(0), fAlpha(1.0f), fGenerateRemainder(0.5f), fMaxParticleRatio(1.0f), pTextureAnims(0) {}
}   // namespace ns_BSParticleShaderEmitter_ctor

// @f4 0x14038ff60  bsshader/shaders/BSParticleShaderEmitter.h:323
namespace ns_BSParticleShaderRainEmitter_ctor {
struct BSParticleShaderRainEmitter;

struct BSParticleShaderRainEmitter
{
	void** pVtable;
};

extern void* BSParticleShaderRainEmitter_vftable[];
void BSParticleShaderCubeEmitter_ctor(BSParticleShaderRainEmitter*, unsigned int);

BSParticleShaderRainEmitter* BSParticleShaderRainEmitter_ctor(BSParticleShaderRainEmitter* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, BSParticleShaderEmitter::EMIT_ENVCUBERAIN);
	apThis->pVtable = BSParticleShaderRainEmitter_vftable;
	return apThis;
}
}   // namespace ns_BSParticleShaderRainEmitter_ctor

// @f4 0x14038ff90  bsshader/shaders/BSParticleShaderEmitter.h:332
namespace ns_BSParticleShaderSnowEmitter_ctor {
struct BSParticleShaderSnowEmitter;

struct BSParticleShaderSnowEmitter
{
	void** pVtable;
};

extern void* BSParticleShaderSnowEmitter_vftable[];
void BSParticleShaderCubeEmitter_ctor(BSParticleShaderSnowEmitter*, unsigned int);

BSParticleShaderSnowEmitter* BSParticleShaderSnowEmitter_ctor(BSParticleShaderSnowEmitter* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, BSParticleShaderEmitter::EMIT_ENVCUBESNOW);
	apThis->pVtable = BSParticleShaderSnowEmitter_vftable;
	return apThis;
}
}   // namespace ns_BSParticleShaderSnowEmitter_ctor

// @f4 0x14038ffe0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSEffectShaderPropertyColorController {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSEffectShaderPropertyColorController();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyColorControllerPtrArray::BSTArray_dtor_BSEffectShaderPropertyColorController()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSEffectShaderPropertyColorController

// @f4 0x140390020  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSEffectShaderPropertyFloatController {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSEffectShaderPropertyFloatController();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyFloatControllerPtrArray::BSTArray_dtor_BSEffectShaderPropertyFloatController()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSEffectShaderPropertyFloatController

// @f4 0x140390060  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSLightingShaderPropertyColorController {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSLightingShaderPropertyColorController();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyColorControllerPtrArray::BSTArray_dtor_BSLightingShaderPropertyColorController()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSLightingShaderPropertyColorController

// @f4 0x1403900a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSLightingShaderPropertyFloatController {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSLightingShaderPropertyFloatController();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyFloatControllerPtrArray::BSTArray_dtor_BSLightingShaderPropertyFloatController()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSLightingShaderPropertyFloatController

// @f4 0x1403900e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSLightingShaderPropertyUShortController {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSLightingShaderPropertyUShortController();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyUShortControllerPtrArray::BSTArray_dtor_BSLightingShaderPropertyUShortController()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSLightingShaderPropertyUShortController

// @f4 0x140390120  bscore/BSTArray.inl:155
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_dtor {
struct SETTING_VALUE;  // SETTING_VALUE
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>
struct SETTING_VALUEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SETTING_VALUEArray::BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_dtor

// @f4 0x140390160  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_dtor {
class BGSShaderParticleGeometryData;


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
ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(59);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_dtor

// @f4 0x1403901f0
namespace ns_BSShaderData_dtor {
struct BSShaderData;
struct BSShaderTextureSet;

struct BSShaderData
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    void* pLightingFloatControllerA_pBuffer; // +0xc8
    uint8_t padd0[0x8];
    int pLightingFloatControllerA_iSize; // +0xd8
    uint8_t paddc[0x4];
    void* pLightingUShortControllerA_pBuffer; // +0xe0
    uint8_t pade8[0x8];
    int pLightingUShortControllerA_iSize; // +0xf0
    uint8_t padf4[0x4];
    void* pLightingColorControllerA_pBuffer; // +0xf8
    uint8_t pad100[0x8];
    int pLightingColorControllerA_iSize; // +0x108
    uint8_t pad10c[0x4];
    void* pEffectFloatControllerA_pBuffer; // +0x110
    uint8_t pad118[0x8];
    int pEffectFloatControllerA_iSize; // +0x120
    uint8_t pad124[0x4];
    void* pEffectColorControllerA_pBuffer; // +0x128
    uint8_t pad130[0x8];
    int pEffectColorControllerA_iSize; // +0x138
    uint8_t pad13c[0x94];
    BSShaderTextureSet* spTextureSet_m_pObject; // +0x1d0
};

struct BSShaderTextureSet
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);

void BSShaderData_dtor(BSShaderData* apThis)
{
    if (apThis->spTextureSet_m_pObject != 0)
    {
        BSShaderTextureSet* value = apThis->spTextureSet_m_pObject;
        long count0 = _InterlockedDecrement((long*)&apThis->spTextureSet_m_pObject->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis();
        }
    }
    if (apThis->pEffectColorControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->pEffectColorControllerA_pBuffer);
        apThis->pEffectColorControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->pEffectColorControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->pEffectColorControllerA_pBuffer);
    if (apThis->pEffectFloatControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->pEffectFloatControllerA_pBuffer);
        apThis->pEffectFloatControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->pEffectFloatControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->pEffectFloatControllerA_pBuffer);
    if (apThis->pLightingColorControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->pLightingColorControllerA_pBuffer);
        apThis->pLightingColorControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->pLightingColorControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->pLightingColorControllerA_pBuffer);
    if (apThis->pLightingUShortControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->pLightingUShortControllerA_pBuffer);
        apThis->pLightingUShortControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->pLightingUShortControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->pLightingUShortControllerA_pBuffer);
    if (apThis->pLightingFloatControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->pLightingFloatControllerA_pBuffer);
        apThis->pLightingFloatControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->pLightingFloatControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->pLightingFloatControllerA_pBuffer);
    BSFixedString_dtor(&apThis->m70);
    BSFixedString_dtor(&apThis->m58);
}
}   // namespace ns_BSShaderData_dtor

// @f4 0x140390340  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* m_pObject;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSGeometry_operator_assign_BGSShaderParticleGeometryData(RefCell42a* self, RefCounted42a* apObject)
{
    RefCounted42a* ptmp = self->m_pObject;

    if (ptmp != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->m_pObject = apObject;
        if (ptmp != NULL) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                ptmp->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}

// @f4 0x1403903d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSShaderParticleGeometryData;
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

ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* ConcreteFormFactory_scalar_deleting_dtor(ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140390440
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSShaderParticleGeometryData {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSShaderParticleGeometryData;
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

ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* ConcreteObjectFormFactory_scalar_deleting_dtor_BGSShaderParticleGeometryData(ConcreteFormFactory<BGSShaderParticleGeometryData, 59>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_scalar_deleting_dtor_BGSShaderParticleGeometryData
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403904b0
namespace ns_BGSShaderParticleGeometryData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSShaderParticleGeometryData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSShaderParticleGeometryData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSShaderParticleGeometryData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSShaderParticleGeometryData_scalar_deleting_dtor

// @f4 0x140390510
namespace ns_BSParticleShaderCubeEmitter_scalar_deleting_dtor {
struct MemoryManager;
class BSParticleShaderCubeEmitter;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSParticleShaderEmitter_dtor(BSParticleShaderCubeEmitter* emitter);

class BSParticleShaderCubeEmitter
{
public:
    BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter_scalar_deleting_dtor(uint32_t destructionFlags);
};

BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::BSParticleShaderCubeEmitter_scalar_deleting_dtor(uint32_t destructionFlags)
{
    BSParticleShaderEmitter_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSParticleShaderCubeEmitter_scalar_deleting_dtor

// @f4 0x140390570
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSParticleShaderEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSParticleShaderEmitter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSParticleShaderEmitter_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1403905d0
namespace ns_BSParticleShaderRainEmitter_scalar_deleting_dtor {
struct BSParticleShaderRainEmitter;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSParticleShaderEmitter_dtor(BSParticleShaderRainEmitter* emitter);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

BSParticleShaderRainEmitter* BSParticleShaderRainEmitter_scalar_deleting_dtor(BSParticleShaderRainEmitter* emitter, uint32_t deleteFlags)
{
    BSParticleShaderEmitter_dtor(emitter);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, emitter, false);
    }
    return emitter;
}
}   // namespace ns_BSParticleShaderRainEmitter_scalar_deleting_dtor

// @f4 0x140390630
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSParticleShaderEmitter_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSParticleShaderSnowEmitter_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSParticleShaderEmitter_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x1403906a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSEffectShaderPropertyColorController {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyColorControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSEffectShaderPropertyColorController

// @f4 0x1403906d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSEffectShaderPropertyFloatController {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyFloatControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSEffectShaderPropertyFloatController

// @f4 0x140390700  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSLightingShaderPropertyColorController {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyColorControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSLightingShaderPropertyColorController

// @f4 0x140390730  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSLightingShaderPropertyFloatController {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyFloatControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSLightingShaderPropertyFloatController

// @f4 0x140390760  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSLightingShaderPropertyUShortController {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyUShortControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSLightingShaderPropertyUShortController

// @f4 0x140390790  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_Clear {
struct SETTING_VALUE;  // SETTING_VALUE

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>
struct SETTING_VALUEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SETTING_VALUEArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_Clear

// @f4 0x1403907d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_Create {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    LocalBSTArray() throw() {}
};

void BSFixedString_ctor(BSFixedString_dtor_* self) throw();

struct BSFixedString : BSFixedString_dtor_
{
    BSFixedString() throw() { BSFixedString_ctor(this); }
};

class TESTexture
{
public:
    TESTexture() throw();
    char pad[0x10];
};

// Stand-in for TESForm (src: RTTI); its constructor is TESForm_ctor.
class TESForm
{
public:
    TESForm() throw();
    virtual ~TESForm();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t cFormType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void BGSShaderParticleGeometryData_InitializeData(void* self) throw();

// src: RTTI (class name)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    BGSShaderParticleGeometryData() throw()
    {
        cFormType = 0x3b;
        BGSShaderParticleGeometryData_InitializeData(this);
    }
    virtual ~BGSShaderParticleGeometryData();

    LocalBSTArray<float> array;        // 0x20
    TESTexture member;            // 0x38
    BSFixedString name;      // 0x48
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm* Create();
};

template <>
TESForm* ConcreteFormFactory<BGSShaderParticleGeometryData, 0x3b>::Create()
{
    return new BGSShaderParticleGeometryData;
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_Create

// @f4 0x1403908d0  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSShaderParticleGeometryDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(SPGD_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormID

// @f4 0x1403908e0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName {
struct ConcreteFormFactory_BGSShaderParticleGeometryData_59 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName(ConcreteFormFactory_BGSShaderParticleGeometryData_59* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName

// @f4 0x1403908f0  shared/formcomponents/TESForm.h:235
// src: PDB 1.10.155 name ConcreteObjectFormFactory::GetObjectCategory.
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory_BGSShaderParticleGeometryData_GetObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}

// @f4 0x140390900  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData {
struct ConcreteObjectFormFactory_BGSShaderParticleGeometryData_59_88_7 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData(ConcreteObjectFormFactory_BGSShaderParticleGeometryData_59_88_7* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData

// @f4 0x140390910  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSShaderParticleGeometryData {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSShaderParticleGeometryDataFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(OBJECT_SHADER_PARTICLE_DATA);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSShaderParticleGeometryData

// @f4 0x140390920  shared/tesforms/world/BGSShaderParticleGeometryData.h:101
extern void TESForm_SetInitialized(void* context, bool flag);
void BGSShaderParticleGeometryData_InitItemImpl(void* context)
{
    TESForm_SetInitialized(context, true);
}

// @f4 0x140390930  shared/tesforms/world/BGSShaderParticleGeometryData.h:153
// True for kinds 0 to 6 and for kind 11.
bool BGSShaderParticleGeometryData_IsFloatData(uint32_t aeID)
{
    return aeID <= 6 || aeID == BGSShaderParticleGeometryData::DATA_PARTICLE_DENSITY;
}

// @f4 0x140390940  shared/tesforms/world/BGSShaderParticleGeometryData.h:176
// Reasoned: whether a value is in 7..10.
bool BGSShaderParticleGeometryData_IsUIntData(int32_t aeID)
{
    bool buint = false;
    if (aeID >= 7 && aeID <= 10)
        buint = true;
    return buint;
}

// @f4 0x140390960  shared/tesforms/world/BGSShaderParticleGeometryData.h:81
struct BGSShaderParticleGeometryData_QDataF_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: the value of entry i.
struct BGSShaderParticleGeometryData_QDataF_Table
{
    float BGSShaderParticleGeometryData_QDataF(uint32_t index) const;

    uint8_t              unk00[0x20];
    BGSShaderParticleGeometryData_QDataF_Entry* Data_pBuffer; // 0x20
};

float BGSShaderParticleGeometryData_QDataF_Table::BGSShaderParticleGeometryData_QDataF(uint32_t index) const
{
    return Data_pBuffer[index].value;
}

// @f4 0x140390970  shared/tesforms/world/BGSShaderParticleGeometryData.h:82
namespace ns_BGSShaderParticleGeometryData_QDataU {
// src: REASONED reads the indexed field from the referenced array.
uint32_t ReadDwordInIndexedArrayAt20Stride8(const uint32_t* const* fields, uint32_t aeID) {
    return fields[4][static_cast<size_t>(aeID) * 2];
}
}   // namespace ns_BGSShaderParticleGeometryData_QDataU

// @f4 0x140390980  shared/tesforms/world/BGSShaderParticleGeometryData.h:122
// src: reasoned — constant 0x1000
int BGSShaderParticleGeometryData_QDefaultBoxSize()
{
    return 0x1000;
}

// @f4 0x140390990  bsshader/shaders/BSParticleShaderEmitter.h:269
float BSParticleShaderCubeEmitter_QDensity(const layout::BSParticleShaderCubeEmitter* self)
{
    return self->fDensity;
}

// @f4 0x1403909a0  bsshader/shaders/BSEffectShaderProperty.h:288
namespace ns_BSEffectShaderProperty_QEnvCubeEmitter {
class BSParticleShaderCubeEmitter;
struct BSEffectShaderProperty {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_kName;
    uint64_t m_spControllers;
    uint64_t pExtra;
    uint64_t unk28;
    uint64_t ulFlags;
    uint64_t kRenderPassList;
    uint64_t kDebugRenderPassList;
    uint64_t pFadeNode;
    uint64_t pEffectData;
    uint64_t pMaterial;
    uint64_t unk60;
    uint64_t unk68;
    BSParticleShaderCubeEmitter* pEnvCubeEmitter;
    BSParticleShaderCubeEmitter* QEnvCubeEmitter();
};

BSParticleShaderCubeEmitter* BSEffectShaderProperty::QEnvCubeEmitter() {
    return pEnvCubeEmitter;
}
}   // namespace ns_BSEffectShaderProperty_QEnvCubeEmitter

// @f4 0x1403909b0  bsshader/shaders/BSParticleShaderEmitter.h:265
namespace ns_BSParticleShaderCubeEmitter_QGravityVelocity {
    struct BSParticleShaderCubeEmitter { char m_pad[1];
    BSParticleShaderCubeEmitter* QGravityVelocity();
};
BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::QGravityVelocity() { return (BSParticleShaderCubeEmitter*)(this + 0xf4c); }
}   // namespace ns_BSParticleShaderCubeEmitter_QGravityVelocity

// @f4 0x1403909c0  bsshader/shaders/BSParticleShaderEmitter.h:250
namespace ns_BSParticleShaderCubeEmitter_QOffsetVector {
    struct BSParticleShaderCubeEmitter { char m_pad[1];
    BSParticleShaderCubeEmitter* QOffsetVector();
};
BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::QOffsetVector() { return (BSParticleShaderCubeEmitter*)(this + 0xf1c); }
}   // namespace ns_BSParticleShaderCubeEmitter_QOffsetVector

// @f4 0x1403909d0  bsshader/shaders/BSParticleShaderEmitter.h:259
float BSParticleShaderCubeEmitter_QRotation(const layout::BSParticleShaderCubeEmitter* self)
{
    return self->fRotation;
}

// @f4 0x1403909e0  bsshader/shaders/BSParticleShaderEmitter.h:267
float BSParticleShaderCubeEmitter_QRotationVelocity(const layout::BSParticleShaderCubeEmitter* self)
{
    return self->fRotationVelocity;
}

// @f4 0x1403909f0  bsshader/shaders/BSParticleShaderEmitter.h:263
namespace ns_BSParticleShaderCubeEmitter_QWindVelocity {
    struct BSParticleShaderCubeEmitter { char m_pad[1];
    BSParticleShaderCubeEmitter* QWindVelocity();
};
BSParticleShaderCubeEmitter* BSParticleShaderCubeEmitter::QWindVelocity() { return (BSParticleShaderCubeEmitter*)((char*)this + 0xf40); }
}   // namespace ns_BSParticleShaderCubeEmitter_QWindVelocity

// @f4 0x140390a00  bsshader/shaders/BSParticleShaderEmitter.h:253
// src: PDB 1.10.155 name BSParticleShaderCubeEmitter::SetCameraOffsetVector; description (ours): copies the observed fields in order.
void BSParticleShaderCubeEmitter_SetCameraOffsetVector(uint32_t* dest, const uint32_t* aOffsetVect) {
    dest[964] = aOffsetVect[0];
    dest[965] = aOffsetVect[1];
    dest[966] = aOffsetVect[2];
}

// @f4 0x140390a20  bsshader/shaders/BSParticleShaderEmitter.h:255
// src: PDB 1.10.155 name BSParticleShaderCubeEmitter::SetCompositeOffsetVector; description (ours): copies the observed fields in order.
void BSParticleShaderCubeEmitter_SetCompositeOffsetVector(uint32_t* dest, const uint32_t* aOffsetVect) {
    dest[970] = aOffsetVect[0];
    dest[971] = aOffsetVect[1];
    dest[972] = aOffsetVect[2];
}

// @f4 0x140390a40  shared/tesforms/world/BGSShaderParticleGeometryData.h:85
namespace ns_BGSShaderParticleGeometryData_SetData_uint {
class BGSShaderParticleGeometryData;
struct Entry {
  uint32_t value;
  uint32_t unk04;
};

void BGSShaderParticleGeometryData_SetData_uint(void *object, uint32_t aeID, uint32_t auiVal) {
  char *bytes = static_cast<char *>(object);
  Entry *entries = *reinterpret_cast<Entry **>(bytes + 0x20);
  entries[aeID].value = auiVal;
}
}   // namespace ns_BGSShaderParticleGeometryData_SetData_uint

// @f4 0x140390a50  shared/tesforms/world/BGSShaderParticleGeometryData.h:84
struct BGSShaderParticleGeometryData_SetData_float_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: sets the value of entry i.
struct BGSShaderParticleGeometryData_SetData_float_Table
{
    void BGSShaderParticleGeometryData_SetData_float(uint32_t index, float value);

    uint8_t              unk00[0x20];
    BGSShaderParticleGeometryData_SetData_float_Entry* Data_pBuffer; // 0x20
};

void BGSShaderParticleGeometryData_SetData_float_Table::BGSShaderParticleGeometryData_SetData_float(uint32_t index, float value)
{
    Data_pBuffer[index].value = value;
}

// @f4 0x140390a80  bsshader/shaders/BSEffectShaderProperty.h:284
class BSParticleShaderCubeEmitter;

void BSEffectShaderProperty::SetEnvCubeEmitter(BSParticleShaderCubeEmitter* apEmitter) {
    pEnvCubeEmitter = apEmitter;
}

// @f4 0x140390a90  bsshader/shaders/BSParticleShaderEmitter.h:274
void BSParticleShaderCubeEmitter_SetEnvCubeSize(layout::BSParticleShaderCubeEmitter* self, float afSize)
{
    self->fEnvCubeSize = afSize;
}

// @f4 0x140390aa0  bsshader/shaders/BSParticleShaderEmitter.h:257
namespace ns_BSParticleShaderCubeEmitter_SetFrameVelocityVector {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF34And4ToF38And8ToF3C(uint32_t* dest, const uint32_t* aVect) {
    dest[973] = aVect[0];
    dest[974] = aVect[1];
    dest[975] = aVect[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetFrameVelocityVector

// @f4 0x140390ac0  bsshader/shaders/BSParticleShaderEmitter.h:266
// src: PDB 1.10.155 name BSParticleShaderCubeEmitter::SetGravityVelocity; description (ours): copies the observed fields in order.
void BSParticleShaderCubeEmitter_SetGravityVelocity(uint32_t* dest, const uint32_t* aVelocity) {
    dest[979] = aVelocity[0];
    dest[980] = aVelocity[1];
    dest[981] = aVelocity[2];
}

// @f4 0x140390ae0  bsshader/shaders/BSParticleShaderEmitter.h:272
namespace ns_BSParticleShaderCubeEmitter_SetInstanceOffset {
// src: reasoned name
struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct BSParticleShaderCubeEmitter {
    char unknown000[0xf68];
    NiPoint3 slots[1];

    void BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t index, const NiPoint3& value);
};

// Stores the value in the slot.
void BSParticleShaderCubeEmitter::BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t aiIndex, const NiPoint3& aOffset)
{
    slots[aiIndex] = aOffset;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetInstanceOffset

// @f4 0x140390b10  bsshader/shaders/BSParticleShaderEmitter.h:251
// src: PDB 1.10.155 name BSParticleShaderCubeEmitter::SetOffsetVector; description (ours): copies the observed fields in order.
void BSParticleShaderCubeEmitter_SetOffsetVector(uint32_t* dest, const uint32_t* aOffsetVect) {
    dest[967] = aOffsetVect[0];
    dest[968] = aOffsetVect[1];
    dest[969] = aOffsetVect[2];
}

// @f4 0x140390b30  bsshader/shaders/BSParticleShaderEmitter.h:260
void BSParticleShaderCubeEmitter_SetRotation(layout::BSParticleShaderCubeEmitter* self, float afRotation)
{
    self->fRotation = afRotation;
}

// @f4 0x140390b40  bsshader/shaders/BSParticleShaderEmitter.h:268
void BSParticleShaderCubeEmitter_SetRotationVelocity(layout::BSParticleShaderCubeEmitter* self, float afVelocity)
{
    self->fRotationVelocity = afVelocity;
}

// @f4 0x140390b50  bscore/BSTArray.inl:380
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize

// @f4 0x1429cb0d0  shared/tesforms/world/BGSShaderParticleGeometryData.cpp:26
extern void* sShaderPGFactory;
extern void* ConcreteObjectFormFactory_BGSShaderParticleGeometryData_59_88_7_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sShaderPGFactory();
int atexit_atonexit(void (*apFunc)());

void init_sShaderPGFactory()
{
	IFormFactory_RegisterFormFactory(0x3b, &sShaderPGFactory);
	sShaderPGFactory = ConcreteObjectFormFactory_BGSShaderParticleGeometryData_59_88_7_vftable;
	atexit_atonexit(atexit_sShaderPGFactory);
}

// @f4 0x142b68640
namespace ns_atexit_sShaderPGFactory {
struct ShaderParticleGeometryFactory {
    const void* const* dispatch;
};

extern ShaderParticleGeometryFactory sShaderPGFactory;
extern const void* const ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable[];

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ShaderParticleGeometryFactory* factory);

void atexit_sShaderPGFactory()
{
    const uint8_t shaderParticleGeometryFormType = 0x3b;
    sShaderPGFactory.dispatch = ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable;
    IFormFactory_UnregisterFormFactory(shaderParticleGeometryFormType);
    IFormFactory_dtor(&sShaderPGFactory);
}
}   // namespace ns_atexit_sShaderPGFactory
