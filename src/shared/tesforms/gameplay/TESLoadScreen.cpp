// Functions of shared/tesforms/gameplay/TESLoadScreen in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1404df740
namespace ns_TESLoadScreen_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLoadScreen_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLoadScreen_lambda_3917b636_operator_call

// @f4 0x1404df790
namespace ns_TESLoadScreen_lambda_4b841932_operator_call {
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

bool TESLoadScreen_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESLoadScreen_lambda_4b841932_operator_call

// @f4 0x1404df7e0
namespace ns_TESLoadScreen_ctor {
extern "C" void TESForm_ctor(void* self);
extern "C" void TESCondition_ctor(void* self);
extern "C" void BGSLocalizedString_ctor(void* self);
extern "C" void TESForm_SetInitialized(void* self, bool flag);
extern "C" void* TESLoadScreen_vftable;

struct TESLoadScreen {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern "C" TESLoadScreen* TESLoadScreen_ctor(TESLoadScreen* self)
{
    TESForm_ctor(self);
    self->vtable = &TESLoadScreen_vftable;
    TESCondition_ctor(&self->unk20);
    self->unk28 = 0;
    BGSLocalizedString_ctor(&self->unk30);
    self->unk1a = 0x54;
    TESForm_SetInitialized(self, true);
    return self;
}
}   // namespace ns_TESLoadScreen_ctor

// @f4 0x1404df830
namespace ns_TESLoadScreen_dtor {
struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* TESLoadScreen_vftable[];
void TESLoadScreen_ClearData(Object* apThis);
void BSFixedStringCS_dtor(void* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void TESLoadScreen_dtor(Object* apThis)
{
	apThis->pVtable = TESLoadScreen_vftable;
	TESLoadScreen_ClearData(apThis);
	BSFixedStringCS_dtor(&apThis->k30);
	TESCondition_dtor(&apThis->k20);
	TESForm_dtor(apThis);
}
}   // namespace ns_TESLoadScreen_dtor

// @f4 0x1404df870
namespace ns_TESLoadScreen_InitializeData {
// Does nothing (an empty override or callback).
void TESLoadScreen_InitializeData()
{
}
}   // namespace ns_TESLoadScreen_InitializeData

// @f4 0x1404df880
namespace ns_TESLoadScreen_ClearData {
// Teardown: resets the member at +0x20, shuts down and frees the owned object at +0x28, then runs the base teardown.
// src: reasoned name unknown; kept as the placeholder.

extern uint8_t MemoryManager_Instance_cbuffer[];   // the engine heap
extern int32_t MemoryManager_Instance_uiinitFence;     // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(void* heap, int32_t* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Inner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void Shutdown();
};

struct Owned {
    uint8_t unk00[0x10];
    Inner inner;
};

struct Owner {
    uint8_t unk00[0x20];
    uint8_t member20[8];
    Owned* owned;
};

void TESCondition_ClearAllConditionItems(void* member);
void TESModel_dtor(Inner* inner);   // the inner object's destructor
void TESForm_ClearData(Owner* owner);   // base teardown

void TESLoadScreen_ClearData(Owner* owner)
{
    TESCondition_ClearAllConditionItems(owner->member20);
    if (owner->owned) {
        owner->owned->inner.Shutdown();
        Owned* owned = owner->owned;
        if (owned) {
            TESModel_dtor(&owned->inner);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, owned, false);
        }
        owner->owned = 0;
    }
    TESForm_ClearData(owner);
}
}   // namespace ns_TESLoadScreen_ClearData

// @f4 0x1404df910
namespace ns_TESLoadScreen_Load {
// Loads a form record whose optional extra block (model, ranges, limits) is
// created on first use by the chunks that fill it.

struct TESFile
{
    uint64_t unk000[87];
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

struct ExtraModel
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void SetModel(void* model);      // +0x40
    uint64_t unk08[5];
};

struct ExtraRange
{
    int16_t minValue;
    int16_t maxValue;
};

struct FormExtra
{
    uint64_t   linkedID;         // +0x00
    ExtraRange range;            // +0x08
    uint32_t   unk0c;
    ExtraModel model;            // +0x10
    uint64_t   targetID;         // +0x40
    float      lower;            // +0x48
    float      upper;            // +0x4c
};

void TESModel_ctor(ExtraModel* model);

class AVFormPart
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


class ExtraForm : public AVFormPart
{
public:
    bool TESLoadScreen_Load(TESFile* file);

    uint8_t    conditions[8];    // +0x20
    FormExtra* extra;            // +0x28
    uint8_t    keywords[0x10];   // +0x30
};

void       TESForm_LoadForm(ExtraForm* form, TESFile* file);
void       TESForm_SetInitialized(ExtraForm* form, uint32_t value);
int32_t    TESFile_GetTESChunk(TESFile* file);
bool       TESFile_NextChunk(TESFile* file);
bool       TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void       MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void       MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void       BGSLocalizedString_LoadChunk(void* list, TESFile* file);
void       TESCondition_Load(void* conditions, TESFile* file);
void*      AllocateDefaultAlignedBytes(uint64_t size);
FormExtra* TESLoadScreen_LoadNIFData_ctor(void* mem);
void       TESFile_GetChunkData_char(TESFile* file, void* model);
void       TESForm_LoadVMData(ExtraForm* form, TESFile* file);
void       BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void       TESForm_LoadSoundTagComponent(ExtraForm* form, TESFile* file);
void       MemoryManager_UpdateInitState(void* heap, uint32_t* state);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t  pfilename;

bool ExtraForm::TESLoadScreen_Load(TESFile* file)
{
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        switch (chunk) {
        case 0x43534544:
            BGSLocalizedString_LoadChunk(keywords, file);
            break;
        case 0x41445443:
            TESCondition_Load(conditions, file);
            break;
        case 0x32444f4d:
            if (file->chunkSize != 0) {
                if (!extra) {
                    void* mem = AllocateDefaultAlignedBytes(0x50);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                TESFile_GetChunkData_char(file, &pfilename);
                extra->model.SetModel(&pfilename);
            }
            break;
        case 0x44414d56:
            TESForm_LoadVMData(this, file);
            break;
        case 0x44494445:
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
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, file);
            }
            break;
        case 0x4d414e4e:
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                if (!extra) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                extra->linkedID = value;
            }
            break;
        case 0x4d414e4f:
            if (!extra) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
            TESFile_GetChunkData_uint(file, &extra->range, 4);
            break;
        case 0x4d414e54:
            {
                uint32_t value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                if (!extra) {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* mem = MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
                    extra = mem ? TESLoadScreen_LoadNIFData_ctor(mem) : 0;
                }
                extra->targetID = value;
            }
            break;
        case 0x4d414e5a:
            if (!extra) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                FormExtra* created = (FormExtra*)MemoryManager_Instance_cbuffer.Allocate(0x50, 0, false);
                if (created) {
                    created->linkedID = 0;
                    TESModel_ctor(&created->model);
                    created->targetID = 0;
                    created->range.minValue = -180;
                    created->range.maxValue = 180;
                    created->lower = -1.0f;
                    created->upper = 1.0f;
                } else {
                    created = 0;
                }
                extra = created;
            }
            TESFile_GetChunkData_uint(file, &extra->lower, 8);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace ns_TESLoadScreen_Load

// @f4 0x1404dfdd0
namespace ns_TESLoadScreen_InitItemImpl {
// src: PC_PDB_2019 0x1404dfdd0
// virtual void TESLoadScreen::InitItemImpl() (Shared/TESForms/Gameplay/TESLoadScreen.cpp): resolves the loading
// screen's conditions and its NIF object and transform form IDs; a missing object drops the NIF data.

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager singleton storage
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager singleton init state

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

class TESFile;

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aiIndex) const;
    bool GetInitialized() const { return (iFormFlags >> 3) & 1; }   // reasoned name
    void SetInitialized(bool abInitialized);
    static void AddCompileIndex(unsigned int& aiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int aiFormID);

    void* SourceFiles;                // 08
    unsigned int iFormFlags;          // 10
    unsigned int iFormID;             // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
};

class TESBoundObject : public TESForm
{
};

class BGSTransform : public TESForm
{
};

// src: PC_PDB_2019 (TESCondition, reduced)
class TESCondition
{
public:
    void InitItem(TESForm* apOwner);

    void* pHead;   // 00
};

// src: PC_PDB_2019 (TESModel, reduced)
class TESModel
{
public:
    virtual ~TESModel();

    void* pModel;          // 08
    void* pTextures;       // 10
    void* pAddons;         // 18
    void* pFaceGenFlags;   // 20
    void* pModelFlags;     // 28
};

// src: PC_PDB_2019 (TESLoadScreen)
class TESLoadScreen : public TESForm
{
public:
    struct LoadNIFData
    {
        static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

        union
        {
            TESBoundObject* pObject;      // 00
            unsigned int iObjectID;       // 00, while loading
        };
        void* pCameraData;                // 08
        TESModel Model;                   // 10
        union
        {
            BGSTransform* pTransform;     // 40
            unsigned int iTransformID;    // 40, while loading
        };
    };

    virtual void InitItemImpl();

    TESCondition Conditions;      // 20
    LoadNIFData* pLoadNIFData;    // 28
};

void TESLoadScreen::InitItemImpl()
{
    if (GetInitialized())
        return;

    Conditions.InitItem(this);
    if (pLoadNIFData) {
        unsigned int uitempint = 0;
        LoadNIFData* pData = pLoadNIFData;
        uitempint = pData->iObjectID;
        if (uitempint) {
            AddCompileIndex(uitempint, GetFile(-1));
            pData->pObject = dynamic_cast<TESBoundObject*>(GetFormByNumericID(uitempint));
            if (!pData->pObject) {
                delete pLoadNIFData;
                pLoadNIFData = 0;
            }
        }
        pData = pLoadNIFData;
        if (pData) {
            uitempint = pData->iTransformID;
            if (uitempint) {
                AddCompileIndex(uitempint, GetFile(-1));
                pData->pTransform = dynamic_cast<BGSTransform*>(GetFormByNumericID(uitempint));
            }
        }
    }
    SetInitialized(true);
}
}   // namespace ns_TESLoadScreen_InitItemImpl

// @f4 0x1404dff40
namespace ns_TESLoadScreen_CanDisplay {
extern unsigned __int64 pPlayer_2;
void TESCondition_IsTrue_TESObjectREFR(unsigned __int64, unsigned __int64, unsigned __int64);

void TESLoadScreen_CanDisplay(unsigned __int64 auiArg0)
{
	TESCondition_IsTrue_TESObjectREFR(auiArg0 + 0x20, pPlayer_2, pPlayer_2);
}
}   // namespace ns_TESLoadScreen_CanDisplay

// @f4 0x1404dff60
namespace ns_TESLoadScreen_IsDefaultLoadScreen {
struct Object
{
    bool TESLoadScreen_IsDefaultLoadScreen() const;

    uint8_t unk00[0x20];
    void* value; // 0x20
};

// Compares the field with zero.
bool Object::TESLoadScreen_IsDefaultLoadScreen() const
{
    return value == NULL;
}
}   // namespace ns_TESLoadScreen_IsDefaultLoadScreen

// @f4 0x1404dff70
namespace ns_TESLoadScreen_GetLoadNIF {
// src: reasoned — locates the shared component of the two supported form types.
void *GetSupportedNestedFormComponent(const void *object) {
  void **holder = *reinterpret_cast<void **const *>(
      static_cast<const uint8_t *>(object) + 0x28);
  if (holder && *holder) {
    uint8_t *form = static_cast<uint8_t *>(*holder);
    if (form[0x1A] == 36)
      return form + 0x68;
    if (form[0x1A] == 37)
      return form + 0x68;
  }
  return 0;
}
}   // namespace ns_TESLoadScreen_GetLoadNIF

// @f4 0x1404dffa0
namespace ns_TESLoadScreen_GetLoadingText {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BGSLocalizedString_QString(void*);

void TESLoadScreen_GetLoadingText(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m30);
}
}   // namespace ns_TESLoadScreen_GetLoadingText

// @f4 0x1404dffb0
namespace ns_TESLoadScreen_lambda_1daff324_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESLoadScreen_lambda_1daff324_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESLoadScreen_lambda_1daff324_ctor

// @f4 0x1404dffc0
namespace ns_TESLoadScreen_lambda_1daff324_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLoadScreen_lambda_1daff324_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLoadScreen_lambda_1daff324_operator_call

// @f4 0x1404e0040
namespace ns_TESLoadScreen_lambda_3009f38c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESLoadScreen_lambda_3009f38c_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESLoadScreen_lambda_3009f38c_operator_call

// @f4 0x1404e00d0
namespace ns_TESLoadScreen_lambda_f6caae38_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESLoadScreen_lambda_f6caae38_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESLoadScreen_lambda_f6caae38_operator_call

// @f4 0x1404e00f0
namespace ns_TESLoadScreen_lambda_f6caae38_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESLoadScreen_lambda_f6caae38_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_TESLoadScreen_lambda_f6caae38_helper_func_cdecl

// @f4 0x1404e0140
namespace ns_TESLoadScreen_lambda_10e2142b_operator_call {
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

bool TESLoadScreen_lambda_10e2142b_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESLoadScreen_lambda_10e2142b_operator_call

// @f4 0x1404e0190
namespace ns_TESLoadScreen_lambda_10e2142b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESLoadScreen_lambda_10e2142b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESLoadScreen_lambda_10e2142b_helper_func_cdecl

// @f4 0x1404e0220
namespace ns_ConcreteFormFactory_TESLoadScreen_84_ctor {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(84, this);
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_ctor

// @f4 0x1404e0290
namespace ns_TESLoadScreen_LoadNIFData_ctor {
struct Member10
{
	char data[0x30];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	Member10 k10;
	unsigned __int64 u40;
	unsigned int u48;
	unsigned int u4c;
};
void TESModel_ctor(void* apThis);

Object* TESLoadScreen_LoadNIFData_ctor(Object* apThis)
{
	apThis->u0 = 0;
	TESModel_ctor(&apThis->k10);
	apThis->u40 = 0;
	apThis->u8 = 0xb4ff4c;
	apThis->u48 = 0xbf800000;
	apThis->u4c = 0x3f800000;
	return apThis;
}
}   // namespace ns_TESLoadScreen_LoadNIFData_ctor

// @f4 0x1404e02d0
namespace ns_ConcreteFormFactory_TESLoadScreen_84_dtor {
class TESForm;
class TESLoadScreen;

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
ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(84);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_dtor

// @f4 0x1404e0340
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESLoadScreen_84_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* ConcreteFormFactory_TESLoadScreen_84_scalar_deleting_dtor(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e03b0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESLoadScreen;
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

ConcreteFormFactory<TESLoadScreen, 84>* ConcreteObjectFormFactory_TESLoadScreen_84_26_4_scalar_deleting_dtor(ConcreteFormFactory<TESLoadScreen, 84>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESLoadScreen, 84>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404e0420
namespace ns_TESLoadScreen_LoadNIFData_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct OwnedState
{
    void* storage;
};

void TESModel_dtor(OwnedState* state);

struct StateOwner
{
    void* vtable;
    void* owner;
    OwnedState state;

    StateOwner* TESLoadScreen_LoadNIFData_scalar_deleting_dtor(unsigned deletionFlags);
};

StateOwner* StateOwner::TESLoadScreen_LoadNIFData_scalar_deleting_dtor(unsigned deletionFlags)
{
    TESModel_dtor(&state);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_TESLoadScreen_LoadNIFData_scalar_deleting_dtor

// @f4 0x1404e0480
namespace ns_TESLoadScreen_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member20
{
	char data[0x10];
};

struct Member30
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	Member20 k20;
	Member30 k30;
};
extern void* TESLoadScreen_vftable[];
void TESLoadScreen_ClearData(Object* apThis);
void BSFixedStringCS_dtor(void* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

Object* TESLoadScreen_scalar_deleting_dtor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = TESLoadScreen_vftable;
	TESLoadScreen_ClearData(apThis);
	BSFixedStringCS_dtor(&apThis->k30);
	TESCondition_dtor(&apThis->k20);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_TESLoadScreen_scalar_deleting_dtor

// @f4 0x1404e0500
namespace ns_ConcreteFormFactory_TESLoadScreen_84_Create {
struct Result1;

struct Member20_Result1
{
	char data[0x8];
};

struct Member30_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	Member20_Result1 k20;
	unsigned __int64 u28;
	Member30_Result1 k30;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* TESLoadScreen_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void TESForm_ctor(Result1*);
void TESCondition_ctor(void*);
void BGSLocalizedString_ctor(void*);
void TESForm_SetInitialized(Result1*, unsigned char);

Result1* ConcreteFormFactory_TESLoadScreen_84_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x38, 0, false));
	if (r1)
	{
	TESForm_ctor(r1);
	r1->pVtable = TESLoadScreen_vftable;
	TESCondition_ctor(&r1->k20);
	r1->u28 = 0;
	BGSLocalizedString_ctor(&r1->k30);
	r1->u1a = 0x54;
	TESForm_SetInitialized(r1, 1);
	return r1;
	}
	return r1;
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_Create

// @f4 0x1404e0590
namespace ns_ConcreteFormFactory_TESLoadScreen_84_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESLoadScreenFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x54);
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_GetFormID

// @f4 0x1404e05a0
namespace ns_ConcreteFormFactory_TESLoadScreen_84_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESLoadScreen_84_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESLoadScreen_84_GetFormName

// @f4 0x1404e05b0
namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESLoadScreen factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESLoadScreenFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectCategory

// @f4 0x1404e05c0
namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectName

// @f4 0x1404e05d0
namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectType {
class TESLoadScreen;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4> {
public:
    virtual unsigned GetObjectType() const;
};

unsigned ConcreteObjectFormFactory<TESLoadScreen, 84, 26, 4>::GetObjectType() const
{
    return 26;
}
}   // namespace ns_ConcreteObjectFormFactory_TESLoadScreen_84_26_4_GetObjectType

// @f4 0x1429d1360
namespace ns_init_DEG_15_TESLoadScreen {
extern float DEG_1_TESLoadScreen;
extern float real_41700000;
extern float DEG_15_TESLoadScreen;

void init_DEG_15_TESLoadScreen()
{
	DEG_15_TESLoadScreen = real_41700000 * DEG_1_TESLoadScreen;
}
}   // namespace ns_init_DEG_15_TESLoadScreen

// @f4 0x1429d1380
namespace ns_init_DEG_1_TESLoadScreen {
extern float DEG_TO_RAD_TESLoadScreen;
extern float DEG_1_TESLoadScreen;

void init_DEG_1_TESLoadScreen()
{
    DEG_1_TESLoadScreen = DEG_TO_RAD_TESLoadScreen;
}
}   // namespace ns_init_DEG_1_TESLoadScreen

// @f4 0x1429d13a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLoadScreen {
extern unsigned char EmptyIdentifierSC_TESLoadScreen[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESLoadScreen()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESLoadScreen, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESLoadScreen

// @f4 0x1429d13b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLoadScreen {
extern float fHk2BSScaleSC_TESLoadScreen;
extern float fBS2HkScaleSC_TESLoadScreen;

float init_bhkConvert_fBS2HkScaleSC_TESLoadScreen()
{
    fBS2HkScaleSC_TESLoadScreen = 1.0f / fHk2BSScaleSC_TESLoadScreen;
    return 1.0f / fHk2BSScaleSC_TESLoadScreen;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESLoadScreen

// @f4 0x1429d13d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLoadScreen {
extern float DEG_15_TESLoadScreen;
extern float fMaxAngleToConsiderForwardC_TESLoadScreen;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLoadScreen()
{
    fMaxAngleToConsiderForwardC_TESLoadScreen = DEG_15_TESLoadScreen;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESLoadScreen

// @f4 0x1429d13f0
namespace ns_init_Movement_Constants_fSmallAngleS_TESLoadScreen {
extern float DEG_1_TESLoadScreen;
extern float fSmallAngleS_TESLoadScreen;

void init_Movement_Constants_fSmallAngleS_TESLoadScreen()
{
    fSmallAngleS_TESLoadScreen = DEG_1_TESLoadScreen;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESLoadScreen

// @f4 0x1429d1410
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLoadScreen {
extern float DEG_1_TESLoadScreen;
extern float fSmallAngleSpeedS_TESLoadScreen;

void init_Movement_Constants_fSmallAngleSpeedS_TESLoadScreen()
{
    fSmallAngleSpeedS_TESLoadScreen = DEG_1_TESLoadScreen;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESLoadScreen

// @f4 0x1429d1430
namespace ns_init_sLoadScreenFactory {
extern void* sLoadScreenFactory;
extern void* ConcreteObjectFormFactory_TESLoadScreen_84_26_4_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sLoadScreenFactory();
int atexit_atonexit(void (*apFunc)());

void init_sLoadScreenFactory()
{
	IFormFactory_RegisterFormFactory(0x54, &sLoadScreenFactory);
	sLoadScreenFactory = ConcreteObjectFormFactory_TESLoadScreen_84_26_4_vftable;
	atexit_atonexit(atexit_sLoadScreenFactory);
}
}   // namespace ns_init_sLoadScreenFactory

// @f4 0x1429d1460
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLoadScreen {
extern "C" float fBS2HkScaleSC_TESLoadScreen;
extern "C" float vBS2HkScaleSC_TESLoadScreen;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESLoadScreen;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESLoadScreen;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESLoadScreen()
{
    float v = fBS2HkScaleSC_TESLoadScreen;
    vBS2HkScaleSC_TESLoadScreen = v;
    vBS2HkScaleSC_m128_f32_1_TESLoadScreen = v;
    vBS2HkScaleSC_m128_f32_2_TESLoadScreen = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESLoadScreen

// @f4 0x1429d1490
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLoadScreen {
extern "C" float fHk2BSScaleSC_TESLoadScreen;
extern "C" float vHk2BSScaleSC_TESLoadScreen;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESLoadScreen;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESLoadScreen;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESLoadScreen()
{
    float v = fHk2BSScaleSC_TESLoadScreen;
    vHk2BSScaleSC_TESLoadScreen = v;
    vHk2BSScaleSC_m128_f32_1_TESLoadScreen = v;
    vHk2BSScaleSC_m128_f32_2_TESLoadScreen = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESLoadScreen

// @f4 0x142b6c3c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLoadScreen {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESLoadScreen
