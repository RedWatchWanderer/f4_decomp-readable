// Functions of shared/tesforms/gameplay/BGSComponent in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1402cd340
namespace ns_BGSComponent_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSComponent_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSComponent_lambda_3917b636_operator_call

// @f4 0x1402cd390
namespace ns_BGSComponent_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSComponent_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSComponent_lambda_4b841932_operator_call

// @f4 0x1402cd3e0
namespace ns_BGSComponent_ctor {
uint64_t TESBoundObject_ctor();
uint64_t BGSLocalizedString_ctor(uint64_t);
uint64_t TESValueForm_ctor(uint64_t);
uint64_t BGSCraftingUseSound_ctor(uint64_t);

extern unsigned char TESFullName_vftable[];
extern unsigned char BGSComponent_vftable_TESBoundObject[];
extern unsigned char BGSComponent_vftable_TESFullName[];
extern unsigned char BGSComponent_vftable_TESValueForm[];
extern unsigned char BGSComponent_vftable_BGSCraftingUseSound[];

uint64_t BGSComponent_ctor(uint64_t arg1)
{
    TESBoundObject_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(TESFullName_vftable);
    BGSLocalizedString_ctor(arg1 + 0x70);
    TESValueForm_ctor(arg1 + 0x78);
    BGSCraftingUseSound_ctor(arg1 + 0x88);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSComponent_vftable_TESBoundObject);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 8;
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(BGSComponent_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(BGSComponent_vftable_TESValueForm);
    *reinterpret_cast<uint64_t*>(arg1 + 0x88) = reinterpret_cast<uintptr_t>(BGSComponent_vftable_BGSCraftingUseSound);
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0xa0) = static_cast<uint64_t>(0);
    return arg1;
}
}   // namespace ns_BGSComponent_ctor

// @f4 0x1402cd480
namespace ns_BGSComponent_InitializeData {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields98AndA0(uint8_t* fields) {
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
    *reinterpret_cast<uint64_t*>(fields + 160) = 0;
}
}   // namespace ns_BGSComponent_InitializeData

// @f4 0x1402cd4a0
namespace ns_BGSComponent_Load {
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
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_CUSD = 0x44535543,
    CHUNK_SNAM = 0x4D414E53,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_GNAM = 0x4D414E47,
};

class TESFile
{
public:
    uint8_t GetTESForm();                                      // form type of the current record
    ChunkID GetTESChunk();                                      // type of the current chunk
    bool NextChunk();
    bool TESFile_GetChunkData_uint(void* buffer, uint32_t size);             // reads the current chunk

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
    void MemoryManager_AutoScrapBuffer_ctor_uint64(size_t size, uint32_t alignment);       // constructor: allocates the buffer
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
    void LoadData(TESFile* file, void* data, uint32_t size); // copies the chunk into data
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
    void LoadFullNameChunk(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};

class BGSSoundDescriptorForm;
class TESObjectMISC;
class TESGlobal;

class TESBoundObject : public TESForm
{
public:
    uint8_t pad20[0x68 - 0x20];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();

    int32_t m_value;                                // 08
};

class BGSCraftingUseSound
{
public:
    virtual ~BGSCraftingUseSound();

    BGSSoundDescriptorForm* m_craftingUseSound;     // 08
};

class BGSComponent : public TESBoundObject, public TESFullName, public TESValueForm, public BGSCraftingUseSound
{
public:
    bool Load(TESFile* file);

    TESObjectMISC* m_scrapItem;                     // 98
    TESGlobal* m_modScrapScalar;                    // a0
};

// src: RTTI (BGSComponent vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSComponent::Load(TESFile* file)
{
    if (file->GetTESForm() != 8)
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
            file->TESFile_GetChunkData_uint(editorID, file->m_chunkSize);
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
        case CHUNK_DATA:
            LoadData(file, 0, 0);
            break;
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->LoadFullNameChunk(file);
            break;
        case CHUNK_CUSD: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData_uint(&formID, 4))
                m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t formID;
            file->TESFile_GetChunkData_uint(&formID, 4);
            m_craftingUseSound = (BGSSoundDescriptorForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_MNAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData_uint(&formID, 4))
                m_scrapItem = (TESObjectMISC*)(uintptr_t)formID;
            break;
        }
        case CHUNK_GNAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData_uint(&formID, 4))
                m_modScrapScalar = (TESGlobal*)(uintptr_t)formID;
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
}   // namespace ns_BGSComponent_Load

// @f4 0x1402cd7c0
namespace ns_BGSComponent_InitItemImpl {
class TESFile;
class TESObjectMISC;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
};

class TESObjectMISC : public TESForm
{
};

class TESGlobal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

// src: RTTI (class name), virtual function slot 22
class BGSComponent : public TESForm
{
public:
    void InitItemImpl();

    char pad08[0x98 - 0x08];
    union
    {
        uint32_t scrapItemId;           // 0x98
        TESObjectMISC* scrapItem;
    };
    union
    {
        uint32_t modScrapScalarId;      // 0xa0
        TESGlobal* modScrapScalar;
    };
};

void BGSComponent::InitItemImpl()
{
    uint32_t id = scrapItemId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        scrapItem = dynamic_cast<TESObjectMISC*>(TESForm_GetFormByNumericID(id));
    }
    id = modScrapScalarId;
    if (id)
    {
        AddCompileIndex(id, GetFile(-1));
        modScrapScalar = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(id));
    }
}
}   // namespace ns_BGSComponent_InitItemImpl

// @f4 0x1402cd880
namespace ns_BGSComponent_GetModScrapItemScalar {
struct Settings {
    uint8_t unk00[0x30];
    float value;
};

struct Owner {
    uint8_t unk00[0xa0];
    Settings* settings;
};

extern const float real_3f800000;

// The value from the owner's settings, or the default when it has none.
float BGSComponent_GetModScrapItemScalar(Owner* owner)
{
    if (owner->settings)
        return owner->settings->value;
    return real_3f800000;
}
}   // namespace ns_BGSComponent_GetModScrapItemScalar

// @f4 0x1402cd8b0
namespace ns_GetComponentsCMPO {
extern "C" void* GetComponentsCMPO(void* self, uint32_t type)
{
    if (type == 0x53554343)
    {
        if (self != nullptr)
        {
            return reinterpret_cast<uint8_t*>(self) + 0x88;
        }
    }
    return nullptr;
}
}   // namespace ns_GetComponentsCMPO

// @f4 0x1402cd8d0
namespace ns_BGSComponent_lambda_2994c79b_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSComponent_lambda_2994c79b_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSComponent_lambda_2994c79b_ctor

// @f4 0x1402cd8e0
namespace ns_BGSComponent_lambda_2994c79b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSComponent_lambda_2994c79b_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSComponent_lambda_2994c79b_operator_call

// @f4 0x1402cd960
namespace ns_BGSComponent_lambda_d0f47a56_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSComponent_lambda_d0f47a56_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSComponent_lambda_d0f47a56_operator_call

// @f4 0x1402cd9f0
namespace ns_BGSComponent_lambda_4ac3abc6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSComponent_lambda_4ac3abc6_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSComponent_lambda_4ac3abc6_operator_call

// @f4 0x1402cda10
namespace ns_BGSComponent_lambda_4ac3abc6_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSComponent_lambda_4ac3abc6_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSComponent_lambda_4ac3abc6_helper_func_cdecl

// @f4 0x1402cda60
namespace ns_BGSComponent_lambda_b2d37a97_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSComponent_lambda_b2d37a97_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSComponent_lambda_b2d37a97_operator_call

// @f4 0x1402cdab0
namespace ns_BGSComponent_lambda_b2d37a97_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSComponent_lambda_b2d37a97_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSComponent_lambda_b2d37a97_helper_func_cdecl

// @f4 0x1402cdb10
namespace ns_TESFile_GetChunkFormID_TESGlobal {
extern "C" bool TESFile_GetChunkData_uint(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID_TESGlobal(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData_uint(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkFormID_TESGlobal

// @f4 0x1402cdb50
namespace ns_TESFile_GetChunkFormID_TESObjectMISC {
extern "C" bool TESFile_GetChunkData_uint(void* self, uint32_t* out, uint32_t size);

extern "C" bool TESFile_GetChunkFormID_TESObjectMISC(void* self, uint64_t* out)
{
    uint32_t value = 0;
    bool result = TESFile_GetChunkData_uint(self, &value, 4);
    if (result) {
        *out = value;
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkFormID_TESObjectMISC

// @f4 0x1402cdbe0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectMISC_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectMISC {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectMISC_DEFINED
#define F4_FORM_REFERENCE_TESObjectMISC_DEFINED
class TESObjectMISC : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectMISC(FormReference<TESObjectMISC>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectMISC*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectMISC
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectMISC_DEFINED")

// @f4 0x1402cdc60
namespace ns_ConcreteFormFactory_BGSComponent_8_ctor {
class TESForm;
class BGSComponent;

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
ConcreteFormFactory<BGSComponent, 8>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(8, this);
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_ctor

// @f4 0x1402cdcd0
namespace ns_ConcreteFormFactory_BGSComponent_8_dtor {
class TESForm;
class BGSComponent;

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
ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(8);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_dtor

// @f4 0x1402cdd30
namespace ns_BGSComponent_dtor {
struct Member70
{
	char data[0x8];
};

struct Member78
{
	char data[0x10];
};

struct Member88
{
	char data[0x8];
};

struct Object
{
	char pad00[0x68];
	void** pVtable68;
	Member70 k70;
	Member78 k78;
	Member88 k88;
};
void BGSCraftingUseSound_dtor(void* apThis);
void TESValueForm_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];
void TESBoundObject_dtor(Object* apThis);

void BGSComponent_dtor(Object* apThis)
{
	BGSCraftingUseSound_dtor(&apThis->k88);
	TESValueForm_dtor(&apThis->k78);
	BSFixedStringCS_dtor(&apThis->k70);
	apThis->pVtable68 = BaseFormComponent_vftable;
	TESBoundObject_dtor(apThis);
}
}   // namespace ns_BGSComponent_dtor

// @f4 0x1402cdd70
namespace ns_TESForm_DefaultFormIDResolver_TESObjectMISC_operator_call {
// src: RTTI
class TESObjectMISC : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectMISC.
TESObjectMISC* TESForm_DefaultFormIDResolver_TESObjectMISC_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectMISC*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectMISC_operator_call

// @f4 0x1402cddd0
namespace ns_ConcreteFormFactory_BGSComponent_8_scalar_deleting_dtor {
struct MemoryManager;

struct ComponentFactory
{
    const void* const* vtable;
};

extern const void* const ConcreteFormFactory_BGSComponent_8_vftable[];
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(ComponentFactory* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeFactory(ComponentFactory* factory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
}

ComponentFactory* ConcreteFormFactory_BGSComponent_8_scalar_deleting_dtor(ComponentFactory* factory, uint32_t deletionFlags)
{
    const uint8_t componentFormType = 8;
    factory->vtable = ConcreteFormFactory_BGSComponent_8_vftable;
    IFormFactory_UnregisterFormFactory(componentFormType);
    IFormFactory_dtor(factory);
    if (deletionFlags & 1)
        FreeFactory(factory);
    return factory;
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_scalar_deleting_dtor

// @f4 0x1402cde40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSComponent;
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

ConcreteFormFactory<BGSComponent, 8>* ConcreteObjectFormFactory_BGSComponent_8_109_4_scalar_deleting_dtor(ConcreteFormFactory<BGSComponent, 8>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSComponent, 8>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402cdeb0
namespace ns_BGSComponent_scalar_deleting_dtor {
extern "C" void BGSCraftingUseSound_dtor(void* p);
extern "C" void TESValueForm_dtor(void* p);
extern "C" void BSFixedStringCS_dtor(void* p);
extern "C" void TESBoundObject_dtor(void* p);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

struct BaseFormComponent {
    BaseFormComponent() {}
    virtual void f();
};

void* BGSComponent_scalar_deleting_dtor(void* p, int flags) {
    BGSCraftingUseSound_dtor((char*)p + 0x88);
    TESValueForm_dtor((char*)p + 0x78);
    BSFixedStringCS_dtor((char*)p + 0x70);
    ((BaseFormComponent*)((char*)p + 0x68))->BaseFormComponent::BaseFormComponent();
    TESBoundObject_dtor(p);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
    }
    return p;
}
}   // namespace ns_BGSComponent_scalar_deleting_dtor

// @f4 0x1402cdf40
namespace ns_ConcreteFormFactory_BGSComponent_8_Create {
class MemoryManager;
class BGSComponent;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSComponent* BGSComponent_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSComponent, static_cast<ENUM_FORM_ID>(8)> {
public:
    virtual BGSComponent* Create();
};

// src: RTTI identifies the form factory specialization.
BGSComponent* ConcreteFormFactory<BGSComponent, static_cast<ENUM_FORM_ID>(8)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0xa8;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSComponent_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_Create

// @f4 0x1402cdf90
namespace ns_ConcreteFormFactory_BGSComponent_8_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSComponent factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSComponentFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x8);
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_GetFormID

// @f4 0x1402cdfa0
namespace ns_ConcreteFormFactory_BGSComponent_8_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSComponent_8_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSComponent_8_GetFormName

// @f4 0x1402cdfb0
namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSComponent factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSComponentFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectCategory

// @f4 0x1402cdfc0
namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectName

// @f4 0x1402cdfd0
namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSComponent factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(109);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSComponent_8_109_4_GetObjectType

// @f4 0x1402cdfe0
namespace ns_BGSCraftingUseSound_SetCraftingUseSound {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BGSCraftingUseSound_SetCraftingUseSound(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace ns_BGSCraftingUseSound_SetCraftingUseSound

// @f4 0x1429c0970
namespace ns_init_CMPOregister {
extern unsigned char CMPOregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsCMPO();

void init_CMPOregister()
{
    RegisterComponentAccessFunction_ctor(CMPOregister, 8, GetComponentsCMPO);
}
}   // namespace ns_init_CMPOregister

// @f4 0x1429c0990
namespace ns_init_DEG_15_BGSComponent {
extern float DEG_1_BGSComponent;
extern float real_41700000;
extern float DEG_15_BGSComponent;

void init_DEG_15_BGSComponent()
{
	DEG_15_BGSComponent = real_41700000 * DEG_1_BGSComponent;
}
}   // namespace ns_init_DEG_15_BGSComponent

// @f4 0x1429c09b0
namespace ns_init_DEG_1_BGSComponent {
extern float DEG_TO_RAD_BGSComponent;
extern float DEG_1_BGSComponent;

void init_DEG_1_BGSComponent()
{
    DEG_1_BGSComponent = DEG_TO_RAD_BGSComponent;
}
}   // namespace ns_init_DEG_1_BGSComponent

// @f4 0x1429c09d0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSComponent {
extern unsigned char EmptyIdentifierSC_BGSComponent[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSComponent()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSComponent, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSComponent

// @f4 0x1429c09e0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSComponent {
extern float fHk2BSScaleSC_BGSComponent;
extern float fBS2HkScaleSC_BGSComponent;

float init_bhkConvert_fBS2HkScaleSC_BGSComponent()
{
    fBS2HkScaleSC_BGSComponent = 1.0f / fHk2BSScaleSC_BGSComponent;
    return 1.0f / fHk2BSScaleSC_BGSComponent;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSComponent

// @f4 0x1429c0a00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSComponent {
extern float DEG_15_BGSComponent;
extern float fMaxAngleToConsiderForwardC_BGSComponent;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSComponent()
{
    fMaxAngleToConsiderForwardC_BGSComponent = DEG_15_BGSComponent;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSComponent

// @f4 0x1429c0a20
namespace ns_init_Movement_Constants_fSmallAngleS_BGSComponent {
extern float DEG_1_BGSComponent;
extern float fSmallAngleS_BGSComponent;

void init_Movement_Constants_fSmallAngleS_BGSComponent()
{
    fSmallAngleS_BGSComponent = DEG_1_BGSComponent;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSComponent

// @f4 0x1429c0a40
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSComponent {
extern float DEG_1_BGSComponent;
extern float fSmallAngleSpeedS_BGSComponent;

void init_Movement_Constants_fSmallAngleSpeedS_BGSComponent()
{
    fSmallAngleSpeedS_BGSComponent = DEG_1_BGSComponent;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSComponent

// @f4 0x1429c0a60
namespace ns_init_sComponentFactory {
extern void* sComponentFactory;
extern void* ConcreteObjectFormFactory_BGSComponent_8_109_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sComponentFactory();
int atexit_atonexit(void (*apFunc)());

void init_sComponentFactory()
{
	IFormFactory_RegisterFormFactory(8, &sComponentFactory);
	sComponentFactory = ConcreteObjectFormFactory_BGSComponent_8_109_4_vftable;
	atexit_atonexit(atexit_sComponentFactory);
}
}   // namespace ns_init_sComponentFactory

// @f4 0x1429c0a90
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSComponent {
extern "C" float fBS2HkScaleSC_BGSComponent;
extern "C" float vBS2HkScaleSC_BGSComponent;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSComponent;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSComponent;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSComponent()
{
    float v = fBS2HkScaleSC_BGSComponent;
    vBS2HkScaleSC_BGSComponent = v;
    vBS2HkScaleSC_m128_f32_1_BGSComponent = v;
    vBS2HkScaleSC_m128_f32_2_BGSComponent = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSComponent

// @f4 0x1429c0ac0
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSComponent {
extern "C" float fHk2BSScaleSC_BGSComponent;
extern "C" float vHk2BSScaleSC_BGSComponent;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSComponent;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSComponent;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSComponent()
{
    float v = fHk2BSScaleSC_BGSComponent;
    vHk2BSScaleSC_BGSComponent = v;
    vHk2BSScaleSC_m128_f32_1_BGSComponent = v;
    vHk2BSScaleSC_m128_f32_2_BGSComponent = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSComponent

// @f4 0x142b62450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSComponent {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSComponent
