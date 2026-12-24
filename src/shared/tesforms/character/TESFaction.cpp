// Functions of shared/tesforms/character/TESFaction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <string.h>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "TESForm.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405a42e0
namespace ns_TESFaction_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESFaction_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESFaction_lambda_3763db3e_ctor

// @f4 0x1405a4300
namespace ns_TESFaction_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESFaction_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESFaction_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESFaction_lambda_3763db3e_operator_call

// @f4 0x1405a4340
namespace ns_TESFaction_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESFaction_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESFaction_lambda_3917b636_ctor

// @f4 0x1405a4350
namespace ns_TESFaction_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESFaction_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_3917b636_operator_call

// @f4 0x1405a43a0
namespace ns_TESFaction_lambda_4b841932_operator_call {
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

bool TESFaction_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESFaction_lambda_4b841932_operator_call

// @f4 0x1405a4410
namespace ns_TESFaction_lambda_b4f61d57_operator_call {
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

int TESFaction_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_TESFaction_lambda_b4f61d57_operator_call

// @f4 0x1405a4470
namespace ns_TESFaction_lambda_8070c6ed_operator_call {
struct Arg;

// Receives the argument and reports whether it was accepted.
struct Handler {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool Process(Arg* arg);
};

// Holds a running flag and the handler that updates it.
struct Owner {
    bool* flag;        // +0x00
    Handler* handler;  // +0x08
};

int TESFaction_lambda_8070c6ed_operator_call(Owner* self, void* unused, Arg* arg)
{
    if (arg) {
        *self->flag &= self->handler->Process(arg);
    }
    return 1;
}
}   // namespace ns_TESFaction_lambda_8070c6ed_operator_call

// @f4 0x1405a44b0
namespace ns_FACTION_RANK_LoadFrom {
struct ByteStream
{
    char pad00[0x10];
    const uint8_t* cursor;      // 0x10
};

struct Value
{
    uint64_t value;             // 0x00
    uint8_t flag;               // 0x08
};

void FACTION_RANK_LoadFrom(Value* out, ByteStream* stream)
{
    union { uint32_t whole; uint8_t b[4]; } u;
    u.whole = 0;
    u.b[0] = *stream->cursor++;
    u.b[1] = *stream->cursor++;
    u.b[2] = *stream->cursor++;
    u.b[3] = *stream->cursor++;
    out->flag = *stream->cursor++;
    out->value = u.whole;
}
}   // namespace ns_FACTION_RANK_LoadFrom

// @f4 0x1405a45b0
namespace ns_TESFaction_dtor {
// TESFaction (src: RTTI)
struct TESFaction {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESReactionForm;
    char unknown38[0xa8];
    char membere0[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const BaseFormComponent_vftable[];
// src: RTTI vtable ??_7TESFaction@@6B@
extern const void* const TESFaction_vftable_TESForm[];
// src: RTTI vtable ??_7TESFaction@@6BTESFullName@@@
extern const void* const TESFaction_vftable_TESFullName[];
// src: RTTI vtable ??_7TESFaction@@6BTESReactionForm@@@
extern const void* const TESFaction_vftable_TESReactionForm[];
void TESForm_dtor(void* object);
void TESReactionForm_dtor(void* object);
void TESFaction_ClearData(void* object);
void BSSimpleList_RANK_DATA_dtor(void* object);
void BSFixedStringCS_dtor(void* object);

// src: RTTI (destructor of TESFaction; the scalar deleting destructor in vtable slot 0 calls it)
void TESFaction_Destructor(TESFaction* object)
{
    object->vtable = TESFaction_vftable_TESForm;
    object->vtableTESFullName = TESFaction_vftable_TESFullName;
    object->vtableTESReactionForm = TESFaction_vftable_TESReactionForm;
    TESFaction_ClearData(object);
    BSSimpleList_RANK_DATA_dtor(object->membere0);
    TESReactionForm_dtor(&object->vtableTESReactionForm);
    BSFixedStringCS_dtor(object->member28);
    object->vtableTESFullName = BaseFormComponent_vftable;
    TESForm_dtor(object);
}
}   // namespace ns_TESFaction_dtor

// @f4 0x1405a4630
namespace ns_TESFaction_InitializeData {
extern float real_ff7fffff;

struct FACTION_DATA {
    uint32_t flags;
    uint32_t pad04;
};

struct FACTION_CRIME_DATA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool bArrest;
    bool bAttackOnSight;
    uint16_t unk32;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
};

struct FACTION_VENDOR_DATA {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t unk34;
};

struct AITimeStamp {
    void Set(const float& val) {
        memcpy(&fTime, &val, sizeof(fTime));
    }
    float fTime;
};

class TESForm {
public:
    virtual ~TESForm() {}
    virtual void InitializeData() {}
    virtual void ClearData() {}
    virtual bool Load() { return false; }
    virtual bool LoadPartial() { return false; }
    virtual bool LoadEdit() { return false; }
    virtual TESForm* CreateDuplicateForm() { return 0; }
    virtual void vf7() {}

    uint8_t pad08[0x18];
};

class TESFullName {
public:
    virtual ~TESFullName() {}
    uint64_t pad08;
};

class TESReactionForm {
public:
    virtual ~TESReactionForm() {}
    uint64_t pad08[3];
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    virtual void InitializeData();

    void* pCrimeGoldMap;                 // 0x50
    FACTION_DATA data;                   // 0x58
    FACTION_CRIME_DATA CrimeData;        // 0x60
    FACTION_VENDOR_DATA VendorData;      // 0xa8
    BSSimpleList<void*> m_rankDataList;  // 0xe0
    int iMajorCrime;                     // 0xf0
    int iMinorCrime;                     // 0xf4
    AITimeStamp fResistArrestTimeStamp;  // 0xf8
    float fPCEnemyFlagTimeStamp;         // 0xfc
};

// src: PC_PDB_2019 0x1405a4630
void TESFaction::InitializeData()
{
    float initTime = real_ff7fffff;
    iMajorCrime = 0;
    iMinorCrime = 0;
    memset(&data, 0, 4);
    memset(&CrimeData, 0, sizeof(CrimeData));
    CrimeData.bArrest = true;
    CrimeData.bAttackOnSight = true;
    memset(&VendorData, 0, sizeof(VendorData));
    VendorData.unk08 = 1;
    VendorData.unk02 = 0x18;
    VendorData.unk0a = 1;
    pCrimeGoldMap = 0;
    fPCEnemyFlagTimeStamp = 3.402823466e+38F;
    VendorData.unk30 = 0xffffffff;
    fResistArrestTimeStamp.Set(initTime);
}
}   // namespace ns_TESFaction_InitializeData

// @f4 0x1405a4700
namespace ns_TESFaction_ClearData {
struct Object;
class Type1_b8;
struct Type2_50;

struct Object
{
	char pad00[0x50];
	Type2_50* p50;
	char pad58[0x60];
	Type1_b8* pb8;
	unsigned __int64 uc0;
};

class Type1_b8
{

public:
	virtual void V0(unsigned int);
};

struct Member8_Type2_50
{
	char data[0x8];
};

struct Type2_50
{
	char pad00[0x8];
	Member8_Type2_50 k8;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void TESFaction_ClearRankDataList();
void TESCondition_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_TESNPC_uint(void*);

void TESFaction_ClearData(Object* apThis)
{
	TESFaction_ClearRankDataList();
	Type1_b8* v0 = apThis->pb8;
	if (v0)
	{
	v0->V0(1);
	}
	unsigned __int64 v1 = apThis->uc0;
	if (v1)
	{
	TESCondition_dtor(v1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	}
	Type2_50* v2 = apThis->p50;
	if (v2)
	{
	BSTScatterTableBase_dtor_TESNPC_uint(&v2->k8);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v2, false);
	}
}
}   // namespace ns_TESFaction_ClearData

// @f4 0x1405a47c0
namespace ns_TESFaction_Load {
// src: RTTI (TESFaction). Loads a faction record from the plugin file:
// reads every chunk (ranks, reactions, crime and vendor data).

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void* AllocateDefaultAlignedBytes(uint64_t size);

struct ListNode
{
    void*     item;
    ListNode* next;
};

struct FactionRank
{
    uint64_t maleTitle;          // +0x00
    uint64_t femaleTitle;        // +0x08
    uint64_t insignia;           // +0x10
    uint64_t unk18;
};

struct VendorLocation
{
    uint64_t data[2];
};

class FactionFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class FactionFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class FactionReactions
{
public:
    virtual void Unk00();
    ListNode reactions;          // +0x38
    uint64_t unk48[2];
};

class TESFaction : public FactionFormPart, public FactionFullName, public FactionReactions
{
public:
    bool Load(TESFile* file);

    int32_t  data;               // +0x58
    uint32_t unk5c;
    uint64_t jailMarker;         // +0x60
    uint64_t waitMarker;         // +0x68
    uint64_t stolenGoods;        // +0x70
    uint64_t playerInventory;    // +0x78
    uint64_t crimeGroup;         // +0x80
    uint64_t jailOutfit;         // +0x88
    uint8_t  crimeValues[0x14];  // +0x90
    uint32_t unka4;
    uint8_t  vendorValues[0x0c]; // +0xa8
    uint32_t unkb4;
    void*    vendorLocation;     // +0xb8
    void*    vendorConditions;   // +0xc0
    uint64_t vendorList;         // +0xc8
    uint64_t vendorChest;        // +0xd0
    uint64_t unkd8;
    ListNode ranks;              // +0xe0
};

void    TESForm_LoadForm(TESFaction* form, TESFile* file);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadData(TESFaction* form, TESFile* file, void* buffer, uint32_t size);
void*   TESCondition_ctor(void* conditions);
void    TESCondition_LoadCompact(void* conditions, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    TESForm_LoadVMData(TESFaction* form, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void*   PackageLocation_ctor_PACK_LOC_FILE(void* location, VendorLocation* data);
void    TESFullName_LoadFullNameChunk(FactionFullName* fullName, TESFile* file);
void    BGSLocalizedString_LoadChunk(void* text, TESFile* file);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    TESTexture_SetTextureName(void* insignia, const char* text);
void    BGSLocalizedString_ctor(void* text);
void    TESTexture_ctor(void* insignia);
void    TESFile_GetChunkDataStructStream_GROUP_REACTION(TESFile* file, void* reaction);
void    TESForm_LoadSoundTagComponent(TESFaction* form, TESFile* file);

bool TESFaction::Load(TESFile* file)
{
    FactionRank* rank = 0;
    TESForm_LoadForm(this, file);
    do {
        switch (TESFile_GetTESChunk(file)) {
        case 'CNEV':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                vendorChest = value;
            }
            break;
        case 'AVRC':
            TESFile_GetChunkData_uint(file, crimeValues, 0x14);
            break;
        case 'ATAD':
            if (file->version < 9) {
                char value;
                TESForm_LoadData(this, file, &value, 1);
                data = value;
            } else {
                TESForm_LoadData(this, file, &data, 4);
            }
            break;
        case 'CTIC':
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* conditions = MemoryManager_Instance_cbuffer.Allocate(8, 0, false);
                if (conditions)
                    conditions = TESCondition_ctor(conditions);
                else
                    conditions = 0;
                vendorConditions = conditions;
                TESCondition_LoadCompact(conditions, file);
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(this, file);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_uint(file, text, file->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(file);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, file);
            }
            break;
        case 'DVLP':
            {
                VendorLocation location;
                memset(&location, 0, 0x10);
                TESFile_GetChunkData_uint(file, &location, 0x10);
                void* p = AllocateDefaultAlignedBytes(0x20);
                if (p)
                    p = PackageLocation_ctor_PACK_LOC_FILE(p, &location);
                else
                    p = 0;
                vendorLocation = p;
            }
            break;
        case 'DNEV':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                vendorList = value;
            }
            break;
        case 'LIAJ':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                jailMarker = value;
            }
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(static_cast<FactionFullName*>(this), file);
            break;
        case 'LOTS':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                stolenGoods = value;
            }
            break;
        case 'MANF':
            if (rank)
                BGSLocalizedString_LoadChunk(&rank->femaleTitle, file);
            break;
        case 'MANI':
            if (rank) {
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, file->chunkSize, 8);
                char* text = buffer.data;
                TESFile_GetChunkData_char(file, text);
                TESTexture_SetTextureName(&rank->insignia, text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
            }
            break;
        case 'MANM':
            if (rank)
                BGSLocalizedString_LoadChunk(&rank->maleTitle, file);
            break;
        case 'MANR':
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            rank = (FactionRank*)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
            if (rank) {
                BGSLocalizedString_ctor(&rank->maleTitle);
                BGSLocalizedString_ctor(&rank->femaleTitle);
                TESTexture_ctor(&rank->insignia);
                {
                    ListNode* tail = &ranks;
                    while (tail->next)
                        tail = tail->next;
                    if (tail->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                        if (node) {
                            node->item = rank;
                            node->next = 0;
                        } else {
                            node = 0;
                        }
                        tail->next = node;
                    } else {
                        tail->item = rank;
                    }
                }
            } else {
                rank = 0;
            }
            break;
        case 'MANX':
            {
                ContextSave context(0x62);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* reaction = MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                TESFile_GetChunkDataStructStream_GROUP_REACTION(file, reaction);
                if (reaction)
                    {
                    ListNode* tail = &reactions;
                    while (tail->next)
                        tail = tail->next;
                    if (tail->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        ListNode* node = (ListNode*)MemoryManager_Instance_cbuffer.Allocate(0x10, 0, false);
                        if (node) {
                            node->item = reaction;
                            node->next = 0;
                        } else {
                            node = 0;
                        }
                        tail->next = node;
                    } else {
                        tail->item = reaction;
                    }
                }
                context.Restore();
            }
            break;
        case 'NCLP':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                playerInventory = value;
            }
            break;
        case 'NRTP':
            LoadPattern(file);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case 'RGRC':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                crimeGroup = value;
            }
            break;
        case 'TIAW':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                waitMarker = value;
            }
            break;
        case 'TUOJ':
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                jailOutfit = value;
            }
            break;
        case 'VNEV':
            TESFile_GetChunkData_uint(file, vendorValues, 0x0c);
            break;
        }
    } while (TESFile_NextChunk(file));
    return true;
}
}   // namespace ns_TESFaction_Load

// @f4 0x1405a4f10
namespace ns_TESFaction_InitItemImpl {
// src: executable RTTI descriptors for TESForm, TESObjectREFR, BGSListForm, BGSOutfit.
class TESForm{public:virtual ~TESForm();unsigned p8,pc,flags,p14;void* GetFile(int);void SetInitialized(bool);bool IsDeleted()const{return (flags>>3)&1;}};
class BGSListForm:public TESForm{};class BGSOutfit:public TESForm{};
TESForm* TESForm_GetFormByNumericID(unsigned);void TESForm_AddCompileIndex(unsigned&,void*);
extern unsigned short iCrimeGoldMurder_uValue_str,iCrimeGoldAttack_uValue_str,iCrimeGoldTrespass_uValue_str,iCrimeGoldPickpocket_uValue_str,iCrimeGoldEscape_uValue_str;extern float fCrimeGoldSteal_uValue_str;
struct Object;struct Location{void PackageLocation_InitItem(Object*);};struct Condition{void TESCondition_InitItem(Object*);};
struct Object:TESForm{char fields18[0x40];unsigned factionFlags;TESObjectREFR* jail;TESObjectREFR* wait;TESObjectREFR* stolen;TESObjectREFR* inventory;BGSListForm* group;BGSOutfit* outfit;char arrest,attack;unsigned short murder,assault,trespass,pickpocket;float steal;unsigned short escape,pada2;char fieldsa4[0x14];Location* location;Condition* condition;BGSListForm* vendor;TESObjectREFR* merchant;bool DefaultCrime()const{return (factionFlags>>12)&1;}void TESFaction_InitItemImpl();};
void Object::TESFaction_InitItemImpl(){if(IsDeleted())return;unsigned id;
id=(unsigned)(size_t)jail;if(id){TESForm_AddCompileIndex(id,GetFile(-1));jail=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));}
id=(unsigned)(size_t)wait;if(id){TESForm_AddCompileIndex(id,GetFile(-1));wait=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));}
id=(unsigned)(size_t)stolen;if(id){TESForm_AddCompileIndex(id,GetFile(-1));stolen=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));}
id=(unsigned)(size_t)inventory;if(id){TESForm_AddCompileIndex(id,GetFile(-1));inventory=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));}
id=(unsigned)(size_t)group;if(id){TESForm_AddCompileIndex(id,GetFile(-1));group=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(id));}
if(outfit){id=(unsigned)(size_t)outfit;if(id){TESForm_AddCompileIndex(id,GetFile(-1));outfit=dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(id));}
}
if(DefaultCrime()){murder=iCrimeGoldMurder_uValue_str;assault=iCrimeGoldAttack_uValue_str;steal=fCrimeGoldSteal_uValue_str;trespass=iCrimeGoldTrespass_uValue_str;pickpocket=iCrimeGoldPickpocket_uValue_str;escape=iCrimeGoldEscape_uValue_str;}
if(location)location->PackageLocation_InitItem(this);if(condition)condition->TESCondition_InitItem(this);
if(vendor){id=(unsigned)(size_t)vendor;if(id){TESForm_AddCompileIndex(id,GetFile(-1));vendor=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(id));}}
if(merchant){id=(unsigned)(size_t)merchant;if(id){TESForm_AddCompileIndex(id,GetFile(-1));merchant=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(id));}}
SetInitialized(true);}
}   // namespace ns_TESFaction_InitItemImpl

// @f4 0x1405a5260
namespace ns_TESFaction_TryResetVendorContainer {
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" uint32_t iDaysToRespawnVendor_uValue_str;
extern "C" uint32_t Calendar_GetDaysPassed(void* self);
extern "C" bool TESObjectREFR_GetRefRespawns(void* self);

struct Cls {
    void* vtable;
    uint8_t unk08[0xc8];
    void* unk_d0;
    uint32_t unk_d8;
};

extern "C" bool TESFaction_TryResetVendorContainer(Cls* self)
{
    uint32_t eax = Calendar_GetDaysPassed(BSTSingletonSDMBase_pinstanceS_Calendar);
    uint32_t ecx = self->unk_d8;
    if (ecx != 0xFFFFFFFFU) {
        uint32_t edx = eax - ecx;
        if (edx < iDaysToRespawnVendor_uValue_str) {
            return false;
        }
    }
    self->unk_d8 = eax;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0xd])(self, 0x40000000U);
    void* rcx = self->unk_d0;
    if (rcx != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx);
        bool al = TESObjectREFR_GetRefRespawns(rcx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[0xb1])(self->unk_d0, !al);
    }
    return true;
}
}   // namespace ns_TESFaction_TryResetVendorContainer

// @f4 0x1405a5370
namespace ns_TESFaction_GetRankName {
enum SEX : uint32_t;

struct BGSLocalizedString { uint32_t id; uint32_t unk04; };
struct RANK_DATA
{
    BGSLocalizedString MaleRankTitle;
    BGSLocalizedString FemaleRankTitle;
    uint64_t unk10;
    uint64_t unk18;
};

class TESFaction
{
public:
    char const* GetRankName(SEX aiSex, RANK_DATA* apRankData) const;
};

extern "C" uint32_t BGSLocalizedString_QLength(const BGSLocalizedString* str);
extern "C" const char* BGSLocalizedString_QString(const BGSLocalizedString* str);
extern const char str_DUMMY[];

// src: PC_PDB_2019 0x1405a5370
char const* TESFaction::GetRankName(SEX aiSex, RANK_DATA* apRankData) const
{
    const char* pName = str_DUMMY;
    if (apRankData)
    {
        switch (aiSex)
        {
        case 1:
            if (BGSLocalizedString_QLength(&apRankData->FemaleRankTitle) != 0)
                return BGSLocalizedString_QString(&apRankData->FemaleRankTitle);
        case 0:
            if (BGSLocalizedString_QLength(&apRankData->MaleRankTitle) != 0)
                return BGSLocalizedString_QString(&apRankData->MaleRankTitle);
        }
        return pName;
    }
    return str_DUMMY;
}
}   // namespace ns_TESFaction_GetRankName

// @f4 0x1405a53f0
namespace ns_TESFaction_GetRankInsignia {
struct NamedString {
    void* data;  // 00

    uint32_t BSFixedString_QLength() const;
    const char* BSFixedString_QString() const;
};

struct NamedEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NamedString name;  // 18
};

template <class T>
struct SimpleListNode {
    T* item;               // 00
    SimpleListNode* next;  // 08

    bool IsEmpty() const { return !next && !item; }
};

// Only the entry list at +0xE0 is used here.
struct EntryOwner {
    const char* TESFaction_GetRankInsignia(uint32_t index);
};

// Returns the name of the entry at the given index in the entry list, or null when it has none.
const char* EntryOwner::TESFaction_GetRankInsignia(uint32_t index)
{
    uint32_t i = 0;
    NamedEntry* found = 0;
    SimpleListNode<NamedEntry>* entries =
        reinterpret_cast<SimpleListNode<NamedEntry>*>(reinterpret_cast<uint8_t*>(this) + 0xE0);
    for (SimpleListNode<NamedEntry>* node = entries; node; node = node->next) {
        if (node->IsEmpty())
            break;
        if (found)
            break;
        if (i == index)
            found = node->item;
        ++i;
    }
    if (found && found->name.BSFixedString_QLength())
        return found->name.BSFixedString_QString();
    return 0;
}
}   // namespace ns_TESFaction_GetRankInsignia

// @f4 0x1405a5470
namespace ns_TESFaction_SetRankInsignia {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

struct RANK_DATA
{
    char pad00[0x18];
    BSFixedString insignia;     // 0x18
};

class TESFaction
{
public:
    void SetRankInsignia(int aiRank, const char* apImageFile);

    char pad00[0xe0];
    BSSimpleList<RANK_DATA*> m_rankDataList;    // 0xe0
};

// src: PC_PDB_2019 0x1405a5470
void TESFaction::SetRankInsignia(int aiRank, const char* apImageFile)
{
    int i = 0;
    RANK_DATA* pRank = 0;
    const BSSimpleList<RANK_DATA*>* node = &m_rankDataList;
    while (node)
    {
        const BSSimpleList<RANK_DATA*>* next = node->m_pkNext;
        if (!next && !node->m_item)
            break;
        if (pRank)
            break;
        if (i == aiRank)
            pRank = node->m_item;
        i++;
        node = next;
    }
    if (pRank)
    {
        ScopedMemoryContext scope(0x62);
        pRank->insignia = apImageFile;
    }
}
}   // namespace ns_TESFaction_SetRankInsignia

// @f4 0x1405a55c0
namespace ns_TESFaction_SetPCAnEnemy {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0x50];
	unsigned int u58;
	char pad5c[0xa0];
	float ffc;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned __int64 pPlayer_2;
float Calendar_GetDaysPassedExact(unsigned __int64);
void ProcessLists_RemoveCrimeFactionCrime(unsigned __int64, Object*);
void Actor_ClearCachedFactionFightReaction_bool(unsigned __int64, unsigned char);

void TESFaction_SetPCAnEnemy(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg1)
	{
	apThis->u58 = apThis->u58 | 8;
	}
	else
	{
	apThis->u58 = apThis->u58 & 0xfffffff7;
	}
	apThis->V13(2);
	if ((unsigned char)((unsigned char)auiArg1))
	{
	float r1 = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
	apThis->ffc = r1 * 24.0f;
	apThis->V13(0x80000000);
	}
	else
	{
	if ((unsigned char)((unsigned char)auiArg2))
	{
	ProcessLists_RemoveCrimeFactionCrime(BSTSingletonSDMBase_pinstanceS_ProcessLists, apThis);
	}
	}
	Actor_ClearCachedFactionFightReaction_bool(pPlayer_2, 1);
}
}   // namespace ns_TESFaction_SetPCAnEnemy

// @f4 0x1405a5690
namespace ns_TESFaction_GetIgnoringCrimeType {
namespace PackageNS
{
enum CRIME_TYPE { kSteal, kPickpocket, kTrespass, kAttack, kMurder };
}

class TESFaction
{
public:
    bool GetIgnoringCrimeType(PackageNS::CRIME_TYPE type) const;
private:
    uint32_t GetFactionFlags() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x58);
    }
};

// src: PC_PDB_2019 0x1405a5690
bool TESFaction::GetIgnoringCrimeType(PackageNS::CRIME_TYPE type) const
{
    using namespace PackageNS;
    bool ignored = false;
    switch (type) {
    case kSteal: ignored = (GetFactionFlags() & (1u << 9)) != 0; break;
    case kPickpocket: ignored = (GetFactionFlags() & (1u << 13)) != 0; break;
    case kTrespass: ignored = (GetFactionFlags() & (1u << 10)) != 0; break;
    case kAttack: ignored = (GetFactionFlags() & (1u << 8)) != 0; break;
    case kMurder: ignored = (GetFactionFlags() & (1u << 7)) != 0; break;
    }
    return ignored;
}
}   // namespace ns_TESFaction_GetIgnoringCrimeType

// @f4 0x1405a56e0
namespace ns_TESFaction_IsFactionInCrimeGroup {
// The object reached through the owner's +0x80 slot.  src: reasoned name
struct SubObject {
    char pad00[0x10];
};

// The owner holding the sub-object pointer.  src: reasoned name
struct Owner {
    char pad00[0x80];
    SubObject* object;    // +0x80
};

extern "C" int32_t BGSListForm_GetItemIndex(SubObject* object);

// Tells whether the owner's object accepts the current request.  src: reasoned name
bool TESFaction_IsFactionInCrimeGroup(Owner* self)
{
    SubObject* object = self->object;
    if (object != NULL && BGSListForm_GetItemIndex(object) >= 0)
        return true;

    return false;
}
}   // namespace ns_TESFaction_IsFactionInCrimeGroup

// @f4 0x1405a5710
namespace ns_TESFaction_AddMinorCrime {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xec];
	unsigned int uf4;
};

void TESFaction_AddMinorCrime(Object* apThis, unsigned int auiArg1)
{
	apThis->uf4 = apThis->uf4 + (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace ns_TESFaction_AddMinorCrime

// @f4 0x1405a5730
namespace ns_TESFaction_SetMinorCrime {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xec];
	unsigned int uf4;
};

void TESFaction_SetMinorCrime(Object* apThis, unsigned int auiArg1)
{
	apThis->uf4 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace ns_TESFaction_SetMinorCrime

// @f4 0x1405a5750
namespace ns_TESFaction_AddMajorCrime {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xe8];
	unsigned int uf0;
};

void TESFaction_AddMajorCrime(Object* apThis, unsigned int auiArg1)
{
	apThis->uf0 = apThis->uf0 + (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace ns_TESFaction_AddMajorCrime

// @f4 0x1405a5770
namespace ns_TESFaction_SetMajorCrime {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
	char pad08[0xe8];
	unsigned int uf0;
};

void TESFaction_SetMajorCrime(Object* apThis, unsigned int auiArg1)
{
	apThis->uf0 = (unsigned int)auiArg1;
	apThis->V13(0x80000000);
}
}   // namespace ns_TESFaction_SetMajorCrime

// @f4 0x1405a5940
namespace ns_TESFaction_SetFactionReaction {
extern "C" {
    void TESReactionForm_SetReaction(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void TESFaction_SetFactionReaction(TargetObject* self) {
    TESReactionForm_SetReaction((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace ns_TESFaction_SetFactionReaction

// @f4 0x1405a5970
namespace ns_TESFaction_GetFactionReaction {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void TESReactionForm_GetReaction(void*);

void TESFaction_GetFactionReaction(Object* apArg1)
{
    TESReactionForm_GetReaction(&apArg1->m30);
}
}   // namespace ns_TESFaction_GetFactionReaction

// @f4 0x1405a5980
namespace ns_TESFaction_ModFactionReaction {
extern "C" {
    void TESReactionForm_ModReaction(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void TESFaction_ModFactionReaction(TargetObject* self) {
    TESReactionForm_ModReaction((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace ns_TESFaction_ModFactionReaction

// @f4 0x1405a59b0
namespace ns_TESFaction_SetFactionFightReaction {
extern "C" {
    void TESReactionForm_SetFightReaction(void* param);
}

struct TargetObject {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
};

void TESFaction_SetFactionFightReaction(TargetObject* self) {
    TESReactionForm_SetFightReaction((uint8_t*)self + 0x30);

    void* vtable = self->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TargetObject*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(self, arg_edx);
}
}   // namespace ns_TESFaction_SetFactionFightReaction

// @f4 0x1405a59f0
namespace ns_TESFaction_SaveGame {
class TESFaction;

// A save-game buffer: its bytes at +0x08, capacity at +0x10, used size at +0x14 and change flags at +0x1B.
struct FactionSaveBuffer {
    void* unk00;        // 00
    uint8_t* data;      // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void TESForm_SaveGame(TESFaction* faction, FactionSaveBuffer* buffer);  // saves the form part
void TESReactionForm_SaveGame(void* reactions, FactionSaveBuffer* buffer);      // saves the reactions
void AITimeStamp_SaveGame(void* crimeData, FactionSaveBuffer* buffer);      // saves the crime gold
void BGSSaveGameBuffer_ExpandBuffer(FactionSaveBuffer* buffer, uint32_t size);        // grows the buffer

// The buffer's change flags (+0x1B).
inline uint32_t FactionChangeFlags(const FactionSaveBuffer* buffer)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(buffer) + 0x1B);
}

// Whether a change flag bit is set.
inline bool FactionChanged(const FactionSaveBuffer* buffer, uint32_t bit)
{
    return (FactionChangeFlags(buffer) >> bit) & 1;
}

// Appends a value to a save buffer.
template <class T>
inline void FactionSaveWrite(FactionSaveBuffer* buffer, T value)
{
    const uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI .?AVTESFaction@@, virtual function slot 17 (the form's save-game slot); the real name is not known yet.
// Saves the faction's changed state: the form and its reactions, then, by change flag, its flags (bit 1), its crime
// values and gold (bit 31) and its other value (bit 30).
void TESFaction_SaveGame(TESFaction* faction, FactionSaveBuffer* buffer)
{
    char* self = reinterpret_cast<char*>(faction);
    TESForm_SaveGame(faction, buffer);
    TESReactionForm_SaveGame(self + 0x30, buffer);
    if (FactionChanged(buffer, 1)) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0x58));
    }
    if (FactionChangeFlags(buffer) & 0x80000000) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xF0));
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xF4));
        AITimeStamp_SaveGame(self + 0xF8, buffer);
        FactionSaveWrite(buffer, *reinterpret_cast<float*>(self + 0xFC));
    }
    if (FactionChanged(buffer, 30)) {
        FactionSaveWrite(buffer, *reinterpret_cast<uint32_t*>(self + 0xD8));
    }
}
}   // namespace ns_TESFaction_SaveGame

// @f4 0x1405a5b40
namespace ns_TESFaction_LoadGame {
struct Object;
struct Arg1;

struct Member30_Object
{
	char data[0x28];
};

struct Member58_Object
{
	char data[0x80];
};

struct Memberd8_Object
{
	char data[0x18];
};

struct Memberf0_Object
{
	char data[0x4];
};

struct Memberf4_Object
{
	char data[0x4];
};

struct Memberf8_Object
{
	char data[0x4];
};

struct Memberfc_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	Member30_Object k30;
	Member58_Object k58;
	Memberd8_Object kd8;
	Memberf0_Object kf0;
	Memberf4_Object kf4;
	Memberf8_Object kf8;
	Memberfc_Object kfc;
};

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
};

void TESForm_LoadGame();
void TESReactionForm_LoadGame(void*, Arg1*);
void BGSLoadGameBuffer_LoadDataEndian(Arg1*, void*, unsigned int, unsigned int);
void AITimeStamp_LoadGame(void*, Arg1*);

void TESFaction_LoadGame(Object* apThis, Arg1* apArg1)
{
	TESForm_LoadGame();
	TESReactionForm_LoadGame(&apThis->k30, apArg1);
	if (((unsigned char)(apArg1->u40 >> 1) & 1))
	{
	BGSLoadGameBuffer_LoadDataEndian(apArg1, &apThis->k58, 4, 4);
	}
	if ((apArg1->u40 & 0x80000000))
	{
	BGSLoadGameBuffer_LoadDataEndian(apArg1, &apThis->kf0, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apArg1, &apThis->kf4, 4, 4);
	AITimeStamp_LoadGame(&apThis->kf8, apArg1);
	BGSLoadGameBuffer_LoadDataEndian(apArg1, &apThis->kfc, 4, 4);
	}
	if (((unsigned char)(apArg1->u40 >> 0x1e) & 1))
	{
	BGSLoadGameBuffer_LoadDataEndian(apArg1, &apThis->kd8, 4, 4);
	}
}
}   // namespace ns_TESFaction_LoadGame

// @f4 0x1405a5c20
namespace ns_TESFaction_Revert {
// src: PC_PDB_2019 0x1405a5c20

class BGSLoadFormBuffer;

class TESForm
{
public:
    virtual void Unused(); // stand-in for the first vtable slot

    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

// TESForm::Revert: the base implementation this override chains to.
void TESForm_Revert(TESForm* pThis, BGSLoadFormBuffer* apLoadGameBuffer);

// The -FLT_MAX constant the original reads from the image's constant pool.
extern const float real_ff7fffff;

// The load buffer a form is reverted from. Only the flag word this function
// reads is modelled.
class BGSLoadFormBuffer
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint32_t unk40; // +0x40
    uint32_t unk44; // +0x44, bit 30 and bit 31 are read
};

class TESFullName
{
public:
    uint64_t m_unk00; // +0x00
    uint64_t m_unk08; // +0x08
};

class TESReactionForm
{
public:
    uint64_t m_unk00; // +0x00
    uint64_t m_unk08; // +0x08
    uint64_t m_unk10; // +0x10
    uint64_t m_unk18; // +0x18
};

class FACTION_CRIME_DATA
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t unk38; // +0x38
    uint64_t unk40; // +0x40
};

class FACTION_VENDOR_DATA
{
public:
    uint64_t unk00; // +0x00
    uint64_t unk08; // +0x08
    uint64_t unk10; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    int32_t unk30;  // +0x30
    int32_t unk34;  // +0x34
};

// An AI timestamp: a float wrapped in a value type.
class AITimeStamp
{
public:
    AITimeStamp() : fTime(0.0f) {}
    AITimeStamp(float afTime) : fTime(afTime) {}

    float fTime; // +0x00
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    void* pCrimeGoldMap;            // +0x50
    uint64_t data;                  // +0x58
    FACTION_CRIME_DATA CrimeData;   // +0x60
    FACTION_VENDOR_DATA VendorData; // +0xA8
    uint64_t m_rankDataListFirst;   // +0xE0
    uint64_t m_rankDataListLast;    // +0xE8
    int32_t iMajorCrime;            // +0xF0
    int32_t iMinorCrime;            // +0xF4
    AITimeStamp fResistArrestTimeStamp; // +0xF8
    float fPCEnemyFlagTimeStamp;    // +0xFC

    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
};

void TESFaction::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_Revert(this, apLoadGameBuffer);

    if (apLoadGameBuffer->unk44 & 0x80000000u)
    {
        AITimeStamp fResist(real_ff7fffff);
        fPCEnemyFlagTimeStamp = FLT_MAX;
        iMajorCrime = 0;
        iMinorCrime = 0;
        fResistArrestTimeStamp = fResist;
    }

    bool bResetVendorData = (apLoadGameBuffer->unk44 >> 30) & 1;
    if (bResetVendorData)
    {
        VendorData.unk30 = -1;
    }
}
}   // namespace ns_TESFaction_Revert

// @f4 0x1405a5c90
namespace ns_TESFaction_SetCrimeGoldValue {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

extern uint8_t BSTScatterTableKernel_deadbeef_TESNPC[];     // the shared end-of-chain sentinel of scatter tables

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    BSTScatterTableBase()
        : m_capacity(0), m_freeCount(0), m_freeIndex(0), m_sentinel((Entry*)BSTScatterTableKernel_deadbeef_TESNPC), m_entries(0)
    {
    }

protected:
    ~BSTScatterTableBase();

public:

    // Number of entries in use.  src: reasoned name
    uint32_t size() const { return m_capacity - m_freeCount; }

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == this->m_sentinel) {
                            if (prev)
                                prev->next = this->m_sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != this->m_sentinel);
            }
        }
    }
};

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;     // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;          // its initialization state (2 = ready)

// src: PC_PDB_2019
class MemoryManager
{
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

    // The singleton, created on first use.  src: reasoned name
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

class TESNPC;

typedef BSTScatterTableTraits<const TESNPC*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const TESNPC*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESNPC*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    CrimeGoldTraits;

// src: PC_PDB_2019 (BSTHashMap<const TESNPC*, uint32_t, BSTDefaultScatterTable>; layout from the code)
struct CrimeGoldHashMap
{
    static void* operator new(size_t auiSize) { return MemoryManager::GetSingleton().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    uint8_t pad00[0x08];
    BSTScatterTable<CrimeGoldTraits> m_table;       // 08
};

// src: PC_PDB_2019
class TESFaction
{
public:
    void SetCrimeGoldValue(TESNPC* apNPC, uint32_t aiValue);

    uint8_t pad00[0x50];
    CrimeGoldHashMap* pCrimeGoldMap;                // 50
};

// src: PC_PDB_2019 0x1405a5c90
void TESFaction::SetCrimeGoldValue(TESNPC* apNPC, uint32_t aiValue)
{
    if (apNPC) {
        if (!aiValue && pCrimeGoldMap) {
            pCrimeGoldMap->m_table.Remove(apNPC);
            if (pCrimeGoldMap->m_table.size() < 1) {
                delete pCrimeGoldMap;
                pCrimeGoldMap = 0;
            }
        } else {
            if (!pCrimeGoldMap) {
                pCrimeGoldMap = new CrimeGoldHashMap;
            }
            pCrimeGoldMap->m_table.SetAt(apNPC, aiValue);
        }
    }
}
}   // namespace ns_TESFaction_SetCrimeGoldValue

// @f4 0x1405a5eb0
namespace ns_TESFaction_ModCrimeGoldValue {
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// One entry of the count map (24 bytes): its key, count and chain link.
struct A5EB0Entry {
    const void* key;       // 00
    uint32_t count;        // 08
    char unk0C[0x04];      // 0C
    A5EB0Entry* next;      // 10
};

extern void* BSTScatterTableKernel_deadbeef_TESNPC;  // the shared empty-chain sentinel

// A map of keys to counts (0x30 bytes).
struct A5EB0Map {
    char unk00[0x0C];          // 00
    uint32_t capacity;         // 0C
    uint32_t freeCount;        // 10
    uint32_t goodCount;        // 14
    A5EB0Entry* sentinel;      // 18
    char unk20[0x08];          // 20
    A5EB0Entry* entries;       // 28

    A5EB0Map() : capacity(0), freeCount(0), goodCount(0), sentinel(reinterpret_cast<A5EB0Entry*>(&BSTScatterTableKernel_deadbeef_TESNPC)), entries(NULL) {}
};

// The owner of the count map (made on first use, at +0x50).
struct A5EB0Owner {
    char unk00[0x50];          // 00
    A5EB0Map* counts;          // 50
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);   // hashes a key
void TESFaction_SetCrimeGoldValue(A5EB0Owner* owner, const void* key, uint32_t count);  // sets a key's count

// The entry filed under a key, or NULL.
__forceinline A5EB0Entry* A5EB0Find(A5EB0Map* map, const void* key)
{
    A5EB0Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    A5EB0Entry* entries = map->entries;
    if (entries) {
        A5EB0Entry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return found;
}

// src: reasoned name (changes a key's count; the real name is not known yet).
// Makes the count map on first use, then sets the key's count to its current count plus the change (never below 0).
void TESFaction_ModCrimeGoldValue(A5EB0Owner* owner, const void* key, int32_t change)
{
    if (!key) {
        return;
    }
    if (!owner->counts) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(A5EB0Map), 0, false);
        owner->counts = memory ? new (memory) A5EB0Map : NULL;
    }
    A5EB0Map* map = owner->counts;
    uint32_t count = 0;
    A5EB0Entry* entry = A5EB0Find(map, key);
    if (entry) {
        count = entry->count;
    }
    if (change < 0 && count < static_cast<uint32_t>(-change)) {
        count = 0;
    } else {
        count += change;
    }
    TESFaction_SetCrimeGoldValue(owner, key, count);
}
}   // namespace ns_TESFaction_ModCrimeGoldValue

// @f4 0x1405a5fe0
namespace ns_TESFaction_GetCrimeGoldValue {
// src: RTTI (class key)
class TESNPC;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the actor-base-to-crime-gold hash table.  src: reasoned (key, value, next: 24 bytes)
struct CrimeGoldEntry {
    const TESNPC* key;
    uint32_t value;
    CrimeGoldEntry* next;
};

// A hash table from actor base to crime gold.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct CrimeGoldMap {
    CrimeGoldEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        CrimeGoldEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    CrimeGoldEntry* sentinel;
    uint64_t pad20;
    CrimeGoldEntry* entries;
};

// A faction.  src: RTTI
class TESFaction {
public:
    uint32_t GetCrimeGoldValue(TESNPC* npc) const;

    uint8_t pad000[0x50];
    CrimeGoldMap* crimeGold;  // src: reasoned (the table pointer at +0x50)
};

// The crime gold this faction holds against an actor base, or 0.  src: modding community (Buffout 4 PDB)
uint32_t TESFaction::GetCrimeGoldValue(TESNPC* npc) const
{
    uint32_t result = 0;
    if (npc) {
        CrimeGoldMap* map = crimeGold;
        if (map) {
            CrimeGoldEntry* entry = map->Find(npc);
            if (entry) {
                result = entry->value;
            }
        }
    }
    return result;
}
}   // namespace ns_TESFaction_GetCrimeGoldValue

// @f4 0x1405a6080
namespace ns_TESFaction_SetUpResistArrestTimeStamp {
extern float AITimer_fTimer;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void ProcessLists_AlertGuardsToPlayerResistingArrest(void* manager, void* object);

struct ObjectWithVtable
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
    virtual void unk68(uint32_t flags);

    uint8_t unk08_pad[0xF8 - sizeof(void*)];
    uint32_t valueBits;
};

void TESFaction_SetUpResistArrestTimeStamp(ObjectWithVtable* self)
{
    float value = AITimer_fTimer;
    uint32_t bits = *(uint32_t*)&value;
    self->valueBits = bits;
    ProcessLists_AlertGuardsToPlayerResistingArrest(BSTSingletonSDMBase_pinstanceS_ProcessLists, self);
    self->unk68(0x80000000);
}
}   // namespace ns_TESFaction_SetUpResistArrestTimeStamp

// @f4 0x1405a60d0
namespace ns_TESFaction_RemoveResistArrestTimeStamp {
extern float real_ff7fffff; // the default value

// A float kept as a one-member struct.
struct TESFaction_RemoveResistArrestTimeStamp_Value
{
    float value;
};

// Reasoned: resets the value at 0xf8 to the default.
struct TESFaction_RemoveResistArrestTimeStamp_Object
{
    void TESFaction_RemoveResistArrestTimeStamp();

    uint8_t             unk00[0xf8];
    TESFaction_RemoveResistArrestTimeStamp_Value value; // 0xf8
};

void TESFaction_RemoveResistArrestTimeStamp_Object::TESFaction_RemoveResistArrestTimeStamp()
{
    TESFaction_RemoveResistArrestTimeStamp_Value v = { real_ff7fffff };
    value = v;
}
}   // namespace ns_TESFaction_RemoveResistArrestTimeStamp

// @f4 0x1405a6160
namespace ns_TESFaction_CheckFactionReactions {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A form.  src: RTTI
class TESForm;

// Checks the reactions of one faction (a function of an unnamed namespace); 0 stops the walk.  src: modding community
// (Buffout 4 PDB)
int32_t FactionReactionsFunctor_TESForm(TESForm* faction);

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct TESDataHandler {
    uint8_t pad000[0x1b8];  // src: reasoned (the factions start at +0x1b8)
    PointerArray<TESForm> factions;
};

// The data handler.  src: reasoned
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// A faction.  src: RTTI
class TESFaction {
public:
    // TESFaction::CheckFactionReactions  // src: modding community (Buffout 4 PDB)
    static void CheckFactionReactions();
};

// Checks the reactions of every faction, until one check fails.
void TESFaction::CheckFactionReactions()
{
    for (TESForm* faction : BSTSingletonSDMBase_pinstanceS_TESDataHandler->factions) {
        if (faction && !FactionReactionsFunctor_TESForm(faction)) {
            break;
        }
    }
}
}   // namespace ns_TESFaction_CheckFactionReactions

// @f4 0x1405a61c0
namespace ns_TESFaction_SetFlag {
// Reasoned: sets or clears flags (0x58) and notifies (virtual at 0x68, with 2).
class TESFaction_SetFlag_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();    virtual void Notify(int32_t what); // 0x68

    void TESFaction_SetFlag(uint32_t mask, bool set);

    uint8_t  unk08[0x50];
    uint32_t flags; // 0x58
};

void TESFaction_SetFlag_Object::TESFaction_SetFlag(uint32_t mask, bool set)
{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
    Notify(2);
}
}   // namespace ns_TESFaction_SetFlag

// @f4 0x1405a61f0
namespace ns_TESFaction_ClearRankDataList {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BSStringT
{
    void BSFixedStringCS_dtor(); // destructor

    uint64_t data;
};

struct Member
{
    void TESTexture_dtor(); // destructor

    uint64_t data;
};

// One queued request.
struct Request
{
    BSStringT name;   // 0x00
    BSStringT text;   // 0x08
    Member    member; // 0x10
};

// A link of the pending list.
struct Node
{
    void BSSimpleList_RANK_DATA_RemoveAll(uint64_t unk2, uint64_t unk3); // destructor

    Request* request; // 0x00
    Node*    next;    // 0x08
};

struct Queue
{
    void TESFaction_ClearRankDataList();

    uint8_t            unk00[0xE0];
    Request* current; // 0xE0
    Node*    pending; // 0xE8
};

// Deletes the current request and every pending one.
void Queue::TESFaction_ClearRankDataList()
{
    while (pending || current)
    {
        Request* request = current;
        if (request)
        {
            request->member.TESTexture_dtor();
            request->text.BSFixedStringCS_dtor();
            request->name.BSFixedStringCS_dtor();
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), request, false);
        }
        Node* node = pending;
        if (node)
        {
            pending = node->next;
            current = node->request;
            node->next = NULL;
            node->BSSimpleList_RANK_DATA_RemoveAll(0, 0);
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), node, false);
        }
        else
        {
            current = NULL;
        }
    }
}
}   // namespace ns_TESFaction_ClearRankDataList

// @f4 0x1405a6300
namespace ns_TESFaction_RemoveRankData {
struct RANK_DATA;
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager instance buffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

void MemoryManager_UpdateInitState(char* pBuffer, unsigned int* pFence);   // MemoryManager::UpdateInitState

// BSSimpleList<RANK_DATA*>::Remove. noalias is what lets the later call stay a tail jmp
// although the address of apRemove is passed here.
__declspec(noalias) void BSSimpleList_RANK_DATA_Remove(BSSimpleList<RANK_DATA*>* apList, RANK_DATA* const* apItem, void (*apCallback)(BSSimpleList<RANK_DATA*>*, void*), void* apContext);
// BSSimpleList<RANK_DATA*>::RemoveAll
void BSSimpleList_RANK_DATA_RemoveAll(BSSimpleList<RANK_DATA*>* apList, void (*apCallback)(BSSimpleList<RANK_DATA*>*, void*));

// src: PC_PDB_2019 (TESFaction layout: bases and the members before m_rankDataList by name and offset)
class TESFaction {
public:
    __int64 TESForm_unk00[4];
    __int64 TESFullName_unk20[2];
    __int64 TESReactionForm_unk30[4];
    void* pCrimeGoldMap;            // 0x50
    __int64 data[1];                // 0x58 FACTION_DATA
    __int64 CrimeData[9];           // 0x60 FACTION_CRIME_DATA
    __int64 VendorData[7];          // 0xa8 FACTION_VENDOR_DATA
    BSSimpleList<RANK_DATA*> m_rankDataList;   // 0xe0

protected:
    void RemoveRankData(RANK_DATA* apRemove);
};

static __forceinline void FreeNode(BSSimpleList<RANK_DATA*>* pNext)
{
    BSSimpleList_RANK_DATA_RemoveAll(pNext, 0);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(pNext, false);
}

// src: PC_PDB_2019 0x1405a6300
void TESFaction::RemoveRankData(RANK_DATA* apRemove)
{
    BSSimpleList<RANK_DATA*>* pPrev = 0;
    BSSimpleList<RANK_DATA*>* pNode = &m_rankDataList;
    while (pNode) {
        if (!pNode->m_pkNext && !pNode->m_item)
            return;
        if (pNode->m_item == apRemove)
            break;
        pPrev = pNode;
        pNode = pNode->m_pkNext;
    }
    if (!pNode)
        return;
    if (pPrev) {
        BSSimpleList_RANK_DATA_Remove(pPrev, &apRemove, 0, 0);
        return;
    }
    BSSimpleList<RANK_DATA*>* pNext = pNode->m_pkNext;
    if (pNext) {
        pNode->m_pkNext = pNext->m_pkNext;
        pNode->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        FreeNode(pNext);
    } else {
        pNode->m_item = 0;
    }
}
}   // namespace ns_TESFaction_RemoveRankData

// @f4 0x1405a6430
namespace ns_TESFaction_AddRankDataAtIndex {
struct RANK_DATA;
void BSSimpleList_RANK_DATA_AddTail(BSSimpleList<RANK_DATA*>* list, RANK_DATA* const* item, void* allocFn, void* arg);

struct TESFullNameData { void* vtbl; void* fullName; };
struct TESReactionData { void* vtbl; void* groupList; void* reactions; void* extra; };
struct FactionFlags { uint64_t flags; };
struct FactionCrime { uint64_t crimeFields[9]; };
struct FactionVendor { uint64_t vendorFields[7]; };

class TESFaction : public TESForm {
protected:
    void AddRankDataAtIndex(int aiRank, RANK_DATA* apData);

public:
    TESFullNameData fullNameData;
    TESReactionData reactionData;
    void* pCrimeGoldMap;
    FactionFlags data;
    FactionCrime CrimeData;
    FactionVendor VendorData;
    BSSimpleList<RANK_DATA*> m_rankDataList;
};

__forceinline BSSimpleList<RANK_DATA*>* ConstructNode(BSSimpleList<RANK_DATA*>* mem, RANK_DATA* item)
{
    mem->m_item = item;
    mem->m_pkNext = 0;
    return mem;
}

__forceinline void AddHeadItem(BSSimpleList<RANK_DATA*>* list, RANK_DATA* item)
{
    if (!list->m_item)
    {
        list->m_item = item;
        return;
    }
    void* mem = MemoryManager::Instance().Allocate(sizeof(BSSimpleList<RANK_DATA*>), 0, false);
    BSSimpleList<RANK_DATA*>* node = mem ? ConstructNode(static_cast<BSSimpleList<RANK_DATA*>*>(mem), list->m_item) : 0;
    node->m_pkNext = list->m_pkNext;
    list->m_pkNext = node;
    list->m_item = item;
}

// src: PC_PDB_2019 0x1405a6430
void TESFaction::AddRankDataAtIndex(int aiRank, RANK_DATA* apData)
{
    if (!apData)
        return;
    BSSimpleList<RANK_DATA*>* head = &m_rankDataList;
    int index = 0;
    BSSimpleList<RANK_DATA*>* last = 0;
    for (BSSimpleList<RANK_DATA*>* node = head; node; node = node->m_pkNext)
    {
        if (!node->m_pkNext && !node->m_item)
            break;
        if (index == aiRank)
        {
            AddHeadItem(node, apData);
            return;
        }
        ++index;
        last = node;
    }
    if (!last)
    {
        AddHeadItem(head, apData);
        return;
    }
    BSSimpleList_RANK_DATA_AddTail(last, &apData, 0, 0);
}
}   // namespace ns_TESFaction_AddRankDataAtIndex

// @f4 0x1405a65c0
namespace ns_FactionReactionsFunctor {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: modding community (FormType 0x0E = FACT)
enum FormType
{
    FORM_TYPE_FACTION = 0x0E
};

// src: PC_PDB_2019 (TESForm, reduced; vtable slot 13 = AddChange)
class TESForm
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t auiChangeFlags);   // 13

    void* SourceFiles;               // 08
    unsigned int iFormFlags;         // 10
    unsigned int iFormID;            // 14
    unsigned short sInGameFormFlags; // 18
    unsigned char cFormType;         // 1a
};

// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
};

// src: PC_PDB_2019 (GROUP_REACTION)
struct GROUP_REACTION
{
    TESForm* pForm;          // 00
    int iReaction;           // 08
    int iFightReaction;      // 0c
};

// src: PC_PDB_2019 (TESFullName component)
class TESFullName
{
public:
    virtual ~TESFullName();

    void* sFullName;   // 08
};

// src: PC_PDB_2019 (TESReactionForm component)
class TESReactionForm
{
public:
    virtual ~TESReactionForm();

    FIGHT_REACTION GetFactionCombatRelation(TESForm* apForm);
    void SetFightReaction(TESForm* apForm, int aiFightReaction);

    BSSimpleList<GROUP_REACTION*> ReactionList;   // 08
};

// src: PC_PDB_2019 (TESFaction, reduced)
class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
};

namespace
{
    // src: PC_PDB_2019 0x1405a65c0
    // Every faction this one counts as an ally or friend gets at least a friendly reaction back.
    BSContainer::ForEachResult FactionReactionsFunctor(TESForm* apForm)
    {
        TESFaction* pFaction = static_cast<TESFaction*>(apForm);
        if (pFaction)
        {
            BSSimpleList<GROUP_REACTION*>& list = pFaction->ReactionList;
            if (list.m_pkNext || list.m_item)
            {
                for (BSSimpleList<GROUP_REACTION*>* pNode = &list; pNode; pNode = pNode->m_pkNext)
                {
                    GROUP_REACTION* pReaction = pNode->m_item;
                    if (!pReaction)
                        continue;
                    TESFaction* pOther = static_cast<TESFaction*>(pReaction->pForm);
                    if (pOther && pOther->cFormType == FORM_TYPE_FACTION
                        && (pReaction->iFightReaction == FIGHT_REACTION_ALLY || pReaction->iFightReaction == FIGHT_REACTION_FRIEND))
                    {
                        FIGHT_REACTION eBack = pOther->GetFactionCombatRelation(pFaction);
                        if (eBack != FIGHT_REACTION_ALLY && eBack != FIGHT_REACTION_FRIEND)
                        {
                            pOther->SetFightReaction(pFaction, FIGHT_REACTION_FRIEND);
                            pOther->AddChange(4);
                        }
                    }
                }
            }
        }
        return BSContainer::kContinue;
    }
}
}   // namespace ns_FactionReactionsFunctor

// @f4 0x1405a66a0
namespace ns_TESFaction_lambda_85e97dfd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFaction_lambda_85e97dfd_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_85e97dfd_operator_call

// @f4 0x1405a6720
namespace ns_TESFaction_lambda_5650a377_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESFaction_lambda_5650a377_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_5650a377_operator_call

// @f4 0x1405a67b0
namespace ns_TESFaction_lambda_6ab562b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESFaction_lambda_6ab562b1_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESFaction_lambda_6ab562b1_operator_call

// @f4 0x1405a67d0
namespace ns_TESFaction_lambda_6ab562b1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESFaction_lambda_6ab562b1_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESFaction_lambda_6ab562b1_helper_func_cdecl

// @f4 0x1405a6820
namespace ns_TESFaction_lambda_b10d39e0_operator_call {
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

bool TESFaction_lambda_b10d39e0_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESFaction_lambda_b10d39e0_operator_call

// @f4 0x1405a6870
namespace ns_TESFaction_lambda_b10d39e0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFaction_lambda_b10d39e0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESFaction_lambda_b10d39e0_helper_func_cdecl

// @f4 0x1405a68d0
namespace ns_BSCRC32_CRC_TESNPC_TESFaction {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESNPC_TESFaction: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESNPC_TESFaction(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESNPC_TESFaction

// @f4 0x1405a68f0
namespace ns_BSCRC32_CRC_TESNPC_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESNPC_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_TESNPC_BSIntToType

// @f4 0x1405a6910
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor

// @f4 0x1405a69e0
namespace ns_TESReactionForm_ForEachReaction_ReactionsFunctor {
struct ListItem;

// The visitor handed each item of the list; returns 1 to go on.
struct ItemVisitor
{
	int ReactionsFunctor_operator_call(ListItem* a_item);
};

// A node of a singly linked list whose head node is held inline.
struct ListNode
{
	ListItem* m_item;
	ListNode* m_next;
};

// An object holding a list of items after its first field.
struct ItemListOwner
{
	void* m_unk00;
	ListNode m_head;

	void TESReactionForm_ForEachReaction_ReactionsFunctor(ItemVisitor* a_visitor);
};

// Visits every item of the list in order until the visitor asks to stop.
void ItemListOwner::TESReactionForm_ForEachReaction_ReactionsFunctor(ItemVisitor* a_visitor)
{
	ListNode* node = &m_head;
	if (node->m_next == 0 && node->m_item == 0)
		return;
	do
	{
		if (a_visitor->ReactionsFunctor_operator_call(node->m_item) != 1)
			return;
		node = node->m_next;
	} while (node);
}
}   // namespace ns_TESReactionForm_ForEachReaction_ReactionsFunctor

// @f4 0x1405a6a30
namespace ns_BSTScatterTableKernel_GetAt_TESFaction {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_TESFaction(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFaction

// @f4 0x1405a6ba0
namespace ns_TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSOutfit_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

bool TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    bool result;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1);
    *reinterpret_cast<uint32_t*>(arg2) = value101;
    if (!(value101 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t callResult351 = TESForm_GetFile(arg3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(arg2, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(arg2);
            const uint64_t callResult531 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult851 = RTDynamicCast(callResult531, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSOutfit_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(arg1) = callResult851;
            result = callResult851 != 0;
        } else {
            result = static_cast<bool>(1);
        }
    } else {
        result = static_cast<bool>(1);
    }
    return result;
}
}   // namespace ns_TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit

// @f4 0x1405a6c20
namespace ns_BSTScatterTableBase_KillTable_TESNPC_uint {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESNPC_uint(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESNPC_uint

// @f4 0x1405a6ce0
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_uint(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor

// @f4 0x1405a6e50
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESNPC_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESNPC_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel

// @f4 0x1405a7020
namespace ns_ConcreteFormFactory_TESFaction_14_ctor {
class TESForm;
class TESFaction;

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
ConcreteFormFactory<TESFaction, 14>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(14, this);
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_ctor

// @f4 0x1405a7090
namespace ns_RANK_DATA_ctor {
// The object with two 8-byte members and a trailing 8-byte member.  src: reasoned name
struct Object
{
    uint8_t pad000[8];
    uint8_t field08[8];   // +0x08
    uint8_t field10[8];   // +0x10
};

// Initialises one 8-byte member.  src: reasoned name
extern "C" void BGSLocalizedString_ctor(void* member);
// Initialises the trailing member.  src: reasoned name
extern "C" void TESTexture_ctor(void* member);

// Constructs the object's three members.  src: reasoned name
Object* RANK_DATA_ctor(Object* self)
{
    BGSLocalizedString_ctor(self);
    BGSLocalizedString_ctor(self->field08);
    TESTexture_ctor(self->field10);
    return self;
}
}   // namespace ns_RANK_DATA_ctor

// @f4 0x1405a70d0
namespace ns_BSSimpleList_RANK_DATA_dtor {
struct ListNode {
    void* field_0;
    ListNode* next;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_RANK_DATA_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_RANK_DATA_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_RANK_DATA_dtor

// @f4 0x1405a71b0
namespace ns_BSTScatterTableBase_dtor_TESNPC_uint {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_TESNPC_uint(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESNPC_uint(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESNPC_uint(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_TESNPC_uint

// @f4 0x1405a72b0
namespace ns_ConcreteFormFactory_TESFaction_14_dtor {
class TESForm;
class TESFaction;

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
ConcreteFormFactory<TESFaction, 14>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(14);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_dtor

// @f4 0x1405a7310
namespace ns_RANK_DATA_dtor {
struct Member8
{
	char data[0x8];
};

struct Member10
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	Member10 k10;
};
void TESTexture_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

void RANK_DATA_dtor(Object* apThis)
{
	TESTexture_dtor(&apThis->k10);
	BSFixedStringCS_dtor(&apThis->k8);
	BSFixedStringCS_dtor(apThis);
}
}   // namespace ns_RANK_DATA_dtor

// @f4 0x1405a7360
namespace ns_TESForm_DefaultFormIDResolver_BGSOutfit_operator_call {
// src: RTTI
class BGSOutfit : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSOutfit.
BGSOutfit* TESForm_DefaultFormIDResolver_BGSOutfit_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSOutfit_operator_call

// @f4 0x1405a73a0
namespace ns_ReactionsFunctor_operator_call {
struct StateKey;
struct TrackedForm;
struct FormStates;

struct FormDispatch
{
    const void* inheritedSlots[13];
    void (*markChanged)(TrackedForm* form, uint32_t changeFlags);
};

struct TrackedForm
{
    const FormDispatch* dispatch;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t editorFlags;
    uint8_t type;
    uintptr_t componentState;
    uintptr_t ownerState;
    FormStates* states;
};

struct FormEvent
{
    TrackedForm* form;
    uint32_t previousState;
    uint32_t newState;
};

struct FormStateListener
{
    StateKey* key;
};

uint32_t TESReactionForm_GetFactionCombatRelation(FormStates* states, const StateKey* key);
void TESReactionForm_SetFightReaction(FormStates* states, const StateKey* key, uint32_t state);

uint32_t ReactionsFunctor_operator_call(const FormStateListener* listener, const FormEvent* event)
{
    if (event)
    {
        TrackedForm* form = event->form;
        if (form && form->type == 0x0e && event->newState - 2 <= 1)
        {
            FormStates* states = reinterpret_cast<FormStates*>(&form->states);
            const uint32_t state = TESReactionForm_GetFactionCombatRelation(states, listener->key);
            if (state != 2 && state != 3)
            {
                TESReactionForm_SetFightReaction(states, listener->key, 3);
                form->dispatch->markChanged(form, 4);
            }
        }
    }
    return 1;
}
}   // namespace ns_ReactionsFunctor_operator_call

// @f4 0x1405a7438
namespace ns_TESFaction_vector_deleting_dtor {
struct TESFactionPrimaryBase {
    virtual ~TESFactionPrimaryBase();
    char pad[0x18];
};

struct TESFactionSecondaryBase {
    virtual ~TESFactionSecondaryBase();
};

class TESFaction : public TESFactionPrimaryBase, public TESFactionSecondaryBase {
public:
    // src: RTTI 0x1405a7438
    virtual ~TESFaction();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESFaction>();
}   // namespace ns_TESFaction_vector_deleting_dtor

// @f4 0x1405a7444
namespace ns_TESFaction_vector_deleting_dtor_2 {
// src: RTTI for the three TESFaction bases, modding community for fullName
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString fullName;
};

class TESReactionForm : public BaseFormComponent
{};

// src: reasoned layout of the components preceding TESReactionForm
struct FactionFormPrefix : TESForm
{
    TESFullName name;
};

class TESFaction : public FactionFormPrefix, public TESReactionForm
{
public:
    TESFaction();
    virtual ~TESFaction();
};

// src: PC_PDB_2019 0x1405a7444
// src: RTTI TESFaction destructor adjustment for the TESReactionForm base
TESFaction::TESFaction()
{}
}   // namespace ns_TESFaction_vector_deleting_dtor_2

// @f4 0x1405a7450
namespace ns_BSSimpleList_RANK_DATA_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_RANK_DATA_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_RANK_DATA_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_RANK_DATA_scalar_deleting_dtor(int flags)
{
    BSSimpleList_RANK_DATA_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_RANK_DATA_scalar_deleting_dtor

// @f4 0x1405a74b0
namespace ns_BSTHashMap_scalar_deleting_dtor_TESNPC {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_TESNPC_uint(void*, int);

void* BSTHashMap_scalar_deleting_dtor_TESNPC(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_TESNPC_uint((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTHashMap_scalar_deleting_dtor_TESNPC

// @f4 0x1405a7510
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BSTScatterTableDefaultKVStorage {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BSTScatterTableDefaultKVStorage(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BSTScatterTableDefaultKVStorage

// @f4 0x1405a7560
namespace ns_ConcreteFormFactory_TESFaction_14_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESFaction_14_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteFormFactoryOfTESFaction; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteFormFactoryOfTESFaction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESFaction_14_vftable;
    IFormFactory_UnregisterFormFactory(14);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_scalar_deleting_dtor

// @f4 0x1405a75d0
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_scalar_deleting_dtor {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const ConcreteFormFactory_TESFaction_14_vftable[];
void IFormFactory_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESFaction; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESFaction(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = ConcreteFormFactory_TESFaction_14_vftable;
    IFormFactory_UnregisterFormFactory(14);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_scalar_deleting_dtor

// @f4 0x1405a7640
namespace ns_RANK_DATA_scalar_deleting_dtor {
extern "C" void TESTexture_dtor(void* self);
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* RANK_DATA_scalar_deleting_dtor(void* self, int flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    TESTexture_dtor(p + 0x10);
    BSFixedStringCS_dtor(p + 0x8);
    BSFixedStringCS_dtor(p);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
    }
    return p;
}
}   // namespace ns_RANK_DATA_scalar_deleting_dtor

// @f4 0x1405a76b0
namespace ns_TESFaction_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESFaction_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESFaction_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESFaction_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESFaction_scalar_deleting_dtor

// @f4 0x1405a7710
namespace ns_BSSimpleList_RANK_DATA_AddHead {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_RANK_DATA_AddHead(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace ns_BSSimpleList_RANK_DATA_AddHead

// @f4 0x1405a77b0
namespace ns_BSSimpleList_RANK_DATA_AddTail {
struct MemoryManager;
struct ListNode;

typedef ListNode* (*NodeFactory)(void* item, void* context);

// A singly linked list whose first node is the list object itself.
struct ListNode
{
    void* item;
    ListNode* next;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateNode(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

inline ListNode* ConstructNode(void* memory, void* item)
{
    ListNode* node = static_cast<ListNode*>(memory);
    node->next = 0;
    node->item = item;
    return node;
}

// Appends the item to the end of the list; an empty first node is filled instead of linking a new one.
void BSSimpleList_RANK_DATA_AddTail(ListNode* list, void** itemSlot, NodeFactory factory, void* context)
{
    if (!*itemSlot)
    {
        return;
    }
    ListNode* last = list;
    while (last->next)
    {
        last = last->next;
    }
    if (last->item)
    {
        if (factory)
        {
            last->next = factory(*itemSlot, context);
        }
        else
        {
            void* memory = AllocateNode(sizeof(ListNode));
            last->next = memory ? ConstructNode(memory, *itemSlot) : 0;
        }
    }
    else
    {
        last->item = *itemSlot;
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_AddTail

// @f4 0x1405a7880
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage

// @f4 0x1405a78f0
namespace ns_ConcreteFormFactory_TESFaction_14_Create {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

class TESForm;

// TESFaction: a form class (0x100 bytes).
class TESFaction {
public:
    // TESFaction::TESFaction  // src: modding community (Buffout 4 PDB)
    TESForm* TESFaction_ctor();
};

// ConcreteFormFactory<TESFaction, 14>: makes the forms of type 14.
class TESFactionFormFactory {
public:
    // ConcreteFormFactory::Create  // src: modding community (Buffout 4 PDB)
    TESForm* Create();
};

// Allocates and constructs a new TESFaction.
TESForm* TESFactionFormFactory::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x100, 0, false);  // sizeof(TESFaction)
    if (memory) {
        return static_cast<TESFaction*>(memory)->TESFaction_ctor();
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_Create

// @f4 0x1405a7940
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint

// @f4 0x1405a79a0
namespace ns_BSTScatterTableKernel_GetAt_TESFaction_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* BSTScatterTableKernel_GetAt_TESFaction_2(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFaction_2

// @f4 0x1405a7a00
namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_uint {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_TESNPC_uint(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESNPC_uint

// @f4 0x1405a7aa0
namespace ns_ConcreteFormFactory_TESFaction_14_GetFormID {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESFaction;

const ENUM_FORM_ID kFACT = static_cast<ENUM_FORM_ID>(0x0E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESFaction, kFACT>*)
{
    return kFACT;
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_GetFormID

// @f4 0x1405a7ab0
namespace ns_ConcreteFormFactory_TESFaction_14_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESFaction_14_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_GetFormName

// @f4 0x1405a7ac0
namespace ns_BSSimpleList_RANK_DATA_GetItem {
// Returns the object itself.
void* BSSimpleList_RANK_DATA_GetItem(void* self) { return self; }
}   // namespace ns_BSSimpleList_RANK_DATA_GetItem

// @f4 0x1405a7ad0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_uint {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_uint

// @f4 0x1405a7b40
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectCategory {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESFaction;

const OBJECT_CATEGORY_TYPE kTESFactionObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(5);
typedef ConcreteObjectFormFactory<
    TESFaction, static_cast<ENUM_FORM_ID>(0x0E),
    static_cast<OBJECT_TYPE>(53), kTESFactionObjectCategory> TESFactionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const TESFactionObjectFactory*)
{
    return kTESFactionObjectCategory;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectCategory

// @f4 0x1405a7b50
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName

// @f4 0x1405a7b60
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectType {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class TESFaction;

const OBJECT_TYPE kTESFactionObjectType = static_cast<OBJECT_TYPE>(53);
typedef ConcreteObjectFormFactory<
    TESFaction, static_cast<ENUM_FORM_ID>(0x0E),
    kTESFactionObjectType, static_cast<OBJECT_CATEGORY_TYPE>(5)> TESFactionObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const TESFactionObjectFactory*)
{
    return kTESFactionObjectType;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectType

// @f4 0x1405a7b70
namespace ns_TESFaction_GetRankDataList {
struct Obj { char m_pad[1]; };
Obj* TESFaction_GetRankDataList(Obj* self) { return (Obj*)((char*)self + 0xe0); }
}   // namespace ns_TESFaction_GetRankDataList

// @f4 0x1405a7b80
namespace ns_BSTScatterTableDefaultHashPolicy_TESNPC_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESNPC_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESNPC_Hash

// @f4 0x1405a7c30
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESNPC_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESNPC_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESNPC_uint

// @f4 0x1405a7c40
namespace ns_TESFaction_QCrimeGoldUseDefaults {
struct Object
{
    uint32_t TESFaction_QCrimeGoldUseDefaults() const;

    uint8_t unk00[0x58];
    uint32_t unkBits : 12; // 0x58
    uint32_t flag : 1;    // bit 12
};

// Returns flag bit 12.
uint32_t Object::TESFaction_QCrimeGoldUseDefaults() const
{
    return flag;
}
}   // namespace ns_TESFaction_QCrimeGoldUseDefaults

// @f4 0x1405a7c50
namespace ns_TESFaction_QCrimeGroup {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* TESFaction_QCrimeGroup(Object* obj)
{
    return obj->field;
}
}   // namespace ns_TESFaction_QCrimeGroup

// @f4 0x1405a7c60
namespace ns_TESFaction_QIgnoreAssault {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char TESFaction_QIgnoreAssault(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreAssault

// @f4 0x1405a7c70
namespace ns_TESFaction_QIgnoreMurder {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char TESFaction_QIgnoreMurder(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 7);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreMurder

// @f4 0x1405a7c80
namespace ns_TESFaction_QIgnorePickpocket {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char TESFaction_QIgnorePickpocket(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnorePickpocket

// @f4 0x1405a7c90
namespace ns_TESFaction_QIgnoreStealing {
struct FlagsHolder {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    uint32_t flags;
};

bool TESFaction_QIgnoreStealing(const FlagsHolder* self)
{
    if ((self->flags >> 9) & 1) return true;
    return false;
}
}   // namespace ns_TESFaction_QIgnoreStealing

// @f4 0x1405a7ca0
namespace ns_TESFaction_QIgnoreTrespass {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned int flags;
};
unsigned char TESFaction_QIgnoreTrespass(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreTrespass

// @f4 0x1405a7cb0
namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QKey

// @f4 0x1405a7cc0
namespace ns_BSTScatterTableEntry_QKey_TESNPC {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESNPC(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_TESNPC

// @f4 0x1405a7cd0
namespace ns_BSTHashMapBase_QSize_TESNPC {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_TESNPC(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_TESNPC

// @f4 0x1405a7ce0
namespace ns_BSTScatterTableBase_QSizeImpl_TESNPC {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_TESNPC(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TESNPC

// @f4 0x1405a7cf0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESNPC {
extern void* BSTScatterTableKernel_deadbeef_TESNPC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714fe0.
void* BSTScatterTableKernel_QTerminatorAddr_TESNPC()
{
    return &BSTScatterTableKernel_deadbeef_TESNPC;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESNPC

// @f4 0x1405a7d00
namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue

// @f4 0x1405a7d10
namespace ns_BSTScatterTableEntry_QValue_TESNPC {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESNPC(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESNPC

// @f4 0x1405a7d20
namespace ns_BSTScatterTableBase_Rehash_TESNPC_uint {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: reasoned
struct ActorProcessDataMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag> ActorProcessDataScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator(
    ActorProcessDataScatterTable* table,
    ActorProcessDataScatterTable::Entry* entries,
    uint32_t hash,
    ActorProcessDataScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorProcessDataMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESNPC_uint

// @f4 0x1405a7e30
namespace ns_BSSimpleList_RANK_DATA_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RANK_DATA_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_RANK_DATA_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RANK_DATA_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RANK_DATA_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_Remove

// @f4 0x1405a7f60
namespace ns_BSTHashMapBase_Remove_TESNPC_uint {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESNPC_uint(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESNPC_uint

// @f4 0x1405a7fb0
namespace ns_BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage

// @f4 0x1405a7fd0
namespace ns_BSSimpleList_RANK_DATA_RemoveAll {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSSimpleList_RANK_DATA_RemoveAll(void** self, void (*fn)(void*, void*), void* ctx) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (fn != nullptr) {
                fn(self[1], ctx);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_RANK_DATA_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_RANK_DATA_RemoveAll

// @f4 0x1405a80a0
namespace ns_BSSimpleList_RANK_DATA_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_RANK_DATA_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_RANK_DATA_RemoveHead(ItemList* list, NodeCallback callback, void* context)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (callback != NULL)
        {
            callback(node, context);
        }
        else
        {
            BSSimpleList_RANK_DATA_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_RemoveHead

// @f4 0x1405a8130
namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_uint {
// Match functor that accepts every entry; the key comparison in
// ConditionalRemoveAt decides the match on its own. // src: PDB 1.10.155
struct AlwaysMatchFunctor
{
};

// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_uint64(uint32_t* crcOut, uint64_t key, uint32_t init);

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(void* table, void* pTable, uint32_t crc,
                           const void* key, AlwaysMatchFunctor* functor);

// BSTScatterTableBase template instantiation for TESNPC const*, unsigned int
// pTable at offset 0x20 (from disassembly: mov rdx, [rdi + 0x20]) // src: PDB 1.10.155
struct ScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_RemoveImpl_TESNPC_uint(ScatterTable* self, const void* aKey)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, *(const uint64_t*)aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESNPC_AlwaysMatchFunctor(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_uint

// @f4 0x1405a8190
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator

// @f4 0x1405a82e0
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESNPC_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESNPC_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator

// @f4 0x1429d5a30
namespace ns_init_DEG_15_TESFaction {
extern float DEG_1_TESFaction;
extern float real_41700000;
extern float DEG_15_TESFaction;

void init_DEG_15_TESFaction()
{
	DEG_15_TESFaction = real_41700000 * DEG_1_TESFaction;
}
}   // namespace ns_init_DEG_15_TESFaction

// @f4 0x1429d5a50
namespace ns_init_DEG_1_TESFaction {
extern float DEG_TO_RAD_TESFaction;
extern float DEG_1_TESFaction;

void init_DEG_1_TESFaction()
{
    DEG_1_TESFaction = DEG_TO_RAD_TESFaction;
}
}   // namespace ns_init_DEG_1_TESFaction

// @f4 0x1429d5a70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESFaction {
extern unsigned char EmptyIdentifierSC_TESFaction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESFaction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESFaction, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESFaction

// @f4 0x1429d5a80
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFaction {
extern float fHk2BSScaleSC_TESFaction;
extern float fBS2HkScaleSC_TESFaction;

float init_bhkConvert_fBS2HkScaleSC_TESFaction()
{
    fBS2HkScaleSC_TESFaction = 1.0f / fHk2BSScaleSC_TESFaction;
    return 1.0f / fHk2BSScaleSC_TESFaction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFaction

// @f4 0x1429d5aa0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction {
extern float DEG_15_TESFaction;
extern float fMaxAngleToConsiderForwardC_TESFaction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction()
{
    fMaxAngleToConsiderForwardC_TESFaction = DEG_15_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction

// @f4 0x1429d5ac0
namespace ns_init_Movement_Constants_fSmallAngleS_TESFaction {
extern float DEG_1_TESFaction;
extern float fSmallAngleS_TESFaction;

void init_Movement_Constants_fSmallAngleS_TESFaction()
{
    fSmallAngleS_TESFaction = DEG_1_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESFaction

// @f4 0x1429d5ae0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFaction {
extern float DEG_1_TESFaction;
extern float fSmallAngleSpeedS_TESFaction;

void init_Movement_Constants_fSmallAngleSpeedS_TESFaction()
{
    fSmallAngleSpeedS_TESFaction = DEG_1_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFaction

// @f4 0x1429d5b60
namespace ns_init_sFactionFactory {
extern void* sFactionFactory;
extern void* ConcreteObjectFormFactory_TESFaction_14_53_5_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sFactionFactory();
int atexit_atonexit(void (*apFunc)());

void init_sFactionFactory()
{
	IFormFactory_RegisterFormFactory(0xe, &sFactionFactory);
	sFactionFactory = ConcreteObjectFormFactory_TESFaction_14_53_5_vftable;
	atexit_atonexit(atexit_sFactionFactory);
}
}   // namespace ns_init_sFactionFactory

// @f4 0x1429d5b90
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFaction {
extern float fBS2HkScaleSC_TESFaction;
extern float vBS2HkScaleSC_TESFaction;
extern float vBS2HkScaleSC_m128_f32_1_TESFaction;
extern float vBS2HkScaleSC_m128_f32_2_TESFaction;

void init_bhkConvert_vBS2HkScaleSC_TESFaction()
{
	vBS2HkScaleSC_TESFaction = fBS2HkScaleSC_TESFaction;
	vBS2HkScaleSC_m128_f32_1_TESFaction = fBS2HkScaleSC_TESFaction;
	vBS2HkScaleSC_m128_f32_2_TESFaction = fBS2HkScaleSC_TESFaction;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFaction

// @f4 0x1429d5bc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESFaction {
extern float fHk2BSScaleSC_TESFaction;
extern float vHk2BSScaleSC_TESFaction;
extern float vHk2BSScaleSC_m128_f32_1_TESFaction;
extern float vHk2BSScaleSC_m128_f32_2_TESFaction;

void init_bhkConvert_vHk2BSScaleSC_TESFaction()
{
	vHk2BSScaleSC_TESFaction = fHk2BSScaleSC_TESFaction;
	vHk2BSScaleSC_m128_f32_1_TESFaction = fHk2BSScaleSC_TESFaction;
	vHk2BSScaleSC_m128_f32_2_TESFaction = fHk2BSScaleSC_TESFaction;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESFaction

// @f4 0x142b6e280
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFaction {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFaction
