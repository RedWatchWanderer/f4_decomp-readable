// Functions of shared/tesforms/objects/BGSHazard in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1402ee370
namespace ns_BGSHazard_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSHazard_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSHazard_lambda_3763db3e_ctor

// @f4 0x1402ee390
namespace ns_BGSHazard_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSHazard_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSHazard_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSHazard_lambda_3763db3e_operator_call

// @f4 0x1402ee3d0
namespace ns_BGSHazard_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSHazard_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSHazard_lambda_3917b636_ctor

// @f4 0x1402ee3e0
namespace ns_BGSHazard_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSHazard_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSHazard_lambda_3917b636_operator_call

// @f4 0x1402ee430
namespace ns_BGSHazard_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHazard_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSHazard_lambda_4b841932_operator_call

// @f4 0x1402ee4a0
namespace ns_BGSHazard_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int BGSHazard_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_BGSHazard_lambda_b4f61d57_operator_call

// @f4 0x1402ee500
namespace ns_BGSHazard_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int BGSHazard_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_BGSHazard_lambda_8070c6ed_operator_call

// @f4 0x1402ee580
namespace ns_BGSHazardData_LoadFrom {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t leading[6];
    uint64_t widened[4];
    uint32_t trailing[3];
};
}

// src: six leading words, four widened words and three trailing words in the stream.
void ReadMixedWidthRecord(packed_record::Record* output, packed_record::Reader* reader) {
    uint32_t first = 0;
    uint32_t second = 0;
    uint32_t third = 0;
    uint32_t fourth = 0;

    reader->ReadWord(&output->leading[0]);
    reader->ReadWord(&output->leading[1]);
    reader->ReadWord(&output->leading[2]);
    reader->ReadWord(&output->leading[3]);
    reader->ReadWord(&output->leading[4]);
    reader->ReadWord(&output->leading[5]);
    reader->ReadWord(&first);
    reader->ReadWord(&second);
    reader->ReadWord(&third);
    reader->ReadWord(&fourth);
    reader->ReadWord(&output->trailing[0]);
    reader->ReadWord(&output->trailing[1]);
    reader->ReadWord(&output->trailing[2]);

    output->widened[0] = first;
    output->widened[1] = second;
    output->widened[2] = third;
    output->widened[3] = fourth;
}
}   // namespace ns_BGSHazardData_LoadFrom

// @f4 0x1402ee8c0
namespace ns_BGSHazard_ctor {
extern unsigned char TESFullName_vftable[];
extern unsigned char BGSPreloadable_vftable[];
extern unsigned char BGSHazard_vftable_TESBoundObject[];
extern unsigned char BGSHazard_vftable_TESFullName[];
extern unsigned char BGSHazard_vftable_TESModel[];
extern unsigned char BGSHazard_vftable_BGSPreloadable[];
extern unsigned char BGSHazard_vftable_TESImageSpaceModifiableForm[];
extern float fHazardDefaultTargetInterval_uValue_str;

void TESImageSpaceModifiableForm_ctor(void*);
void TESModel_ctor(void*);
void BGSLocalizedString_ctor(void*);
void TESBoundObject_ctor(void*);

void* BGSHazard_ctor(void* rsi)
{
    TESBoundObject_ctor(rsi);
    *(void**)((uint8_t*)rsi + 0x68) = (void*)TESFullName_vftable;
    BGSLocalizedString_ctor((uint8_t*)rsi + 0x70);
    TESModel_ctor((uint8_t*)rsi + 0x78);
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)BGSPreloadable_vftable;
    TESImageSpaceModifiableForm_ctor((uint8_t*)rsi + 0xb0);
    *(void**)rsi = (void*)BGSHazard_vftable_TESBoundObject;
    *(void**)((uint8_t*)rsi + 0x68) = (void*)BGSHazard_vftable_TESFullName;
    *(void**)((uint8_t*)rsi + 0x78) = (void*)BGSHazard_vftable_TESModel;
    *(void**)((uint8_t*)rsi + 0xa8) = (void*)BGSHazard_vftable_BGSPreloadable;
    *(void**)((uint8_t*)rsi + 0xb0) = (void*)BGSHazard_vftable_TESImageSpaceModifiableForm;
    uint64_t rax = 0;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xd8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xe8))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf0))[0] = rax;
    (&*(uint64_t*)((uint8_t*)rsi + 0xf8))[0] = rax;
    *(uint32_t*)((uint8_t*)rsi + 0x100) = 0;
    (&*(uint8_t*)((uint8_t*)rsi + 0x1a))[0] = 0x34;
    *(uint64_t*)((uint8_t*)rsi + 0xc0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xc8) = rax;
    float xmm0 = fHazardDefaultTargetInterval_uValue_str;
    *(uint64_t*)((uint8_t*)rsi + 0xfc) = rax;
    *(uint32_t*)((uint8_t*)rsi + 0xf8) = 0;
    (&*(float*)((uint8_t*)rsi + 0xd0))[0] = xmm0;
    *(uint32_t*)((uint8_t*)rsi + 0xd4) = 0;
    *(uint64_t*)((uint8_t*)rsi + 0xd8) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xf0) = rax;
    *(uint64_t*)((uint8_t*)rsi + 0xe8) = rax;
    return rsi;
}
}   // namespace ns_BGSHazard_ctor

// @f4 0x1402ee9f0
namespace ns_BGSHazard_dtor {
class BSFixedStringCS
{
public:
    ~BSFixedStringCS() throw();
    const char* pString;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
    virtual void InitializeDataComponent();
};

class TESForm
{
public:
    virtual ~TESForm() throw();
    char pad[0x60];
};

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject() throw();
};

class TESFullName : public BaseFormComponent
{
public:

    BSFixedStringCS fullName;
};

class TESModel : public BaseFormComponent
{
public:
    virtual ~TESModel() throw();
    char pad[0x30 - 8];
};

class BGSPreloadable : public BaseFormComponent
{
public:
    virtual ~BGSPreloadable() throw() {}
};

class TESImageSpaceModifiableForm : public BaseFormComponent
{
public:
    virtual ~TESImageSpaceModifiableForm() throw() {}
};

class BGSHazard : public TESBoundObject, public TESFullName, public TESModel, public BGSPreloadable, public TESImageSpaceModifiableForm
{
public:
    virtual ~BGSHazard() throw();
    char data[0xc0 - 0xb8 + 0x48];
};

// src: PC_PDB_2019 0x1402ee9f0
BGSHazard::~BGSHazard() throw()
{
}
}   // namespace ns_BGSHazard_dtor

// @f4 0x1402eea60
namespace ns_BGSHazard_GetData {
struct Obj { char m_pad[1]; };
Obj* BGSHazard_GetData(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace ns_BGSHazard_GetData

// @f4 0x1402eea70
namespace ns_BGSHazard_InitializeData {
// Sets a hazard form's data to its defaults: everything zero except the target interval.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; BGSHazardData after CommonLibF4 TESBoundObjects.h.
class MagicItem;
class TESObjectLIGH;
class BGSImpactDataSet;
class BGSSoundDescriptorForm;

extern float fHazardDefaultTargetInterval_uValue_str;              // the default target interval

struct BGSHazardData
{
    uint32_t limit;
    float radius;
    float lifetime;
    float imageSpaceRadius;
    float targetInterval;
    uint32_t flags;
    MagicItem* spell;
    TESObjectLIGH* light;
    BGSImpactDataSet* impactDataSet;
    BGSSoundDescriptorForm* sound;
    float fullEffectRadius;
    float taperWeight;
    float taperCurve;
};

// src: RTTI (BGSHazard)
class BGSHazard
{
public:
    void InitializeData();

    unsigned char unknown000[0xC0];
    BGSHazardData data;
};

void BGSHazard::InitializeData()
{
    data.limit = 0;
    data.radius = 0.0f;
    data.lifetime = 0.0f;
    data.imageSpaceRadius = 0.0f;
    data.targetInterval = fHazardDefaultTargetInterval_uValue_str;
    data.taperWeight = 0.0f;
    data.taperCurve = 0.0f;
    data.fullEffectRadius = 0.0f;
    data.flags = 0;
    data.spell = 0;
    data.light = 0;
    data.sound = 0;
    data.impactDataSet = 0;
}
}   // namespace ns_BGSHazard_InitializeData

// @f4 0x1402eead0
namespace ns_BGSHazard_Load {
// BGSHazard::Load  // src: PDB 1.10.155

// Cell's temporary loading data, stored in thread-local storage.  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;

// src: PDB 1.10.155
struct TESFile
{
    char reserved00[0x2b8];
    uint32_t m_actualChunkSize; // +0x2b8
};

// src: PDB 1.10.155
struct TESFullName
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct TESModel
{
    char reserved00[0x40];
};

// src: PDB 1.10.155
struct BGSHazardData
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct BGSModTemplateItems
{
    char reserved00[0x10];
};

// src: PDB 1.10.155
struct AutoScrapBuffer
{
    char* pPtr; // +0
};

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// BGSHazard vtable order  // src: PDB 1.10.155
struct BGSHazard
{
    virtual void v00() = 0; // +0x000
    virtual void v01() = 0; // +0x008
    virtual void v02() = 0; // +0x010
    virtual void v03() = 0; // +0x018
    virtual void v04() = 0; // +0x020
    virtual void v05() = 0; // +0x028
    virtual void v06() = 0; // +0x030
    virtual void v07() = 0; // +0x038
    virtual void ClearData() = 0; // +0x040 slot 8
    virtual void v09() = 0; // +0x048
    virtual void v10() = 0; // +0x050
    virtual void v11() = 0; // +0x058
    virtual void v12() = 0; // +0x060
    virtual void v13() = 0; // +0x068
    virtual void v14() = 0; // +0x070
    virtual void v15() = 0; // +0x078
    virtual void v16() = 0; // +0x080
    virtual void v17() = 0; // +0x088
    virtual void v18() = 0; // +0x090
    virtual void v19() = 0; // +0x098
    virtual void v20() = 0; // +0x0a0
    virtual void v21() = 0; // +0x0a8
    virtual void v22() = 0; // +0x0b0
    virtual void v23() = 0; // +0x0b8
    virtual void v24() = 0; // +0x0c0
    virtual void v25() = 0; // +0x0c8
    virtual void v26() = 0; // +0x0d0
    virtual void v27() = 0; // +0x0d8
    virtual void v28() = 0; // +0x0e0
    virtual void v29() = 0; // +0x0e8
    virtual void v30() = 0; // +0x0f0
    virtual void v31() = 0; // +0x0f8
    virtual void v32() = 0; // +0x100
    virtual void v33() = 0; // +0x108
    virtual void v34() = 0; // +0x110
    virtual void v35() = 0; // +0x118
    virtual void v36() = 0; // +0x120
    virtual void v37() = 0; // +0x128
    virtual void v38() = 0; // +0x130
    virtual void v39() = 0; // +0x138
    virtual void v40() = 0; // +0x140
    virtual void v41() = 0; // +0x148
    virtual void v42() = 0; // +0x150
    virtual void LoadObjectBound(TESFile* file) = 0; // +0x158 slot 43
    virtual void v44() = 0; // +0x160
    virtual void LoadPreviewTransform(TESFile* file) = 0; // +0x168 slot 45
    virtual void v46() = 0; // +0x170
    virtual void v47() = 0; // +0x178
    virtual void v48() = 0; // +0x180
    virtual void v49() = 0; // +0x188
    virtual void v50() = 0; // +0x190
    virtual void v51() = 0; // +0x198
    virtual void v52() = 0; // +0x1a0
    virtual void v53() = 0; // +0x1a8
    virtual void v54() = 0; // +0x1b0
    virtual void v55() = 0; // +0x1b8
    virtual void v56() = 0; // +0x1c0
    virtual void v57() = 0; // +0x1c8
    virtual void v58() = 0; // +0x1d0
    virtual void SetFormEditorID(const char* text) = 0; // +0x1d8 slot 59
    virtual void v60() = 0; // +0x1e0
    virtual void v61() = 0; // +0x1e8
    virtual void v62() = 0; // +0x1f0
    virtual void v63() = 0; // +0x1f8
    virtual void v64() = 0; // +0x200
    virtual void v65() = 0; // +0x208
    virtual void v66() = 0; // +0x210
    virtual void v67() = 0; // +0x218
    virtual BGSModTemplateItems* GetObjectTemplate() = 0; // +0x220 slot 68

    char reserved08[0x60]; // +0x008
    TESFullName fullName; // +0x068
    TESModel model; // +0x078
    void* pFormImageSpaceModifying; // +0x0b8
    BGSHazardData Data; // +0x0c0
};

// src: PDB 1.10.155
unsigned char TESFile_GetTESForm(TESFile* file);
void TESForm_LoadForm(BGSHazard* self, TESFile* file);
void TESForm_SetInitialized(BGSHazard* self, bool initialized);
int TESFile_GetTESChunk(TESFile* file);
bool TESFile_NextChunk(TESFile* file);
void TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void TESForm_LoadVMData(BGSHazard* self, TESFile* file);
void TESForm_LoadSoundTagComponent(BGSHazard* self, TESFile* file);
void TESFullName_LoadFullNameChunk(TESFullName* name, TESFile* file);
void TESModel_LoadModelChunk(TESModel* model, TESFile* file);
void TESFile_GetChunkDataStructStream_BGSHazardData(TESFile* file, BGSHazardData* data);
void MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t alignment);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void BGSMod_Template_Items_Load(BGSModTemplateItems* items, TESFile* file);

char BGSHazard_Load(BGSHazard* self, TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x34)
        return 0;

    self->ClearData();
    TESForm_LoadForm(self, apFile);
    TESForm_SetInitialized(self, false);

    int chunk = TESFile_GetTESChunk(apFile);
    if (chunk != 0)
    {
    for (;;)
    {
        switch (chunk)
        {
        case 0x44414d56: // VMData
            TESForm_LoadVMData(self, apFile);
            break;

        case 0x44494445: // EDID
        {
            AutoScrapBuffer buffer;
            AllocationTagScope scope(0x62);

            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
            char* text = buffer.pPtr;
            TESFile_GetChunkData_uint(apFile, text, apFile->m_actualChunkSize);
            self->SetFormEditorID(text);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            etMemContextS = scope.saved;
            break;
        }

        case 0x444e424f: // OBND
            self->LoadObjectBound(apFile);
            break;

        case 0x4554424f: // template
        case 0x4c4d424f: // template
        case 0x544c424f: // template
        {
            BGSModTemplateItems* items = self->GetObjectTemplate();
            if (items != nullptr)
                BGSMod_Template_Items_Load(items, apFile);
            break;
        }

        case 0x4c444f4d: // model
        case 0x54444f4d: // model
            TESModel_LoadModelChunk(&self->model, apFile);
            break;

        case 0x4c4c5546: // FULL
            TESFullName_LoadFullNameChunk(&self->fullName, apFile);
            break;

        case 0x4d414e44: // DNAM
            TESFile_GetChunkDataStructStream_BGSHazardData(apFile, &self->Data);
            break;

        case 0x4d414e4d: // IMPS
        {
            uint32_t imageModifier = 0;
            TESFile_GetChunkData_uint(apFile, &imageModifier, 4);
            self->pFormImageSpaceModifying = (void*)(uint64_t)imageModifier;
            break;
        }

        case 0x4e525450: // preview transform
            self->LoadPreviewTransform(apFile);
            break;

        case 0x50435453: // SCTP
            TESForm_LoadSoundTagComponent(self, apFile);
            break;

        default:
            break;
        }

        if (TESFile_NextChunk(apFile))
        {
            chunk = TESFile_GetTESChunk(apFile);
            if (chunk != 0)
                continue;
        }
        break;
    }
    }
    return 1;
}
}   // namespace ns_BGSHazard_Load

// @f4 0x1402eed40
namespace ns_BGSHazard_InitItemImpl {
class TESForm{public:virtual ~TESForm();unsigned f8,fc,flags,f14;bool IsDeleted()const{return (flags>>3)&1;}void* GetFile(int);void TESForm_SetInitialized(bool);};
class TESObjectLIGH:public TESForm{};class MagicItem:public TESForm{};class BGSImpactDataSet:public TESForm{};
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);void* BGSAudio_GetSoundDescriptor_uint(unsigned);
class Object:public TESForm{public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;void* p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;MagicItem* d8;TESObjectLIGH* e0;BGSImpactDataSet* e8;void* f0;void BGSHazard_InitItemImpl();};
void Object::BGSHazard_InitItemImpl(){if(IsDeleted())return;unsigned id;id=(unsigned)(size_t)e0;if(id){TESForm_AddCompileIndex(id,GetFile(-1));e0=dynamic_cast<TESObjectLIGH*>(TESForm_GetFormByNumericID(id));}id=(unsigned)(size_t)f0;if(id){TESForm_AddCompileIndex(id,GetFile(-1));f0=BGSAudio_GetSoundDescriptor_uint(id);}id=(unsigned)(size_t)d8;if(id){TESForm_AddCompileIndex(id,GetFile(-1));d8=dynamic_cast<MagicItem*>(TESForm_GetFormByNumericID(id));}id=(unsigned)(size_t)e8;if(id){TESForm_AddCompileIndex(id,GetFile(-1));e8=dynamic_cast<BGSImpactDataSet*>(TESForm_GetFormByNumericID(id));}TESForm_SetInitialized(true);}
}   // namespace ns_BGSHazard_InitItemImpl

// @f4 0x1402eeed0
namespace ns_BGSHazard_GetDecalTextureSet {
uint64_t BGSImpactDataSet_GetImpactData_uint(uint64_t);

uint64_t BGSHazard_GetDecalTextureSet(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe8);
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BGSImpactDataSet_GetImpactData_uint(value1);
        if (!(callResult1 == 0)) {
            const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x68);
            return value3;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_BGSHazard_GetDecalTextureSet

// @f4 0x1402eef20
namespace ns_BGSHazard_TestHavokLayer {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void BGSDebris_TestHavokLayer_char(void* self);

extern "C" void BGSHazard_TestHavokLayer(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (BSFixedString_QLength(p + 0x80)) {
        void** obj = reinterpret_cast<void**>(p + 0x78);
        void** vtable = reinterpret_cast<void**>(*obj);
        typedef void* (__fastcall *VFunc)(void*);
        void* result = reinterpret_cast<VFunc>(vtable[7])(obj);
        BGSDebris_TestHavokLayer_char(result);
    }
}
}   // namespace ns_BGSHazard_TestHavokLayer

// @f4 0x1402eef60
namespace ns_BGSHazard_QueueModelsImpl {
struct Primary {
    virtual void unk00();
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Secondary {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* arg, uint32_t flags, void* data, void* extra);
};

struct Handler : Primary, Secondary {
};

struct Owner {
    uint8_t unk00[0x40];
    Handler* handler;
};

struct Context {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

int BSFixedString_QLength(void* object);
int TES_GetLODMult(void* object);
void* BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(void* object);
void TESModelDB_TESQueuedHandles_AddRequest(void* target, void* arg, Context* context);

void BGSHazard_QueueModelsImpl(uint8_t* self, void* data, uint32_t flags, void* extra)
{
    if (BSFixedString_QLength(self - 0x28)) {
        uint8_t* base = self - 0xa8;
        void* target;
        if (base != 0)
            target = self - 0x30;
        else
            target = 0;

        int value = TES_GetLODMult(base);

        Context context;
        context.unk00 = value;
        context.unk04 = 0;
        context.unk08 = (uint8_t)((context.unk08 & 0xfd) | 0x3d);

        void* holder = BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(data);
        TESModelDB_TESQueuedHandles_AddRequest(*(void**)holder, target, &context);
    }

    Handler* handler = ((Owner*)self)->handler;
    if (handler != 0) {
        handler->unk38(data, flags, extra, 0);
    }
}
}   // namespace ns_BGSHazard_QueueModelsImpl

// @f4 0x1402ef040
namespace ns_BGSHazard_lambda_726ab670_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSHazard_lambda_726ab670_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSHazard_lambda_726ab670_operator_call

// @f4 0x1402ef0c0
namespace ns_BGSHazard_lambda_521056c5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSHazard_lambda_521056c5_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSHazard_lambda_521056c5_operator_call

// @f4 0x1402ef140
namespace ns_BGSHazard_lambda_37e52a2e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSHazard_lambda_37e52a2e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSHazard_lambda_37e52a2e_operator_call

// @f4 0x1402ef1d0
namespace ns_BGSHazard_lambda_4ddbb828_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSHazard_lambda_4ddbb828_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSHazard_lambda_4ddbb828_operator_call

// @f4 0x1402ef1f0
namespace ns_BGSHazard_lambda_4ddbb828_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSHazard_lambda_4ddbb828_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSHazard_lambda_4ddbb828_helper_func_cdecl

// @f4 0x1402ef220
namespace ns_BGSHazard_lambda_55c80bbc_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHazard_lambda_55c80bbc_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSHazard_lambda_55c80bbc_operator_call

// @f4 0x1402ef270
namespace ns_BGSHazard_lambda_55c80bbc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHazard_lambda_55c80bbc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSHazard_lambda_55c80bbc_helper_func_cdecl

// @f4 0x1402ef2f0
namespace ns_BGSHazard_lambda_c4b19af5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHazard_lambda_c4b19af5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSHazard_lambda_c4b19af5_operator_call

// @f4 0x1402ef340
namespace ns_BGSHazard_lambda_c4b19af5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSHazard_lambda_c4b19af5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSHazard_lambda_c4b19af5_helper_func_cdecl

// @f4 0x1402ef420
namespace ns_ConcreteFormFactory_BGSHazard_52_ctor {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(52, this);
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_ctor

// @f4 0x1402ef4c0
namespace ns_ConcreteFormFactory_BGSHazard_52_dtor {
class TESForm;
class BGSHazard;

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
ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(52);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_dtor

// @f4 0x1402ef550
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSHazard_52_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* ConcreteFormFactory_BGSHazard_52_scalar_deleting_dtor(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef5c0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSHazard;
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

ConcreteFormFactory<BGSHazard, 52>* ConcreteObjectFormFactory_BGSHazard_52_92_6_scalar_deleting_dtor(ConcreteFormFactory<BGSHazard, 52>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSHazard, 52>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402ef630
namespace ns_BGSHazard_scalar_deleting_dtor {
// BGSHazard_scalar_deleting_dtor: BGSHazard, virtual function slot 0 (the deleting
// destructor). Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BGSHazard
{
public:
    virtual BGSHazard* BGSHazard_scalar_deleting_dtor(unsigned int a_flags);

    void BGSHazard_dtor();
};

BGSHazard* BGSHazard::BGSHazard_scalar_deleting_dtor(unsigned int a_flags)
{
    BGSHazard_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BGSHazard_scalar_deleting_dtor

// @f4 0x1402ef690
namespace ns_ConcreteFormFactory_BGSHazard_52_Create {
class MemoryManager;
class BGSHazard;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSHazard* BGSHazard_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)> {
public:
    virtual BGSHazard* Create();
};

// src: RTTI identifies the form factory specialization.
BGSHazard* ConcreteFormFactory<BGSHazard, static_cast<ENUM_FORM_ID>(52)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x108;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSHazard_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_Create

// @f4 0x1402ef6e0
namespace ns_ConcreteFormFactory_BGSHazard_52_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSHazard;

const ENUM_FORM_ID kHAZD = static_cast<ENUM_FORM_ID>(0x34);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSHazard, kHAZD>*)
{
    return kHAZD;
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_GetFormID

// @f4 0x1402ef6f0
namespace ns_ConcreteFormFactory_BGSHazard_52_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_BGSHazard_52_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_BGSHazard_52_GetFormName

// @f4 0x1402ef700
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSHazardFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectCategory

// @f4 0x1402ef710
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectName

// @f4 0x1402ef720
namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSHazard factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSHazardFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x5c);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSHazard_52_92_6_GetObjectType

// @f4 0x1402ef730
namespace ns_BGSHazard_QImpactDataSet {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void* BGSHazard_QImpactDataSet(Obj* self) { return self->m_value; }
}   // namespace ns_BGSHazard_QImpactDataSet

// @f4 0x1429c1690
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSHazard {
extern unsigned char EmptyIdentifierSC_BGSHazard[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSHazard()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSHazard, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSHazard

// @f4 0x1429c1780
namespace ns_init_sHazardFactory {
extern void* sHazardFactory;
extern void* ConcreteObjectFormFactory_BGSHazard_52_92_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sHazardFactory();
int atexit_atonexit(void (*apFunc)());

void init_sHazardFactory()
{
	IFormFactory_RegisterFormFactory(0x34, &sHazardFactory);
	sHazardFactory = ConcreteObjectFormFactory_BGSHazard_52_92_6_vftable;
	atexit_atonexit(atexit_sHazardFactory);
}
}   // namespace ns_init_sHazardFactory
