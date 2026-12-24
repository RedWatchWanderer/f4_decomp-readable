// Functions of shared/tesforms/world/TESLandTexture in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <xmmintrin.h>
#include "BSSimpleList.h"
#include "MemoryManager.h"

// @f4 0x1403aac00
namespace ns_lambda_3917b636_operator_call_TESLandTexture {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_TESLandTexture(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESLandTexture

// @f4 0x1403aac50
namespace ns_lambda_4b841932_operator_call_TESLandTexture {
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

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_TESLandTexture(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESLandTexture

// @f4 0x1403aaca0
namespace ns_TESLandTexture_ctor {
// addr: 0x1403aaca0
// src: RTTI (TESLandTexture constructor)

extern void TESForm_ctor(void* self);
extern void TESForm_SetInitialized(void* self, bool initialized);
extern void* TESLandTexture_vftable[];

struct TESLandTexture_1403aaca0
{
    void* vtable;
    uint8_t pad08[0x12];
    uint8_t formType;
    uint8_t pad1b[0x05];
    void* textureSet;
    uint8_t havokFriction;
    uint8_t havokRestitution;
    uint8_t pad2a[0x06];
    void* materialType;
    uint8_t specularExponent;
    uint8_t pad39[0x03];
    int32_t shaderTextureIndex;
    BSSimpleList<void*> textureGrassList;
};

TESLandTexture_1403aaca0* TESLandTexture_ctor(TESLandTexture_1403aaca0* self)
{
    TESForm_ctor(self);
    self->vtable = TESLandTexture_vftable;
    BSSimpleList<void*>* grassList = &self->textureGrassList;
    grassList->m_item = 0;
    grassList->m_pkNext = 0;
    self->formType = 0x17;
    TESForm_SetInitialized(self, true);
    self->textureSet = 0;
    self->havokFriction = 0x1e;
    self->havokRestitution = 0x1e;
    self->materialType = 0;
    self->specularExponent = 0x1e;
    self->shaderTextureIndex = -1;
    return self;
}
}   // namespace ns_TESLandTexture_ctor

// @f4 0x1403aad10
namespace ns_TESLandTexture_dtor {
struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* TESLandTexture_vftable[];
void TESLandTexture_ClearData(Object* apThis);
void BSSimpleList_TESGrass_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void TESLandTexture_dtor(Object* apThis)
{
	apThis->pVtable = TESLandTexture_vftable;
	TESLandTexture_ClearData(apThis);
	BSSimpleList_TESGrass_dtor(&apThis->k40);
	TESForm_dtor(apThis);
}
}   // namespace ns_TESLandTexture_dtor

// @f4 0x1403aad50
namespace ns_TESLandTexture_InitializeData {
// Sets a land texture form's data to its defaults: no texture set or material, friction, restitution and specular
// exponent 30, no shader texture index.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
class BGSTextureSet;
class BGSMaterialType;

struct TEXTURE_HAVOK_DATA
{
    int8_t friction;
    int8_t restitution;
};

// src: RTTI (TESLandTexture)
class TESLandTexture
{
public:
    void InitializeData();

    unsigned char unknown000[0x20];
    BGSTextureSet* textureSet;
    TEXTURE_HAVOK_DATA havokData;
    unsigned char unknown02A[0x6];
    BGSMaterialType* materialType;
    int8_t specularExponent;
    unsigned char unknown039[0x3];
    int32_t shaderTextureIndex;
};

void TESLandTexture::InitializeData()
{
    textureSet = 0;
    havokData.friction = 30;
    havokData.restitution = 30;
    materialType = 0;
    specularExponent = 30;
    shaderTextureIndex = -1;
}
}   // namespace ns_TESLandTexture_InitializeData

// @f4 0x1403aad80
namespace ns_TESLandTexture_ClearData {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* memory, bool aligned) throw();
};

class TESGrass;
typedef BSSimpleList<TESGrass*> GrassList;

void BSSimpleList_TESGrass_RemoveAll(GrassList* list, void* a, void* b) throw();   // BSSimpleList<TESGrass*>::RemoveAll

class TESForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void ClearData();
    char pad08[0x20 - 0x08];
};

class TESLandTexture : public TESForm
{
public:
    virtual void ClearData();

    char pad20[0x40 - 0x20];
    GrassList TextureGrassList;     // 0x40
};

// src: PC_PDB_2019 0x1403aad80
void TESLandTexture::ClearData()
{
    ScopedMemoryContext scope(0x62);
    while (TextureGrassList.m_pkNext)
    {
        GrassList* node = TextureGrassList.m_pkNext;
        GrassList* next = node->m_pkNext;
        node->m_pkNext = 0;
        node = TextureGrassList.m_pkNext;
        if (node)
        {
            BSSimpleList_TESGrass_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(node, false);
        }
        TextureGrassList.m_pkNext = next;
    }
    TextureGrassList.m_item = 0;
}
}   // namespace ns_TESLandTexture_ClearData

// @f4 0x1403aae50
namespace ns_TESLandTexture_Load {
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
    CHUNK_TNAM = 0x4D414E54,
    CHUNK_HNAM = 0x4D414E48,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_GNAM = 0x4D414E47,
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


void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: modding community (BSSimpleList)
template <class T>
class BSSimpleList
{
public:
    struct Node
    {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

        T m_item;       // 00
        Node* m_next;   // 08
    };

    __forceinline void PushBack(T item)
    {
        Node* last = &m_head;
        while (last->m_next)
            last = last->m_next;
        if (last->m_item)
            last->m_next = new Node(item);
        else
            last->m_item = item;
    }

    Node m_head;        // 00
};

class BGSTextureSet;
class BGSMaterialType;
class TESGrass;

// src: modding community (TESLandTexture layout)
class TESLandTexture : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    BGSTextureSet* m_textureSet;            // 20 TNAM
    uint8_t m_havokData[2];                 // 28 HNAM
    uint8_t pad2a[0x30 - 0x2a];
    BGSMaterialType* m_materialType;        // 30 MNAM
    uint8_t m_specularExponent;             // 38 SNAM
    uint8_t pad39[0x40 - 0x39];
    BSSimpleList<TESGrass*> m_grasses;      // 40 GNAM
};

// src: symbol map (TESLandTexture::Load)
bool TESLandTexture::Load(TESFile* file)
{
    FormTypeScope scope(0x62);
    if (file->GetTESForm() != 0x17) {
        scope.Restore();
        return false;
    }
    LoadForm(file);
    do {
        switch (file->GetTESChunk()) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope editorScope(0x62);
            ScrapBuffer buffer;
            buffer.MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->GetChunkData(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.MemoryManager_AutoScrapBuffer_dtor();
            editorScope.Restore();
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
        case CHUNK_TNAM: {
            uint32_t formID = 0;
            file->GetChunkData(&formID, sizeof(formID));
            m_textureSet = (BGSTextureSet*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HNAM:
            file->GetChunkData(m_havokData, sizeof(m_havokData));
            break;
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            file->GetChunkData(&formID, sizeof(formID));
            m_materialType = (BGSMaterialType*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM:
            file->GetChunkData(&m_specularExponent, sizeof(m_specularExponent));
            break;
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            file->GetChunkData(&formID, sizeof(formID));
            if (formID)
                m_grasses.PushBack((TESGrass*)(uintptr_t)formID);
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
    } while (file->NextChunk());
    TESForm_SetInitialized(false);
    scope.Restore();
    return true;
}
}   // namespace ns_TESLandTexture_Load
