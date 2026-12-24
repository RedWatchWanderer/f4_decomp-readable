// Functions of shared/tesforms/world/BGSShaderParticleGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <atomic>
#include "BSTArray.h"
#include <intrin.h>
#include <float.h>

// @f4 0x14038e7e0
namespace ns_BGSShaderParticleGeometryData_ctor {
// addr: 0x14038e7e0
// src: reasoned constructor of a particle geometry form through member constructors

extern "C" void TESForm_ctor(void *p);
extern "C" void BSTArrayHeapAllocator_ctor(void *p);
extern "C" void BSTArrayBase_ctor(void *p);
extern "C" void TESTexture_ctor(void *p);
extern "C" void BSFixedString_ctor_void(void *p);
extern "C" void BGSShaderParticleGeometryData_InitializeData(void *p);
extern "C" void *BGSShaderParticleGeometryData_vftable[];

struct Base {
  Base() {
    TESForm_ctor(this);
    vptr = BGSShaderParticleGeometryData_vftable;
  }
  void *vptr;
  uint8_t pad08[0x12];
  uint8_t type;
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
  M48() { BSFixedString_ctor_void(this); }
  uint8_t d[8];
};

struct Obj : Base {
  Obj();
  Array a;
  M38 c;
  M48 d;
};

Obj::Obj() {
  type = 0x3b;
  BGSShaderParticleGeometryData_InitializeData(this);
}
}   // namespace ns_BGSShaderParticleGeometryData_ctor

// @f4 0x14038e840
namespace ns_BGSShaderParticleGeometryData_dtor {
struct ParticleProperties;
struct ParticleTexture;
struct ParticleTextureName
{
    const char* pooledString;
};
struct BGSShaderParticleGeometryData;

struct ParticlePropertyStorage
{
    ParticleProperties* entries;
    uint32_t capacity;
};

struct ParticlePropertyCount
{
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(ParticlePropertyStorage* storage);
void BSTArrayBase_dtor(ParticlePropertyCount* count);
void BSTArrayHeapAllocator_dtor(ParticlePropertyStorage* storage);
void TESTexture_dtor(ParticleTexture* texture);
void BSFixedString_dtor(ParticleTextureName* name);
void TESForm_dtor(BGSShaderParticleGeometryData* form);
extern void* const BGSShaderParticleGeometryData_vftable[];

struct ParticleTexture
{
    void* vtable;
    const char* path;
};

struct ParticlePropertyArray
{
    ParticlePropertyStorage storage;
    ParticlePropertyCount size;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            size.count = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct BGSShaderParticleGeometryData
{
    void* const* vtable;
    void* file;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ParticlePropertyArray properties;
    ParticleTexture texture;
    ParticleTextureName textureName;

    void BGSShaderParticleGeometryData_dtor();
};

void BGSShaderParticleGeometryData::BGSShaderParticleGeometryData_dtor()
{
    vtable = BGSShaderParticleGeometryData_vftable;
    BSFixedString_dtor(&textureName);
    TESTexture_dtor(&texture);
    properties.Destroy();
    return TESForm_dtor(this);
}
}   // namespace ns_BGSShaderParticleGeometryData_dtor

// @f4 0x14038e8b0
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
    void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(size_t size, size_t alignment);       // constructor: allocates the buffer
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
    void TESTexture_LoadTextureChunk(TESFile* file);                            // loads a texture path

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

// src: symbol map (BSTArray<SETTING_VALUE>::SetSize)
struct SettingArray
{
    bool BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(uint32_t size);                            // SetSize

    SETTING_VALUE* m_data;  // 00
    uint32_t m_capacity;    // 08
    uint32_t pad0c;
    uint32_t m_size;        // 10
};

// stand-in storage for a TESTexture temporary (constructor, LoadTextureChunk and destructor called explicitly)
struct TextureTemp
{
    void TESTexture_ctor();                                         // TESTexture::TESTexture
    void TESTexture_LoadTextureChunk(TESFile* file);                            // TESTexture::LoadTextureChunk
    void TESTexture_dtor();                                         // TESTexture::~TESTexture

    void* m_vtable;             // 00
    BSFixedString m_name;       // 08
};

// src: RTTI (BGSShaderParticleGeometryData)
class BGSShaderParticleGeometryData : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SettingArray m_settings;    // 20 DATA
    uint8_t pad38[0x48 - 0x38];
    BSFixedString m_material;   // 48 MNAM
};

// src: symbol map (BGSShaderParticleGeometryData::Load)
bool BGSShaderParticleGeometryData::Load(TESFile* file)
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
        case CHUNK_DATA: {
            const uint32_t count = file->m_chunkSize / sizeof(SETTING_VALUE);
            if (m_settings.m_size < count)
                m_settings.BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(count);
            file->GetChunkData(m_settings.m_data, count * sizeof(SETTING_VALUE));
            break;
        }
        case CHUNK_ICON: {
            TextureTemp texture;
            texture.TESTexture_ctor();
            texture.TESTexture_LoadTextureChunk(file);
            texture.TESTexture_dtor();
            break;
        }
        case CHUNK_MNAM:
            if (file->m_chunkSize) {
                ScrapBuffer buffer;
                buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
                char* name = buffer.m_data;
                file->GetChunkData(name);
                const size_t length = strlen(name);
                if (length && name[0] == '\\') {
                    for (size_t i = 0; i < length; ++i)
                        name[i] = name[i + 1];
                }
                m_material = name;
                buffer.MemoryManager_AutoScrapBuffer_dtor();
            }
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
    if (m_settings.m_data[7].u <= 0)
        m_settings.m_data[7].u = 1;
    if (m_settings.m_data[8].u <= 0)
        m_settings.m_data[8].u = 1;
    if (m_settings.m_data[10].u <= 0)
        m_settings.m_data[10].u = 0x1000;
    if (m_settings.m_data[11].f <= 1.0f)
        m_settings.m_data[11].f = 1.0f;
    return true;
}
}   // namespace ns_BGSShaderParticleGeometryData_Load

// @f4 0x14038ebc0
namespace ns_BGSShaderParticleGeometryData_InitializeData {
// A chunk data entry is 8 bytes.  src: PDB 1.10.155
struct SettingValue {
    uint32_t value;
    uint32_t reserved;
};

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator> as laid out in the object.  src: PDB 1.10.155
struct SettingArray {
    SettingValue* pBuffer;   // +0x00
    uint32_t iAllocSize;     // +0x08
    uint32_t reserved;       // +0x0C
    uint32_t iSize;          // +0x10
};

struct BGSShaderParticleGeometryData {
    virtual void InitializeData(); // src: PC_PDB_2019 0x14038ebc0
    char placeholder[0x18];
    SettingArray Data;       // +0x20
};

// BSStringT<char, -1, DynamicMemoryManagementPol>.  src: PDB 1.10.155
struct TempString {
    char* pString;           // +0x00
    unsigned short sLen;     // +0x08
    unsigned short sMaxLen;  // +0x0A
};

extern "C" const char string_171[];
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
    SettingArray* pData = &this->Data;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    if (iSize == 12
        || pData->iAllocSize >= 12
        || (pData->iAllocSize == 0
            ? BSTArrayHeapAllocator_Allocate(pData, 12, 8)
            : BSTArrayHeapAllocator_Reallocate(pData, 12, iSize, 0, 0, 8)))
    {
        pData->iSize = 12;
    }

    int index = 0;
    uint64_t offset = 0;
    do
    {
        if (index == 10)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 4096;
        }
        else if ((uint32_t)index <= 6 || index == 11 || (uint32_t)(index - 7) <= 3)
        {
            *(uint32_t*)((char*)pData->pBuffer + offset) = 0;
        }
        else
        {
            TempString strtmp;
            strtmp.pString = nullptr;
            strtmp.sLen = 0;
            strtmp.sMaxLen = 0;
            BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(&strtmp, string_171, (int)index);
            char* pString = strtmp.pString;
            if (pString != nullptr)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pString, 0);
                strtmp.pString = nullptr;
            }
        }
        ++index;
        offset += 8;
    } while (index < 12);
}
}   // namespace ns_BGSShaderParticleGeometryData_InitializeData

// @f4 0x14038ecf0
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

// @f4 0x14038fc60
namespace ns_BGSShaderParticleGeometryData_GetWindVector {
float cosf_2(float, float, float, float);
float sinf_2(float);

extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

float BGSShaderParticleGeometryData_GetWindVector(float arg1, float arg2, uint64_t arg3)
{
    const float value61 = NiPoint3_ZERO_2;
    *reinterpret_cast<float*>(arg3) = value61;
    const float value291 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>(arg3 + 0x4) = value291;
    const float value551 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>(arg3 + 0x8) = value551;
    const float callResult691 = cosf_2(arg2, arg2, value551, value291);
    *reinterpret_cast<float*>(arg3) = (callResult691 * arg1);
    const float callResult851 = sinf_2(arg2);
    const float value991 = *reinterpret_cast<const float*>(arg3 + 0x8);
    *reinterpret_cast<float*>(arg3 + 0x4) = (callResult851 * arg1);
    *reinterpret_cast<float*>(arg3 + 0x8) = (arg1 * value991);
    return (callResult851 * arg1);
}
}   // namespace ns_BGSShaderParticleGeometryData_GetWindVector

// @f4 0x14038fcf0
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

// @f4 0x14038fd10
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable[];

uint64_t ConcreteFormFactory_BGSShaderParticleGeometryData_59_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_BGSShaderParticleGeometryData_59_vftable);
    IFormFactory_RegisterFormFactory(0x3b, arg1);
    return arg1;
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_ctor

// @f4 0x14038fd80
namespace ns_BSParticleShaderCubeEmitter_ctor {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern const void* const BSParticleShaderCubeEmitter_vftable[];

void BSParticleShaderEmitter_ctor(void* self);

struct Object
{
    float x;
    float y;
    float z;
};

struct CubeEmitter
{
    const void* dispatch;
    uint8_t unk08[0xf08];
    Object points[6];
    uint64_t unkF58;
    uint32_t unkF60;
    float unkF64;
};

CubeEmitter* BSParticleShaderCubeEmitter_ctor(CubeEmitter* self)
{
    BSParticleShaderEmitter_ctor(self);
    self->dispatch = BSParticleShaderCubeEmitter_vftable;

    for (int i = 0; i < 6; ++i)
    {
        self->points[i].x = NiPoint3_ZERO_2;
        self->points[i].y = NiPoint3_ZERO_y;
        self->points[i].z = NiPoint3_ZERO_z;
    }

    self->unkF58 = 0;
    self->unkF60 = 0;
    self->unkF64 = 1.0f;
    return self;
}
}   // namespace ns_BSParticleShaderCubeEmitter_ctor

// @f4 0x14038fee0
namespace ns_BSParticleShaderEmitter_ctor {
extern long NiRefObject_ms_uiObjects;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSParticleShaderEmitterSlot {
    BSParticleShaderEmitterSlot()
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
        EMITTER_TYPE_0
    };

    virtual ~BSParticleShaderEmitter();

protected:
    BSParticleShaderEmitter(EMITTER_TYPE eType);

public:
    void* unk10;
    uint16_t usType;
    uint16_t unk1a;
    float unk1c;
    float unk20;
    float unk24;
    void* unk28;
    BSParticleShaderEmitterSlot slots[78];
};

// src: PC_PDB_2019 0x14038fee0
BSParticleShaderEmitter::BSParticleShaderEmitter(EMITTER_TYPE eType)
    : unk10(0), usType(static_cast<uint16_t>(eType)), unk1a(0), unk1c(1.0f), unk20(0.5f), unk24(1.0f), unk28(0) {}
}   // namespace ns_BSParticleShaderEmitter_ctor

// @f4 0x14038ff60
namespace ns_BSParticleShaderRainEmitter_ctor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* BSParticleShaderRainEmitter_vftable[];
void BSParticleShaderCubeEmitter_ctor(Object*, unsigned int);

Object* BSParticleShaderRainEmitter_ctor(Object* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, 4);
	apThis->pVtable = BSParticleShaderRainEmitter_vftable;
	return apThis;
}
}   // namespace ns_BSParticleShaderRainEmitter_ctor

// @f4 0x14038ff90
namespace ns_BSParticleShaderSnowEmitter_ctor {
struct Object;

struct Object
{
	void** pVtable;
};

extern void* BSParticleShaderSnowEmitter_vftable[];
void BSParticleShaderCubeEmitter_ctor(Object*, unsigned int);

Object* BSParticleShaderSnowEmitter_ctor(Object* apThis)
{
	BSParticleShaderCubeEmitter_ctor(apThis, 3);
	apThis->pVtable = BSParticleShaderSnowEmitter_vftable;
	return apThis;
}
}   // namespace ns_BSParticleShaderSnowEmitter_ctor

// @f4 0x14038ffe0
namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSShaderParticleGeometryData();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyColorControllerPtrArray::BSTArray_dtor_BGSShaderParticleGeometryData()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData

// @f4 0x140390020
namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_2 {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSShaderParticleGeometryData_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSEffectShaderPropertyFloatControllerPtrArray::BSTArray_dtor_BGSShaderParticleGeometryData_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_2

// @f4 0x140390060
namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_3 {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSShaderParticleGeometryData_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyColorControllerPtrArray::BSTArray_dtor_BGSShaderParticleGeometryData_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_3

// @f4 0x1403900a0
namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_4 {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSShaderParticleGeometryData_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyFloatControllerPtrArray::BSTArray_dtor_BGSShaderParticleGeometryData_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_4

// @f4 0x1403900e0
namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_5 {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSShaderParticleGeometryData_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSLightingShaderPropertyUShortControllerPtrArray::BSTArray_dtor_BGSShaderParticleGeometryData_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSShaderParticleGeometryData_5

// @f4 0x140390120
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

// @f4 0x140390160
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_dtor {
class TESForm;
class BGSShaderParticleGeometryData;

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
ConcreteFormFactory<BGSShaderParticleGeometryData, 59>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(59);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_dtor

// @f4 0x1403901f0
namespace ns_BSShaderData_dtor {
struct BSShaderData;
struct Object2;

struct BSShaderData
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
    uint8_t pad59[0x17];
    unsigned char m70; // +0x70
    uint8_t pad71[0x57];
    void* mc8; // +0xc8
    uint8_t padd0[0x8];
    int md8; // +0xd8
    uint8_t paddc[0x4];
    void* me0; // +0xe0
    uint8_t pade8[0x8];
    int mf0; // +0xf0
    uint8_t padf4[0x4];
    void* mf8; // +0xf8
    uint8_t pad100[0x8];
    int m108; // +0x108
    uint8_t pad10c[0x4];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    int m120; // +0x120
    uint8_t pad124[0x4];
    void* m128; // +0x128
    uint8_t pad130[0x8];
    int m138; // +0x138
    uint8_t pad13c[0x94];
    Object2* m1d0; // +0x1d0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSFixedString_dtor(void*);

void BSShaderData_dtor(BSShaderData* apThis)
{
    if (apThis->m1d0 != 0)
    {
        Object2* value = apThis->m1d0;
        long count0 = _InterlockedDecrement((long*)&apThis->m1d0->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apThis->m128 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m128);
        apThis->m138 = 0;
    }
    BSTArrayBase_dtor(&apThis->m138);
    BSTArrayHeapAllocator_dtor(&apThis->m128);
    if (apThis->m110 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->m110);
        apThis->m120 = 0;
    }
    BSTArrayBase_dtor(&apThis->m120);
    BSTArrayHeapAllocator_dtor(&apThis->m110);
    if (apThis->mf8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->mf8);
        apThis->m108 = 0;
    }
    BSTArrayBase_dtor(&apThis->m108);
    BSTArrayHeapAllocator_dtor(&apThis->mf8);
    if (apThis->me0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->me0);
        apThis->mf0 = 0;
    }
    BSTArrayBase_dtor(&apThis->mf0);
    BSTArrayHeapAllocator_dtor(&apThis->me0);
    if (apThis->mc8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->mc8);
        apThis->md8 = 0;
    }
    BSTArrayBase_dtor(&apThis->md8);
    BSTArrayHeapAllocator_dtor(&apThis->mc8);
    BSFixedString_dtor(&apThis->m70);
    BSFixedString_dtor(&apThis->m58);
}
}   // namespace ns_BSShaderData_dtor

// @f4 0x140390340
namespace ns_NiPointer_BSGeometry_operator_assign_BSGeometry {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSGeometry_operator_assign_BSGeometry(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSGeometry_operator_assign_BSGeometry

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
namespace ns_BSParticleShaderEmitter_scalar_deleting_dtor {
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
}   // namespace ns_BSParticleShaderEmitter_scalar_deleting_dtor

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
namespace ns_BSParticleShaderSnowEmitter_scalar_deleting_dtor {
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
}   // namespace ns_BSParticleShaderSnowEmitter_scalar_deleting_dtor

// @f4 0x1403906a0
namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData {
struct BSEffectShaderPropertyColorController;  // BSEffectShaderPropertyColorController

// BSTArray<BSEffectShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyColorControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData

// @f4 0x1403906d0
namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_2 {
struct BSEffectShaderPropertyFloatController;  // BSEffectShaderPropertyFloatController

// BSTArray<BSEffectShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSEffectShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSEffectShaderPropertyFloatControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_2

// @f4 0x140390700
namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_3 {
struct BSLightingShaderPropertyColorController;  // BSLightingShaderPropertyColorController

// BSTArray<BSLightingShaderPropertyColorController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyColorControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyColorControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_3

// @f4 0x140390730
namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_4 {
struct BSLightingShaderPropertyFloatController;  // BSLightingShaderPropertyFloatController

// BSTArray<BSLightingShaderPropertyFloatController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyFloatControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyFloatControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_4

// @f4 0x140390760
namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_5 {
struct BSLightingShaderPropertyUShortController;  // BSLightingShaderPropertyUShortController

// BSTArray<BSLightingShaderPropertyUShortController*, BSTArrayHeapAllocator>
struct BSLightingShaderPropertyUShortControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightingShaderPropertyUShortControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSShaderParticleGeometryData_5

// @f4 0x140390790
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_Clear {
struct SETTING_VALUE;  // SETTING_VALUE

// BSTArray<SETTING_VALUE, BSTArrayHeapAllocator>
struct SETTING_VALUEArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SETTING_VALUEArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_Clear

// @f4 0x1403907d0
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
class BSTArray_1403907d0 : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
{
public:
    BSTArray_1403907d0() throw() {}
};

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

void BSFixedString_ctor_void(BSFixedString_dtor_* self) throw();

struct FixedStringDefault : BSFixedString_dtor_
{
    FixedStringDefault() throw() { BSFixedString_ctor_void(this); }
};

class Member_TESTexture_ctor
{
public:
    Member_TESTexture_ctor() throw();
    char pad[0x10];
};

// Stand-in for TESForm (src: RTTI); its constructor is TESForm_ctor.
class TESForm_ctor_
{
public:
    TESForm_ctor_() throw();
    virtual ~TESForm_ctor_();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

void BGSShaderParticleGeometryData_InitializeData(void* self) throw();

// src: RTTI (class name)
class BGSShaderParticleGeometryData : public TESForm_ctor_
{
public:
    BGSShaderParticleGeometryData() throw()
    {
        formType = 0x3b;
        BGSShaderParticleGeometryData_InitializeData(this);
    }
    virtual ~BGSShaderParticleGeometryData();

    BSTArray_1403907d0<float> array;        // 0x20
    Member_TESTexture_ctor member;            // 0x38
    FixedStringDefault name;      // 0x48
};

template <class T, int TypeID>
class ConcreteFormFactory
{
public:
    virtual TESForm_ctor_* Create();
};

template <>
TESForm_ctor_* ConcreteFormFactory<BGSShaderParticleGeometryData, 0x3b>::Create()
{
    return new BGSShaderParticleGeometryData;
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_Create

// @f4 0x1403908d0
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSShaderParticleGeometryDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x3b);
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormID

// @f4 0x1403908e0
namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSShaderParticleGeometryData_59_GetFormName

// @f4 0x1403908f0
namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSShaderParticleGeometryData {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSShaderParticleGeometryDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x7);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectCategory_BGSShaderParticleGeometryData

// @f4 0x140390900
namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectName_BGSShaderParticleGeometryData

// @f4 0x140390910
namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSShaderParticleGeometryData {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSShaderParticleGeometryData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSShaderParticleGeometryDataFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x58);
}
}   // namespace ns_ConcreteObjectFormFactory_GetObjectType_BGSShaderParticleGeometryData

// @f4 0x140390920
namespace ns_BGSShaderParticleGeometryData_InitItemImpl {
extern void TESForm_SetInitialized(void* context, bool flag);
void BGSShaderParticleGeometryData_InitItemImpl(void* context)
{
    TESForm_SetInitialized(context, true);
}
}   // namespace ns_BGSShaderParticleGeometryData_InitItemImpl

// @f4 0x140390930
namespace ns_BGSShaderParticleGeometryData_IsFloatData {
// True for kinds 0 to 6 and for kind 11.
bool BGSShaderParticleGeometryData_IsFloatData(uint32_t kind)
{
    return kind <= 6 || kind == 11;
}
}   // namespace ns_BGSShaderParticleGeometryData_IsFloatData

// @f4 0x140390940
namespace ns_BGSShaderParticleGeometryData_IsUIntData {
// Reasoned: whether a value is in 7..10.
bool BGSShaderParticleGeometryData_IsUIntData(int32_t value)
{
    bool result = false;
    if (value >= 7 && value <= 10)
        result = true;
    return result;
}
}   // namespace ns_BGSShaderParticleGeometryData_IsUIntData

// @f4 0x140390960
namespace ns_BGSShaderParticleGeometryData_QDataF {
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
    BGSShaderParticleGeometryData_QDataF_Entry* entries; // 0x20
};

float BGSShaderParticleGeometryData_QDataF_Table::BGSShaderParticleGeometryData_QDataF(uint32_t index) const
{
    return entries[index].value;
}
}   // namespace ns_BGSShaderParticleGeometryData_QDataF

// @f4 0x140390970
namespace ns_BGSShaderParticleGeometryData_QDataU {
// src: REASONED reads the indexed field from the referenced array.
uint32_t ReadDwordInIndexedArrayAt20Stride8(const uint32_t* const* fields, uint32_t index) {
    return fields[4][static_cast<size_t>(index) * 2];
}
}   // namespace ns_BGSShaderParticleGeometryData_QDataU

// @f4 0x140390980
namespace ns_BGSShaderParticleGeometryData_QDefaultBoxSize {
// src: reasoned — constant 0x1000
int BGSShaderParticleGeometryData_QDefaultBoxSize()
{
    return 0x1000;
}
}   // namespace ns_BGSShaderParticleGeometryData_QDefaultBoxSize

// @f4 0x140390990
namespace ns_BSParticleShaderCubeEmitter_QDensity {
float BSParticleShaderCubeEmitter_QDensity(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf60);
}
}   // namespace ns_BSParticleShaderCubeEmitter_QDensity

// @f4 0x1403909a0
namespace ns_BSEffectShaderProperty_QEnvCubeEmitter {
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

void* BSEffectShaderProperty_QEnvCubeEmitter(UnkObject* self) {
    return self->unk70;
}
}   // namespace ns_BSEffectShaderProperty_QEnvCubeEmitter

// @f4 0x1403909b0
namespace ns_BSParticleShaderCubeEmitter_QGravityVelocity {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QGravityVelocity(Obj* self) { return (Obj*)((char*)self + 0xf4c); }
}   // namespace ns_BSParticleShaderCubeEmitter_QGravityVelocity

// @f4 0x1403909c0
namespace ns_BSParticleShaderCubeEmitter_QOffsetVector {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QOffsetVector(Obj* self) { return (Obj*)((char*)self + 0xf1c); }
}   // namespace ns_BSParticleShaderCubeEmitter_QOffsetVector

// @f4 0x1403909d0
namespace ns_BSParticleShaderCubeEmitter_QRotation {
float BSParticleShaderCubeEmitter_QRotation(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf58);
}
}   // namespace ns_BSParticleShaderCubeEmitter_QRotation

// @f4 0x1403909e0
namespace ns_BSParticleShaderCubeEmitter_QRotationVelocity {
float BSParticleShaderCubeEmitter_QRotationVelocity(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xf5c);
}
}   // namespace ns_BSParticleShaderCubeEmitter_QRotationVelocity

// @f4 0x1403909f0
namespace ns_BSParticleShaderCubeEmitter_QWindVelocity {
struct Obj { char m_pad[1]; };
Obj* BSParticleShaderCubeEmitter_QWindVelocity(Obj* self) { return (Obj*)((char*)self + 0xf40); }
}   // namespace ns_BSParticleShaderCubeEmitter_QWindVelocity

// @f4 0x140390a00
namespace ns_BSParticleShaderCubeEmitter_SetCameraOffsetVector {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF10And4ToF14And8ToF18(uint32_t* dest, const uint32_t* src) {
    dest[964] = src[0];
    dest[965] = src[1];
    dest[966] = src[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetCameraOffsetVector

// @f4 0x140390a20
namespace ns_BSParticleShaderCubeEmitter_SetCompositeOffsetVector {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF28And4ToF2CAnd8ToF30(uint32_t* dest, const uint32_t* src) {
    dest[970] = src[0];
    dest[971] = src[1];
    dest[972] = src[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetCompositeOffsetVector

// @f4 0x140390a40
namespace ns_BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_u_int {
struct Entry {
  uint32_t value;
  uint32_t unk04;
};

void BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_u_int(void *object, uint32_t index, uint32_t value) {
  char *bytes = static_cast<char *>(object);
  Entry *entries = *reinterpret_cast<Entry **>(bytes + 0x20);
  entries[index].value = value;
}
}   // namespace ns_BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_u_int

// @f4 0x140390a50
namespace ns_BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float {
struct BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float_Entry
{
    float    value;
    uint32_t unk04;
};

// Reasoned: sets the value of entry i.
struct BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float_Table
{
    void BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float(uint32_t index, float value);

    uint8_t              unk00[0x20];
    BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float_Entry* entries; // 0x20
};

void BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float_Table::BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float(uint32_t index, float value)
{
    entries[index].value = value;
}
}   // namespace ns_BGSShaderParticleGeometryData_SetData_BGSShaderParticleGeometryData_DataID_float

// @f4 0x140390a80
namespace ns_BSEffectShaderProperty_SetEnvCubeEmitter {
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

void BSEffectShaderProperty_SetEnvCubeEmitter(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace ns_BSEffectShaderProperty_SetEnvCubeEmitter

// @f4 0x140390a90
namespace ns_BSParticleShaderCubeEmitter_SetEnvCubeSize {
void BSParticleShaderCubeEmitter_SetEnvCubeSize(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf64) = value;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetEnvCubeSize

// @f4 0x140390aa0
namespace ns_BSParticleShaderCubeEmitter_SetFrameVelocityVector {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF34And4ToF38And8ToF3C(uint32_t* dest, const uint32_t* src) {
    dest[973] = src[0];
    dest[974] = src[1];
    dest[975] = src[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetFrameVelocityVector

// @f4 0x140390ac0
namespace ns_BSParticleShaderCubeEmitter_SetGravityVelocity {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF4CAnd4ToF50And8ToF54(uint32_t* dest, const uint32_t* src) {
    dest[979] = src[0];
    dest[980] = src[1];
    dest[981] = src[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetGravityVelocity

// @f4 0x140390ae0
namespace ns_BSParticleShaderCubeEmitter_SetInstanceOffset {
// src: reasoned name
struct Triple {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct Object {
    char unknown000[0xf68];
    Triple slots[1];

    void BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t index, const Triple* value);
};

// Stores the value in the slot.
void Object::BSParticleShaderCubeEmitter_SetInstanceOffset(uint32_t index, const Triple* value)
{
    slots[index] = *value;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetInstanceOffset

// @f4 0x140390b10
namespace ns_BSParticleShaderCubeEmitter_SetOffsetVector {
// src: REASONED copies the observed fields in order.
void CopyDword0ToF1CAnd4ToF20And8ToF24(uint32_t* dest, const uint32_t* src) {
    dest[967] = src[0];
    dest[968] = src[1];
    dest[969] = src[2];
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetOffsetVector

// @f4 0x140390b30
namespace ns_BSParticleShaderCubeEmitter_SetRotation {
void BSParticleShaderCubeEmitter_SetRotation(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf58) = value;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetRotation

// @f4 0x140390b40
namespace ns_BSParticleShaderCubeEmitter_SetRotationVelocity {
void BSParticleShaderCubeEmitter_SetRotationVelocity(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf5c) = value;
}
}   // namespace ns_BSParticleShaderCubeEmitter_SetRotationVelocity

// @f4 0x140390b50
namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_SETTING_VALUE_BSTArrayHeapAllocator_SetSize

// @f4 0x1429cb0d0
namespace ns_init_sShaderPGFactory {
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
}   // namespace ns_init_sShaderPGFactory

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
