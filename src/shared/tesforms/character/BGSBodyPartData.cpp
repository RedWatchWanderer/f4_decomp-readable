// Functions of shared/tesforms/character/BGSBodyPartData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include <intrin.h>
#include <stdarg.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x14055ef40
namespace ns_BGSBodyPartData_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSBodyPartData_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSBodyPartData_lambda_3917b636_operator_call

// @f4 0x14055ef90
namespace ns_BGSBodyPartData_lambda_4b841932_operator_call {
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

bool BGSBodyPartData_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSBodyPartData_lambda_4b841932_operator_call

// @f4 0x14055efe0
namespace ns_BGSBodyPartData_ctor {
extern uint8_t BGSBodyPartData_vftable_TESForm[];
extern uint8_t BGSBodyPartData_vftable_TESModel[];
extern uint8_t BGSBodyPartData_vftable_BGSPreloadable[];
void TESForm_ctor();
void TESModel_ctor(uint64_t);
void BSFixedString_ctor(uint64_t);
void memset_2(uint64_t, uint64_t, uint64_t);

uint64_t * BGSBodyPartData_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  TESModel_ctor((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)BGSBodyPartData_vftable_TESForm;
  argument1[4] = (uint64_t)BGSBodyPartData_vftable_TESModel;
  argument1[10] = (uint64_t)BGSBodyPartData_vftable_BGSPreloadable;
  BSFixedString_ctor((uint64_t)(argument1 + 0x25));
  BSFixedString_ctor((uint64_t)(argument1 + 0x26));
  BSFixedString_ctor((uint64_t)(argument1 + 0x27));
  BSFixedString_ctor((uint64_t)(argument1 + 0x28));
  BSFixedString_ctor((uint64_t)(argument1 + 0x29));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x60;
  memset_2((uint64_t)(argument1 + 0xb),(uint64_t)(0),(uint64_t)(0xd0));
  return argument1;
}
}   // namespace ns_BGSBodyPartData_ctor

// @f4 0x14055f130
namespace ns_BGSBodyPartData_ClearData {
void BGSBodyPartData_ClearParts();

void BGSBodyPartData_ClearData(void)
{
    BGSBodyPartData_ClearParts();
    return;
}
}   // namespace ns_BGSBodyPartData_ClearData

// @f4 0x14055f140
namespace ns_BGSBodyPartData_InitializeData {
class BGSBodyPart;

// src: RTTI .?AVBGSBodyPartData@@; slot 7 of its vtable clears the body part table. Its real name is not known yet; the
// 26-entry table follows the public modding-community layout of the class.
class BGSBodyPartData {
public:
    virtual void InitializeData();  // vtable slot 7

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
    BGSBodyPart* parts[26];  // 58
};

// Empties the body part table.
void BGSBodyPartData::InitializeData()
{
    memset(parts, 0, sizeof(parts));
}
}   // namespace ns_BGSBodyPartData_InitializeData

// @f4 0x14055f160
namespace ns_BGSBodyPartData_Load {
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
    CHUNK_BPTN = 0x4E545042,
    CHUNK_BPNN = 0x4E4E5042,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_RAGA = 0x41474152,
};

class TESFile
{
public:
    uint32_t GetTESForm();                                      // form type of the current record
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

class BSFixedStringCopy : public BSFixedString
{
public:
    void BSFixedString_operator_assign(const BSFixedString& other);               // assigns another string
};

// src: RTTI (BGSBodyPart)
class BGSBodyPart
{
public:
    BGSBodyPart* BGSBodyPart_ctor();                                 // constructor
    void BGSBodyPart_dtor();                                         // destructor
    bool Load(TESFile* file);                            // loads the part from its chunks

    uint8_t pad000[0x18];
    BSFixedStringCopy m_names[5];   // 018
    uint8_t pad040[0x114 - 0x40];
    uint8_t m_flags;                // 114
    uint8_t m_type;                 // 115
    uint8_t pad116[0x150 - 0x116];
};

class BGSPreloadable
{
public:
    virtual ~BGSPreloadable();
};

// src: RTTI (BGSBodyPartData)
class BGSBodyPartData : public TESForm, public TESModel, public BGSPreloadable
{
public:
    bool Load(TESFile* file);

    BGSBodyPart* m_parts[26];               // 058
    BSFixedStringCopy m_names[5];           // 128
};

// src: RTTI (BGSBodyPartData vtable slot 9 = TESForm::Load in the modding community's TESForm layout)
bool BGSBodyPartData::Load(TESFile* file)
{
    if (file->GetTESForm() != 0x60)
        return false;
    LoadForm(file);
    ChunkID chunk = file->GetTESChunk();
    while (chunk) {
        bool skipNext = false;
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
            static_cast<TESModel*>(this)->LoadModelChunk(file);
            break;
        case CHUNK_BPTN:
        case CHUNK_BPNN:
        case CHUNK_PNAM: {
            BGSBodyPart* part;
            void* memory = GetMemoryManager().Allocate(sizeof(BGSBodyPart), 0, false);
            if (memory)
                part = static_cast<BGSBodyPart*>(memory)->BGSBodyPart_ctor();
            else
                part = 0;
            if (!part->Load(file)) {
                if (part) {
                    part->BGSBodyPart_dtor();
                    GetMemoryManager().Deallocate(part, false);
                }
                return false;
            }
            const ChunkID next = file->GetTESChunk();
            if (next == CHUNK_RAGA || next == CHUNK_PNAM || next == CHUNK_BPNN || next == CHUNK_BPTN)
                skipNext = true;
            if (part) {
                const uint32_t type = part->m_type;
                if (type <= 25) {
                    BGSBodyPart* old = m_parts[type];
                    if (old) {
                        old->BGSBodyPart_dtor();
                        GetMemoryManager().Deallocate(old, false);
                    }
                    m_parts[type] = part;
                }
            }
            if ((part->m_flags & 2) && (part->m_flags & 4)) {
                m_names[0].BSFixedString_operator_assign(part->m_names[0]);
                m_names[1].BSFixedString_operator_assign(part->m_names[1]);
                m_names[2].BSFixedString_operator_assign(part->m_names[2]);
                m_names[3].BSFixedString_operator_assign(part->m_names[3]);
                m_names[4].BSFixedString_operator_assign(part->m_names[4]);
            }
            break;
        }
        case CHUNK_STCP:
            LoadSoundTagComponent(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!skipNext && !file->NextChunk())
            break;
        chunk = file->GetTESChunk();
    }
    return true;
}
}   // namespace ns_BGSBodyPartData_Load

// @f4 0x14055f510
namespace ns_BGSBodyPartData_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t BGSBodyPart_InitItem(uint64_t, uint64_t);

void BGSBodyPartData_InitItemImpl(uint64_t arg1)
{
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if ((static_cast<uint8_t>((value61 >> 3)) & 1) != 0) {
        return;
    } else {
        uint64_t loopValue1 = arg1 + 0x58;
        uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
        for (;;) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(loopValue1);
            if (!(value381 == 0)) {
                BGSBodyPart_InitItem(value381, arg1);
            }
            loopValue1 = (loopValue1 + 8);
            loopValue2 = (loopValue2 - 1);
            if (loopValue2 != 0) {
                continue;
            } else {
                TESForm_SetInitialized(arg1, 1);
                return;
            }
        }
    }
}
}   // namespace ns_BGSBodyPartData_InitItemImpl

// @f4 0x14055f570
namespace ns_BGSBodyPartData_ClearParts {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Entry;
void BGSBodyPart_dtor(Entry* entry);

struct Owner
{
    char pad00[0x58];
    Entry* entries[26];   // 0x58

    void BGSBodyPartData_ClearParts();
};

void Owner::BGSBodyPartData_ClearParts()
{
    for (int i = 0; i < 26; ++i)
    {
        Entry* entry = entries[i];
        if (entry)
        {
            BGSBodyPart_dtor(entry);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(entry, false);
        }
        entries[i] = 0;
    }
}
}   // namespace ns_BGSBodyPartData_ClearParts

// @f4 0x14055f600
namespace ns_BGSBodyPartData_GetBodyPart_BGSBodyPartDefs {
uint64_t BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(uint64_t arg1, uint64_t arg2)
{
    if (!(static_cast<uint32_t>(arg2) > 0x19)) {
        const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg2)))) * 8) + 0x58);
        return value1;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_BGSBodyPartData_GetBodyPart_BGSBodyPartDefs

// @f4 0x14055f620
namespace ns_BGSBodyPartData_GetBodyPart_ActorValueInfo {
class ActorValueInfo;

struct PART_DATA
{
    uint8_t pad0[0x80];
    ActorValueInfo* pActorValue;
};

class BGSBodyPart
{
public:
    uint8_t pad0[0x80];
    PART_DATA Data;
};

class BGSBodyPartData
{
public:
    uint8_t pad0[0x58];
    BGSBodyPart* pPartArray[26];

    BGSBodyPart* GetBodyPart(const ActorValueInfo* apInfo) const;
};

// src: PC_PDB_2019 0x14055f620
BGSBodyPart* BGSBodyPartData::GetBodyPart(const ActorValueInfo* apInfo) const
{
    BGSBodyPart* pResult = 0;
    if (apInfo)
    {
        for (__int64 i = 0; i < 26; ++i)
        {
            if (pPartArray[i] && pPartArray[i]->Data.pActorValue == apInfo)
            {
                pResult = pPartArray[i];
                break;
            }
        }
    }
    return pResult;
}
}   // namespace ns_BGSBodyPartData_GetBodyPart_ActorValueInfo

// @f4 0x14055f660
namespace ns_BGSBodyPartData_GetBodyPart_BGSEquipSlot {
struct FilterKey;
struct FilterSet;

struct FilterEntry
{
    static const size_t keyOffset = 0x40;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

struct FilterSlot
{
    static const size_t keyOffset = 0x100;

    const FilterKey* Key() const
    {
        return *reinterpret_cast<FilterKey* const*>(reinterpret_cast<const char*>(this) + keyOffset);
    }
};

const FilterEntry* BGSEquipSlot_GetBaseSlot(const FilterSet* filters, uint32_t index);

struct FilterLookup
{
    static const size_t slotsOffset = 0x58;
    static const ptrdiff_t slotCount = 26;

    FilterSlot* const* Slots() const
    {
        return reinterpret_cast<FilterSlot* const*>(reinterpret_cast<const char*>(this) + slotsOffset);
    }

    FilterSlot* BGSBodyPartData_GetBodyPart_BGSEquipSlot(const FilterSet* filters) const;
};

FilterSlot* FilterLookup::BGSBodyPartData_GetBodyPart_BGSEquipSlot(const FilterSet* filters) const
{
    const FilterKey* key;
    if (filters)
        key = BGSEquipSlot_GetBaseSlot(filters, 0)->Key();
    else
        key = 0;
    FilterSlot* result = 0;
    if (key)
    {
        for (ptrdiff_t index = 0; index < slotCount; ++index)
        {
            FilterSlot* slot = Slots()[index];
            if (slot && slot->Key() == key)
            {
                result = slot;
                break;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSBodyPartData_GetBodyPart_BGSEquipSlot

// @f4 0x14055f6d0
namespace ns_BGSBodyPartData_AddBodyPart {
struct FormData
{
    uint8_t formData[0x115];
    uint8_t category;
};

struct FormDataRegistry
{
    uint8_t registryState[0x58];
    FormData* categories[26];
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSBodyPart_dtor(FormData* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void BGSBodyPartData_AddBodyPart(FormDataRegistry* registry, FormData* data)
{
    if (data)
    {
        const uint32_t category = data->category;
        if (category <= 25)
        {
            FormData* previous = registry->categories[category];
            if (previous)
            {
                BGSBodyPart_dtor(previous);
                if (MemoryManager_Instance_uiinitFence != 2)
                {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
            }
            registry->categories[category] = data;
        }
    }
}
}   // namespace ns_BGSBodyPartData_AddBodyPart

// @f4 0x14055f760
namespace ns_BGSBodyPartData_TestHavokLayer {
uint64_t BGSBodyPart_TestHavokLayer(uint64_t);

void BGSBodyPartData_TestHavokLayer(uint64_t arg1)
{
    uint64_t loopValue1 = arg1 + 0x58;
    uint64_t loopValue2 = static_cast<uint64_t>(0x1a);
    for (;;) {
        const uint64_t value191 = *reinterpret_cast<const uint64_t*>(loopValue1);
        if (!(value191 == 0)) {
            BGSBodyPart_TestHavokLayer(value191);
        }
        loopValue1 = (loopValue1 + 8);
        loopValue2 = (loopValue2 - 1);
        if (!(loopValue2 != 0)) {
            break;
        }
    }
}
}   // namespace ns_BGSBodyPartData_TestHavokLayer

// @f4 0x14055f7a0
namespace ns_BGSBodyPartData_GenerateDefaultBodyPartData {
// src: RTTI (class key); only the virtual slots this code calls are named
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29(bool value);
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void SetFormID(uint32_t formID, bool updateFile);
};

// src: RTTI (class key)
class BGSBodyPartData : public TESForm
{
};

struct TESDataHandler;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern BGSBodyPartData* BGSBodyPartData_pDefaultBodyPartData;
extern BGSBodyPartData* BGSBodyPartData_pPlayerBodyPartData;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
BGSBodyPartData* BGSBodyPartData_ctor(void* memory);
void TESDataHandler_AddFormToDataHandler(TESDataHandler* handler, TESForm* form);

// Looks up the default and player body part data forms, creating them when the data files do not supply them.
void BGSBodyPartData_GenerateDefaultBodyPartData()
{
    BGSBodyPartData_pDefaultBodyPartData = dynamic_cast<BGSBodyPartData*>(TESForm_GetFormByNumericID(0x1D));
    if (!BGSBodyPartData_pDefaultBodyPartData) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x150, 0, false);
        BGSBodyPartData_pDefaultBodyPartData = memory ? BGSBodyPartData_ctor(memory) : 0;
        BGSBodyPartData_pDefaultBodyPartData->SetFormID(0x1D, true);
        BGSBodyPartData_pDefaultBodyPartData->SetFormEditorID("DefaultBodyPartData");
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BGSBodyPartData_pDefaultBodyPartData);
        BGSBodyPartData_pDefaultBodyPartData->Unk29(false);
    }

    BGSBodyPartData_pPlayerBodyPartData = dynamic_cast<BGSBodyPartData*>(TESForm_GetFormByNumericID(0x1C));
    if (!BGSBodyPartData_pPlayerBodyPartData) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Instance_cbuffer.Allocate(0x150, 0, false);
        BGSBodyPartData_pPlayerBodyPartData = memory ? BGSBodyPartData_ctor(memory) : 0;
        BGSBodyPartData_pPlayerBodyPartData->SetFormID(0x1C, true);
        BGSBodyPartData_pPlayerBodyPartData->SetFormEditorID("PlayerBodyPartData");
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BGSBodyPartData_pPlayerBodyPartData);
        BGSBodyPartData_pPlayerBodyPartData->Unk29(false);
        BGSBodyPartData_pPlayerBodyPartData = 0;
    }
}
}   // namespace ns_BGSBodyPartData_GenerateDefaultBodyPartData

// @f4 0x14055f980
namespace ns_BGSBodyPartData_QueueModelsImpl {
struct BodyPart;
struct FormLoadContext;
struct FormLoadState;

struct BodyPartData
{
    const void* vtable;
    BodyPart* parts[26];

    void BGSBodyPartData_QueueModelsImpl(FormLoadContext* context, uint32_t flags, FormLoadState* state);
};

void BGSBodyPart_QueueModels(BodyPart* part, FormLoadContext* context, uint32_t flags, FormLoadState* state);

void BodyPartData::BGSBodyPartData_QueueModelsImpl(FormLoadContext* context, uint32_t flags, FormLoadState* state)
{
    for (size_t index = 0; index < 26; ++index)
    {
        BodyPart* part = parts[index];
        if (part)
            BGSBodyPart_QueueModels(part, context, flags, state);
    }
}
}   // namespace ns_BGSBodyPartData_QueueModelsImpl

// @f4 0x14055fa30
namespace ns_BGSBodyPartData_lambda_be26e286_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSBodyPartData_lambda_be26e286_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSBodyPartData_lambda_be26e286_operator_call

// @f4 0x14055fab0
namespace ns_BGSBodyPartData_lambda_90e54c26_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSBodyPartData_lambda_90e54c26_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSBodyPartData_lambda_90e54c26_operator_call

// @f4 0x14055fb40
namespace ns_BGSBodyPartData_lambda_0d6aa625_operator_call {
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

bool BGSBodyPartData_lambda_0d6aa625_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSBodyPartData_lambda_0d6aa625_operator_call

// @f4 0x14055fb90
namespace ns_BGSBodyPartData_lambda_0d6aa625_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBodyPartData_lambda_0d6aa625_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSBodyPartData_lambda_0d6aa625_helper_func_cdecl

// @f4 0x14055fc10
namespace ns_BGSBodyPartData_lambda_43d6b70b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSBodyPartData_lambda_43d6b70b_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSBodyPartData_lambda_43d6b70b_operator_call

// @f4 0x14055fc30
namespace ns_BGSBodyPartData_lambda_43d6b70b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSBodyPartData_lambda_43d6b70b_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSBodyPartData_lambda_43d6b70b_helper_func_cdecl

// @f4 0x14055fcf0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b34b2bd4 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b34b2bd4(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_b34b2bd4

// @f4 0x14055fd70
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_eadcb054_lambda_8b3960bd

// @f4 0x14055fe40
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_ctor {
class TESForm;
class BGSBodyPartData;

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
ConcreteFormFactory<BGSBodyPartData, 96>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(96, this);
}
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_ctor

// @f4 0x14055feb0
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_dtor {
class TESForm;
class BGSBodyPartData;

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
ConcreteFormFactory<BGSBodyPartData, 96>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(96);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_dtor

// @f4 0x14055ff10
namespace ns_BGSBodyPartDefs_HitReactionData_operator_assign {
void BSFixedString_operator_assign(void*, void*);

void* BGSBodyPartDefs_HitReactionData_operator_assign(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign(apArg1, apArg2);
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 8));
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x10),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x10));
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x18),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x18));
    BSFixedString_operator_assign(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x20),
                   reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg2) + 0x20));
    return apArg1;
}
}   // namespace ns_BGSBodyPartDefs_HitReactionData_operator_assign

// @f4 0x14055fff0
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for BGSBodyPartData (form type 0x60).
struct BGSBodyPartDataFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_BGSBodyPartData_96_vftable; // ConcreteFormFactory<BGSBodyPartData, 96> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(BGSBodyPartDataFormFactory* factory);

// src: RTTI ConcreteObjectFormFactory<BGSBodyPartData, 96, 40, 0> (vtable slot 0); the derived destructor is empty, so only the ConcreteFormFactory base vtable store remains
BGSBodyPartDataFormFactory* ConcreteObjectFormFactory_BGSBodyPartData_ScalarDeletingDestructor(BGSBodyPartDataFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_BGSBodyPartData_96_vftable;
    IFormFactory_UnregisterFormFactory(0x60);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_scalar_deleting_dtor

// @f4 0x140560060
namespace ns_BGSBodyPart_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSBodyPart_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSBodyPart_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSBodyPart_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSBodyPart_scalar_deleting_dtor

// @f4 0x1405600c0
namespace ns_BGSBodyPartData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSBodyPartData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSBodyPartData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSBodyPartData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSBodyPartData_scalar_deleting_dtor

// @f4 0x140560120
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_Create {
class MemoryManager;
class BGSBodyPartData;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSBodyPartData* BGSBodyPartData_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSBodyPartData, static_cast<ENUM_FORM_ID>(96)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSBodyPartData* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSBodyPartData* ConcreteFormFactory<BGSBodyPartData, static_cast<ENUM_FORM_ID>(96)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x150;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BGSBodyPartData_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_Create

// @f4 0x140560170
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSBodyPartData;

const ENUM_FORM_ID kBPTD = static_cast<ENUM_FORM_ID>(0x60);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSBodyPartData, kBPTD>*)
{
    return kBPTD;
}
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_GetFormID

// @f4 0x140560180
namespace ns_ConcreteFormFactory_BGSBodyPartData_96_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSBodyPartData_96_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSBodyPartData_96_GetFormName

// @f4 0x140560190
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectCategory {
// Virtual slot 6 of the body-part-data object form factory (RTTI). This
// override reports a constant zero.
int ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectCategory()
{
    return 0;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectCategory

// @f4 0x1405601a0
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectName

// @f4 0x1405601b0
namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSBodyPartData;

const OBJECT_TYPE kBGSBodyPartDataObjectType = static_cast<OBJECT_TYPE>(40);
typedef ConcreteObjectFormFactory<
    BGSBodyPartData, static_cast<ENUM_FORM_ID>(0x60),
    kBGSBodyPartDataObjectType, static_cast<OBJECT_CATEGORY_TYPE>(0)> BGSBodyPartDataObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSBodyPartDataObjectFactory*)
{
    return kBGSBodyPartDataObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_GetObjectType

// @f4 0x1405601c0
namespace ns_BGSBodyPart_IsHitReactionDefault {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool BGSBodyPart_IsHitReactionDefault(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSBodyPart_IsHitReactionDefault

// @f4 0x1405601d0
namespace ns_BGSBodyPart_IsHitReactionEnabled {
struct Flags
{
	char pad00[0x114];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool BGSBodyPart_IsHitReactionEnabled(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_BGSBodyPart_IsHitReactionEnabled

// @f4 0x1405601e0
namespace ns_BGSBodyPart_QHitReactionData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSBodyPart_QHitReactionData(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BGSBodyPart_QHitReactionData

// @f4 0x1429d2c80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData

// @f4 0x1429d2c90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData

// @f4 0x1429d2ca0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData

// @f4 0x1429d2cb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBodyPartData {
extern unsigned char EmptyIdentifierSC_BGSBodyPartData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBodyPartData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBodyPartData, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSBodyPartData

// @f4 0x1429d2cc0
namespace ns_init_sBodyPartDataFactory {
extern void* sBodyPartDataFactory;
extern void* ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sBodyPartDataFactory();
int atexit_atonexit(void (*apFunc)());

void init_sBodyPartDataFactory()
{
	IFormFactory_RegisterFormFactory(0x60, &sBodyPartDataFactory);
	sBodyPartDataFactory = ConcreteObjectFormFactory_BGSBodyPartData_96_40_0_vftable;
	atexit_atonexit(atexit_sBodyPartDataFactory);
}
}   // namespace ns_init_sBodyPartDataFactory

// @f4 0x142b6d110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSBodyPartData

// @f4 0x142b6d120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSBodyPartData

// @f4 0x142b6d130
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSBodyPartData
