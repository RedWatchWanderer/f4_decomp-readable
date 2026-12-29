// Functions of shared/tesforms/objects/BGSProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BaseFormComponent.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IFormFactory.h"
#include "shared/ManagedObject.h"
#include "BSFixedString.h"
#include "shared/TESObjectWEAP.h"
#include "fields/Projectile.h"

// @f4 0x1402f9580
namespace ns_BGSProjectile_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProjectile_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProjectile_lambda_3763db3e_ctor

// @f4 0x1402f95a0
namespace ns_BGSProjectile_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProjectile_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProjectile_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProjectile_lambda_3763db3e_operator_call

// @f4 0x1402f95e0
namespace ns_BGSProjectile_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProjectile_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProjectile_lambda_3917b636_ctor

// @f4 0x1402f95f0
namespace ns_BGSProjectile_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProjectile_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProjectile_lambda_3917b636_operator_call

// @f4 0x1402f9640
namespace ns_BGSProjectile_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProjectile_lambda_4b841932_operator_call

// @f4 0x1402f96b0
namespace ns_BGSProjectile_lambda_b4f61d57_operator_call {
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

int BGSProjectile_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_BGSProjectile_lambda_b4f61d57_operator_call

// @f4 0x1402f9710
namespace ns_BGSProjectile_lambda_8070c6ed_operator_call {
// BGSProjectile_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t BGSProjectile_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSProjectile_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_BGSProjectile_lambda_8070c6ed_operator_call

// @f4 0x1402f9850
namespace ns_BGSProjectileData_LoadFrom {
struct SavedRecordReader {
    const unsigned char* bufferStart;
    const unsigned char* bufferEnd;
    const unsigned char* cursor;
    uint16_t version;

    void ReadBytes(void* buffer, uint32_t size) {
        unsigned char* destination = static_cast<unsigned char*>(buffer);
        for (uint32_t index = 0; index < size; ++index) {
            destination[index] = *cursor;
            ++cursor;
        }
    }
};

struct SavedRecord {
    uint32_t headerWords[4];
    uint64_t headerForms[2];
    uint32_t typeWords[2];
    uint64_t typeForms[2];
    uint32_t attributeWords[3];
    uint64_t attributeForms[3];
    uint32_t stateWords[4];
    uint64_t stateForms[3];
    unsigned char flags;

    void BGSProjectileData_LoadFrom(SavedRecordReader* reader);
};

void SavedRecord::BGSProjectileData_LoadFrom(SavedRecordReader* reader) {
    uint32_t headerFormID1 = 0;
    uint32_t headerFormID2 = 0;
    uint32_t typeFormID1 = 0;
    uint32_t typeFormID2 = 0;
    uint32_t attributeFormID1 = 0;
    uint32_t attributeFormID2 = 0;
    uint32_t attributeFormID3 = 0;
    uint32_t stateFormID1 = 0;
    uint32_t stateFormID2 = 0;
    uint32_t stateFormID3 = 0;

    reader->ReadBytes(&headerWords[0], 4);
    reader->ReadBytes(&headerWords[1], 4);
    reader->ReadBytes(&headerWords[2], 4);
    reader->ReadBytes(&headerWords[3], 4);
    reader->ReadBytes(&headerFormID1, 4);
    reader->ReadBytes(&headerFormID2, 4);
    reader->ReadBytes(&typeWords[0], 4);
    reader->ReadBytes(&typeWords[1], 4);
    reader->ReadBytes(&typeFormID1, 4);
    reader->ReadBytes(&typeFormID2, 4);
    reader->ReadBytes(&attributeWords[0], 4);
    reader->ReadBytes(&attributeWords[1], 4);
    reader->ReadBytes(&attributeWords[2], 4);
    reader->ReadBytes(&attributeFormID1, 4);
    reader->ReadBytes(&attributeFormID2, 4);
    reader->ReadBytes(&attributeFormID3, 4);
    reader->ReadBytes(&stateWords[0], 4);
    reader->ReadBytes(&stateWords[1], 4);
    reader->ReadBytes(&stateWords[2], 4);
    reader->ReadBytes(&stateWords[3], 4);
    reader->ReadBytes(&stateFormID1, 4);
    reader->ReadBytes(&stateFormID2, 4);
    reader->ReadBytes(&flags, 1);
    if (reader->version >= 64)
        reader->ReadBytes(&stateFormID3, 4);

    headerForms[0] = headerFormID1;
    headerForms[1] = headerFormID2;
    typeForms[0] = typeFormID1;
    typeForms[1] = typeFormID2;
    attributeForms[0] = attributeFormID1;
    attributeForms[1] = attributeFormID2;
    attributeForms[2] = attributeFormID3;
    stateForms[0] = stateFormID1;
    stateForms[1] = stateFormID2;
    stateForms[2] = stateFormID3;
}
}   // namespace ns_BGSProjectileData_LoadFrom

// @f4 0x1402f9f80
namespace ns_BGSProjectile_dtor {
class DispatchInterface_68 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t TESModel_dtor(uint64_t);
uint64_t BGSDestructibleObjectForm_dtor(uint64_t);
uint64_t BSFixedStringCS_dtor(uint64_t);
uint64_t TESBoundObject_dtor(uint64_t);

extern unsigned char BGSProjectile_vftable_TESBoundObject[];
extern unsigned char BGSProjectile_vftable_TESFullName[];
extern unsigned char BGSProjectile_vftable_TESModel[];
extern unsigned char BGSProjectile_vftable_BGSPreloadable[];
extern unsigned char BGSProjectile_vftable_BGSDestructibleObjectForm[];
extern unsigned char BaseFormComponent_vftable[];

uint64_t BGSProjectile_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>((self + 0x150) - 0x150) = reinterpret_cast<uintptr_t>(BGSProjectile_vftable_TESBoundObject);
    *reinterpret_cast<uint64_t*>((self + 0x150) - 0xe8) = reinterpret_cast<uintptr_t>(BGSProjectile_vftable_TESFullName);
    *reinterpret_cast<uint64_t*>((self + 0x150) - 0xd8) = reinterpret_cast<uintptr_t>(BGSProjectile_vftable_TESModel);
    *reinterpret_cast<uint64_t*>((self + 0x150) - 0xa8) = reinterpret_cast<uintptr_t>(BGSProjectile_vftable_BGSPreloadable);
    *reinterpret_cast<uint64_t*>((self + 0x150) - 0xa0) = reinterpret_cast<uintptr_t>(BGSProjectile_vftable_BGSDestructibleObjectForm);
    reinterpret_cast<DispatchInterface_68*>((self + 0x150))->Invoke();
    TESModel_dtor(self + 0x150);
    BGSDestructibleObjectForm_dtor(self + 0xb0);
    *reinterpret_cast<uint64_t*>(self + 0xa8) = reinterpret_cast<uintptr_t>(BaseFormComponent_vftable);
    TESModel_dtor(self + 0x78);
    BSFixedStringCS_dtor(self + 0x70);
    *reinterpret_cast<uint64_t*>(self + 0x68) = reinterpret_cast<uintptr_t>(BaseFormComponent_vftable);
    return TESBoundObject_dtor(self);
}
}   // namespace ns_BGSProjectile_dtor

// @f4 0x1402fa050
namespace ns_BGSProjectile_InitializeData {
struct BSResource_ID;


struct TESModel {
    void *__vftable;
    BSFixedString cModel;           // +0x08
    BSResource_ID *pTexturesA;       // +0x10
    BSResource_ID *pMaterialsA;      // +0x18
    unsigned int *pAddonsA;          // +0x20
    unsigned __int8 uiNumTextures;   // +0x28
    unsigned __int8 uiNumTexturesSRGB;
    unsigned __int8 uiNumAddons;
    unsigned __int8 NumMaterials;
    unsigned __int8 cFlags;          // +0x2C
};

typedef void (__fastcall *InitializeDataComponentFunc)(TESModel *);

struct TESModel_vtable {
    void *reserved1;
    void *reserved2;
    InitializeDataComponentFunc InitializeDataComponent;
};

class TESObjectLIGH;
class BGSExplosion;
class BGSSoundDescriptorForm;
class TESObjectWEAP;
class BGSTextureSet;
class BGSCollisionLayer;
struct BGSProjectileData {
    unsigned int iFlags;             // +0x00
    float fGravity;                  // +0x04
    float fSpeed;                    // +0x08
    float fRange;                    // +0x0C
    TESObjectLIGH* pLight;                    // +0x10
    TESObjectLIGH* pMuzzleFlashLight;         // +0x18
    float fExplosionProximity;       // +0x20
    float fExplosionTimer;           // +0x24
    BGSExplosion* pExplosionType;            // +0x28
    BGSSoundDescriptorForm* pActiveSoundLoop;          // +0x30
    float fMuzzleFlashDuration;      // +0x38
    float fFadeOutTime;              // +0x3C
    float fForce;                    // +0x40
    BGSSoundDescriptorForm* pCountdownSound;           // +0x48
    BGSSoundDescriptorForm* pDeactivateSound;          // +0x50
    TESObjectWEAP* pDefaultWeaponSource;      // +0x58
    float fConeSpread;               // +0x60
    float fCollisionRadius;          // +0x64
    float fLifetime;                 // +0x68
    float fRelaunchInterval;         // +0x6C
    BGSTextureSet* pDecalData;                // +0x70
    BGSCollisionLayer* pCollisionLayer;           // +0x78
    void *pVATSProjectile;           // +0x80
    unsigned __int8 ucTracerFrequency; // +0x88
};

enum SOUND_LEVEL : int {
    SOUND_LEVEL_NORMAL = 1,
};

class BGSProjectile {
public:
    char _pad[0xC0];                 // base classes
    BGSProjectileData Data;          // +0xC0
    TESModel MuzzleFlashModel;       // +0x150
    SOUND_LEVEL eSoundLevel;         // +0x180
};

extern "C" float fDefaultRelaunchInterval_uValue_str;

void __fastcall BGSProjectile_InitializeData(BGSProjectile *aThis)  // src: PC_PDB_2019 0x1402fa050
{
    *(uint64_t *)&aThis->Data.iFlags = 0x10000;
    aThis->Data.fSpeed = 1000.0f;
    aThis->Data.fRange = 4000.0f;
    *(uint64_t *)&aThis->Data.fCollisionRadius = 0x41200000;
    *(uint64_t *)&aThis->Data.fExplosionProximity = 0;
    aThis->Data.pLight = nullptr;
    aThis->Data.pMuzzleFlashLight = nullptr;
    aThis->Data.pExplosionType = nullptr;
    aThis->Data.pActiveSoundLoop = nullptr;
    *(uint64_t *)&aThis->Data.fMuzzleFlashDuration = 0;
    aThis->Data.fForce = 0.0f;
    aThis->Data.pCountdownSound = nullptr;
    aThis->Data.pDeactivateSound = nullptr;
    aThis->Data.pDefaultWeaponSource = nullptr;
    aThis->Data.fConeSpread = 0.0f;
    TESModel *p_MuzzleFlashModel = &aThis->MuzzleFlashModel;
    float relaunchInterval = fDefaultRelaunchInterval_uValue_str;
    *(void **)((char *)p_MuzzleFlashModel - 0x20) = nullptr;
    *(void **)((char *)p_MuzzleFlashModel - 0x18) = nullptr;
    *(float *)((char *)p_MuzzleFlashModel - 0x24) = relaunchInterval;
    *(void **)((char *)p_MuzzleFlashModel - 0x10) = nullptr;
    *(unsigned __int8 *)((char *)p_MuzzleFlashModel - 8) = 0;
    ((TESModel_vtable *)p_MuzzleFlashModel->__vftable)->InitializeDataComponent(p_MuzzleFlashModel);
    aThis->eSoundLevel = SOUND_LEVEL_NORMAL;
}
}   // namespace ns_BGSProjectile_InitializeData

// @f4 0x1402fa110
namespace ns_BGSProjectile_Load {
// src: RTTI (BGSProjectile). Loads a projectile record from the plugin file:
// reads every chunk and converts the old DATA layout.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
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

struct ChunkStream
{
    char*    data;               // +0x00
    uint32_t size;               // +0x08
    uint32_t pad0c;
    char*    cursor;             // +0x10
    uint16_t version;            // +0x18
};

// Old (version < 0x2f) DATA layout.
struct ProjectileDataOld
{
    uint32_t flags;
    float    f04;
    float    f08;
    float    f0c;
    uint64_t q10;
    uint64_t q18;
    float    rate;               // +0x20
    float    f24;
    float    f28;
    uint64_t q30;
    uint64_t q38;
    float    f40;
    float    f44;
    float    f48;
    uint64_t q50;
    uint64_t q58;
    uint64_t q60;
    float    f68;
    float    f6c;
    float    f70;
    float    f74;
    uint64_t q78;
    uint64_t q80;
};

struct ProjectileData
{
    uint32_t flags;              // +0x00
    float    f04;
    float    f08;
    float    f0c;
    uint64_t q10;
    uint64_t q18;
    float    f20;
    float    f24;
    uint64_t q28;
    uint64_t q30;
    float    f38;
    float    f3c;
    float    f40;
    uint64_t q48;
    uint64_t q50;
    uint64_t q58;
    float    f60;
    float    f64;
    float    f68;
    float    f6c;
    uint64_t q70;
    uint64_t q78;
    uint64_t q80;
    uint8_t  count;              // +0x88
};

class ProjectileModel
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void SetModel(const char* path);
};

class BGSProjectile
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void InitDefaults(); virtual void V09();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    bool Load(TESFile* file);

    uint64_t unk08[12];
    uint8_t  fullName[0x10];     // +0x68
    uint8_t  model[0x38];        // +0x78
    uint8_t  destructible[0x10]; // +0xb0
    ProjectileData data;         // +0xc0
    ProjectileModel muzzleFlash; // +0x150
    uint64_t unk158[5];
    uint32_t soundLevel;         // +0x180
};

uint8_t TESFile_GetTESForm(TESFile* file);
void    TESForm_LoadForm(BGSProjectile* form, TESFile* file);
void    TESForm_SetInitialized(BGSProjectile* form, uint32_t value);
int32_t TESFile_GetTESChunk(TESFile* file);
bool    TESFile_NextChunk(TESFile* file);
bool    TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    TESForm_LoadData(BGSProjectile* form, TESFile* file, void* buffer, uint32_t size);
void    TESForm_LoadVMData(BGSProjectile* form, TESFile* file);
void    TESForm_LoadSoundTagComponent(BGSProjectile* form, TESFile* file);
void    MemoryManager_AutoScrapBuffer_ctor_uint64(ScrapBuffer* buffer, uint64_t size, uint32_t align);
void    MemoryManager_AutoScrapBuffer_dtor(ScrapBuffer* buffer);
void    TESFullName_LoadFullNameChunk(void* fullName, TESFile* file);
void    TESModel_LoadModelChunk(void* model, TESFile* file);
void    TESModel_LoadModelChildDataChunk(ProjectileModel* model, TESFile* file);
void    BGSDestructibleObjectForm_LoadChunk(void* destructible, TESFile* file);
void    BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void    BSStreamer_ScrapAllocator_Allocate(ChunkStream* stream);
void    BSStreamer_ScrapAllocator_Free(ChunkStream* stream);
void    BGSProjectileData_LoadFrom(ProjectileData* data, ChunkStream* stream);

bool BGSProjectile::Load(TESFile* file)
{
    if (TESFile_GetTESForm(file) != 0x33)
        return false;
    InitDefaults();
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, 0);
    int32_t chunk = TESFile_GetTESChunk(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'ATAD':
                if (file->version < 0x2f) {
                    ProjectileDataOld old;
                    TESForm_LoadData(this, file, &old, 0x88);
                    data.flags = old.flags;
                    data.f04 = old.f04;
                    data.f08 = old.f08;
                    data.f0c = old.f0c;
                    data.q10 = old.q10;
                    data.q18 = old.q18;
                    data.f20 = old.f24;
                    data.f24 = old.f28;
                    data.q28 = old.q30;
                    data.q30 = old.q38;
                    data.f38 = old.f40;
                    data.f3c = old.f44;
                    data.f40 = old.f48;
                    data.q48 = old.q50;
                    data.q50 = old.q58;
                    data.q58 = old.q60;
                    data.f60 = old.f68;
                    data.f64 = old.f6c;
                    data.f68 = old.f70;
                    data.f6c = old.f74;
                    data.q70 = old.q78;
                    data.q78 = old.q80;
                    data.count = old.rate > 0.0f ? (uint8_t)(1.0f / old.rate) : 0;
                } else if (file->version < 0x3e) {
                    TESForm_LoadData(this, file, &data, 0x90);
                } else {
                    TESForm_LoadData(this, file, 0, 0);
                }
                break;
            case '2MAN':
                if (file->chunkSize)
                    TESModel_LoadModelChildDataChunk(&muzzleFlash, file);
                break;
            case '1MAN':
                {
                    uint32_t size = file->chunkSize;
                    if (size) {
                        ScrapBuffer buffer;
                        MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, size, 8);
                        char* text = buffer.data;
                        TESFile_GetChunkData_char(file, text);
                        muzzleFlash.SetModel(text);
                        MemoryManager_AutoScrapBuffer_dtor(&buffer);
                    }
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
            case 'MANV':
                {
                    uint32_t value;
                    TESFile_GetChunkData_uint(file, &value, 4);
                    soundLevel = value > 5 ? 1 : value;
                }
                break;
            case 'MAND':
                {
                    ChunkStream stream;
                    stream.size = file->chunkSize;
                    BSStreamer_ScrapAllocator_Allocate(&stream);
                    stream.cursor = stream.data;
                    stream.version = file->version;
                    if (TESFile_GetChunkData_uint(file, stream.data, stream.size))
                        BGSProjectileData_LoadFrom(&data, &stream);
                    BSStreamer_ScrapAllocator_Free(&stream);
                }
                break;
            case 'LLUF':
                TESFullName_LoadFullNameChunk(fullName, file);
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'TSED':
            case 'DTSD':
            case 'CMAD':
                BGSDestructibleObjectForm_LoadChunk(destructible, file);
                break;
            case 'LDOM':
            case 'TDOM':
                TESModel_LoadModelChunk(model, file);
                break;
            case 'PCTS':
                TESForm_LoadSoundTagComponent(this, file);
                break;
            }
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }
    return true;
}
}   // namespace ns_BGSProjectile_Load

// @f4 0x1402fa6c0
namespace ns_BGSProjectile_InitItemImpl {
class TESFile;
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned formFlags, formID;
  unsigned short changeFlags;
  unsigned char formType;
  bool initialized() const { return ((formFlags >> 3) & 1) != 0; }
};
class TESObjectLIGH : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSTextureSet : public TESForm {};
class BGSCollisionLayer : public TESForm {};
class BGSSoundDescriptorForm;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern BGSSoundDescriptorForm *BGSAudio_GetSoundDescriptor_uint(unsigned);
extern void TESForm_SetInitialized(TESForm *, bool);

class BGSProjectile;
struct BGSProjectileData {
  unsigned flags;
  float gravity, speed, range;
  TESObjectLIGH *light, *muzzleFlashLight;
  float explosionProximity, explosionTimer;
  BGSExplosion *explosionType;
  BGSSoundDescriptorForm *activeSoundLoop;
  float muzzleFlashDuration, fadeOutTime, force;
  BGSSoundDescriptorForm *countdownSound, *deactivateSound;
  TESObjectWEAP *defaultWeaponSource;
  float coneSpread, collisionRadius, lifetime, relaunchInterval;
  BGSTextureSet *decalData;
  BGSCollisionLayer *collisionLayer;
  BGSProjectile *vatsProjectile;
  bool hasExplosion() const { return ((flags >> 1) & 1) != 0; }
};
template<class T> inline T *lookupForm(unsigned id) {
  return dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
}
template<> inline BGSSoundDescriptorForm *lookupForm(unsigned id) {
  return BGSAudio_GetSoundDescriptor_uint(id);
}
template<class T> inline void linkForm(T *&field, TESForm *owner) {
  unsigned id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(field));
  if (id) {
    TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
    field = lookupForm<T>(id);
  }
}
class BGSProjectile : public TESForm {
public:
  char boundObjectAndComponents[0xa0];
  BGSProjectileData data;
  void InitItemImpl();
};
// src: RTTI and public projectile property layout
void BGSProjectile::InitItemImpl() {
  if (!initialized()) {
    linkForm(data.light, this);
    linkForm(data.muzzleFlashLight, this);
    linkForm(data.explosionType, this);
    linkForm(data.activeSoundLoop, this);
    linkForm(data.countdownSound, this);
    linkForm(data.deactivateSound, this);
    linkForm(data.defaultWeaponSource, this);
    linkForm(data.decalData, this);
    linkForm(data.collisionLayer, this);
    linkForm(data.vatsProjectile, this);
    if (!data.hasExplosion())
      data.explosionType = 0;
    unsigned type = data.flags & 0x7f0000;
    if (type != 0x100000 && type != 0x20000 && type != 0x10000 && type != 0x400000)
      data.collisionRadius = 0;
    TESForm_SetInitialized(this, true);
  }
}
}   // namespace ns_BGSProjectile_InitItemImpl

// @f4 0x1402faa10
namespace ns_BGSProjectile_ClearData {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x150];
    Base m_base;
};

void BGSProjectile_ClearData(Obj* self) { self->m_base.target(); }
}   // namespace ns_BGSProjectile_ClearData

// @f4 0x1402faa30
namespace ns_BGSProjectile_Clone3D {
struct Object;
struct Object2;
struct BGSProjectile;
struct TESObjectREFR;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(void*, Object*, unsigned char);
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual Object6* vf6();
    int m8; // +0x8
    uint8_t padc[0xfc];
    int m108; // +0x108
};

struct BGSProjectile
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void IsBoundAnimObject();
    virtual void GetWaterType();
    virtual void IsAutoCalc();
    virtual void SetAutoCalc();
    virtual void vf78();
    virtual void UnClone3D();
    virtual void IsMarker();
    virtual void IsOcclusionMarker();
    virtual void vf82();
    virtual void IncRef();
    virtual void DecRef();
    virtual void* LoadGraphics(void*);
};

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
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
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual unsigned char vf198(unsigned int);
    uint8_t pad8[0xc];
    int iFormID; // +0x14
    uint8_t pad18[0x1b0];
    void* m1c8; // +0x1c8
    uint8_t pad1d0[0x40];
    void* m210; // +0x210
};

struct Object5
{
    uint8_t pad0[0x360];
    int m360; // +0x360
};

struct Object6
{
    uint8_t pad0[0x108];
    __int64 m108; // +0x108
    uint8_t pad110[0x90];
    int m1a0; // +0x1a0
};


extern Object5* pSaveLoadGame;
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BSClonePools;
unsigned char TESDataHandler_IsFormIDCreated(void*, int);
void* BSClonePools_RequestClone(void*, void*, Object*);
void* TESBoundObject_CloneLoadedGraphics(void*, void*, void*, Object*, unsigned char);

void BGSProjectile_Clone3D(BGSProjectile* apThis, TESObjectREFR* apRequester, Object* arsp3d, unsigned char aDeepCopy)
{
    Object2* value;
    void* result;
    void* result2;
    unsigned char result3;
    unsigned char result4;
    void* result5;
    void* result6;
    Object6* result7;
    if (arsp3d->m0 != 0)
    {
        value = arsp3d->m0;
        arsp3d->m0 = 0;
        long count0 = _InterlockedDecrement((long*)&value->m8);
        if (count0 == 0)
        {
            result = value->vf1(apRequester, arsp3d, aDeepCopy);
        }
    }
    if (apRequester != 0)
    {
        result2 = apThis->LoadGraphics(apRequester);
        if (result2 != 0)
        {
            result3 = TESDataHandler_IsFormIDCreated(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apRequester->iFormID);
            if (result3 != 0)
            {
                if ((((unsigned int)pSaveLoadGame->m360 >> 1) & 1) == 0 && apRequester->m1c8 == 0)
                {
                    result4 = apRequester->vf198((unsigned int)pSaveLoadGame->m360 >> 1);
                    if (result4 == 0)
                    {
                        result5 = BSClonePools_RequestClone(BSTSingletonSDMBase_pinstanceS_BSClonePools, result2, arsp3d);
                        if (arsp3d->m0 == 0)
                        {
                            goto L_c2;
                        }
                        apRequester->m210 = result2;
                    }
                }
            }
        }
        if (arsp3d->m0 != 0)
        {
            goto L_e0;
        }
        L_c2: ;
        result6 = TESBoundObject_CloneLoadedGraphics(apThis, apRequester, result2, arsp3d, aDeepCopy);
    }
    if (arsp3d->m0 != 0)
    {
        L_e0: ;
        if ((((uint8_t)(((unsigned __int64)arsp3d->m0->m108) >> 14) & 1)) != 0)
        {
            result7 = (Object6*)arsp3d->m0->vf6();
            if (result7 != 0)
            {
                result7->m108 |= 0x8000;
                result7->m1a0 = 0x3f800000;
            }
        }
    }
}
}   // namespace ns_BGSProjectile_Clone3D

// @f4 0x1402fab60
namespace ns_BGSProjectile_UnClone3D {
void TESObject_UnClone3D(void*, void*);
void TESObject_ClearRequesterHandle(void*, void*);

void BGSProjectile_UnClone3D(void* apArg1, void* apArg2)
{
    TESObject_ClearRequesterHandle(apArg1, apArg2);
    if (apArg2 != 0)
    {
        TESObject_UnClone3D(apArg1, apArg2);
    }
}
}   // namespace ns_BGSProjectile_UnClone3D

// @f4 0x1402faba0
namespace ns_BGSProjectile_GetRicochetSound {
extern void* DefaultRicochetSound_DO_pForm;

void* BGSProjectile_GetRicochetSound()
{
    return DefaultRicochetSound_DO_pForm;
}
}   // namespace ns_BGSProjectile_GetRicochetSound

// @f4 0x1402fabb0
namespace ns_BGSProjectile_GetRelaunchInterval {
extern float fDefaultRelaunchInterval_uValue_str; // the default value

struct BGSProjectile_GetRelaunchInterval_Object
{
    uint8_t unk000[0x12c];
    float   value; // 0x12c
};

// Reasoned: the object's value, or the default without an object.
float BGSProjectile_GetRelaunchInterval(const BGSProjectile_GetRelaunchInterval_Object* object)
{
    if (object)
        return object->value;
    return fDefaultRelaunchInterval_uValue_str;
}
}   // namespace ns_BGSProjectile_GetRelaunchInterval

// @f4 0x1402fabd0
namespace ns_BGSProjectile_GetCollisionLayer {
struct BGSProjectile_GetCollisionLayer_Data
{
    uint8_t  unk00[0x38];
    uint32_t value; // 0x38
};

// Reasoned: the value of the data at 0x138, or 6 without data.
struct BGSProjectile_GetCollisionLayer_Object
{
    uint32_t BGSProjectile_GetCollisionLayer() const;

    uint8_t             unk000[0x138];
    BGSProjectile_GetCollisionLayer_Data* data; // 0x138
};

uint32_t BGSProjectile_GetCollisionLayer_Object::BGSProjectile_GetCollisionLayer() const
{
    if (data)
        return data->value;
    return 6;
}
}   // namespace ns_BGSProjectile_GetCollisionLayer

// @f4 0x1402fabf0
namespace ns_BGSProjectile_GetDefaultCollisionLayer {
// BGSProjectile_GetDefaultCollisionLayer: returns the constant 6.
// src: reasoned â€” immediate-return shape.
int BGSProjectile_GetDefaultCollisionLayer(void* self) { return 6; }
}   // namespace ns_BGSProjectile_GetDefaultCollisionLayer

// @f4 0x1402fac00
namespace ns_BGSProjectile_CollidesWithSmallTransparentLayer {
struct BGSProjectileData {
    enum { TypeMask = 0x7f0000, Missile = 1 << 16, Grenade = 2 << 16, Hitscan = 1 };
    uint32_t flags;
    uint32_t type() const { return flags & TypeMask; }
    bool hitscan() const { return (flags & Hitscan) != 0; }
    bool passesSmallTransparent() const { return (flags >> 9) & 1; }
};
class BGSProjectile {
    const BGSProjectileData& data() const {
        return *reinterpret_cast<const BGSProjectileData*>(reinterpret_cast<const char*>(this) + 0xc0);
    }
public:
    bool CollidesWithSmallTransparentLayer() const;
};

// src: PC_PDB_2019 0x1402fac00
bool BGSProjectile::CollidesWithSmallTransparentLayer() const {
    const BGSProjectileData& projectile = data();
    bool collides = true;
    if (projectile.type() != BGSProjectileData::Grenade && (projectile.type() != BGSProjectileData::Missile || projectile.hitscan() || projectile.passesSmallTransparent())) collides = false;
    return collides;
}
}   // namespace ns_BGSProjectile_CollidesWithSmallTransparentLayer

// @f4 0x1402fac40
namespace ns_BGSProjectile_SetFlag {
// Reasoned: sets or clears flag bits in the word at 0xc0.
struct BGSProjectile_SetFlag_Object
{
    void BGSProjectile_SetFlag(uint32_t mask, bool on);

    uint8_t  unk00[0xc0];
    uint32_t flags; // 0xc0
};

void BGSProjectile_SetFlag_Object::BGSProjectile_SetFlag(uint32_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_BGSProjectile_SetFlag

// @f4 0x1402fac60
namespace ns_BGSProjectile_GetProjectileRefFormType {
struct Object
{
    uint8_t unk00[0xc0];
    uint32_t flags;
};

int BGSProjectile_GetProjectileRefFormType(Object* object)
{
    int value = object->flags & 0x7f0000;
    int result;

    switch (value)
    {
    case 0x10000:
        result = 0x42;
        break;
    case 0x20000:
        result = 0x44;
        break;
    case 0x40000:
        result = 0x45;
        break;
    case 0x80000:
        result = 0x46;
        break;
    case 0x100000:
        result = 0x47;
        break;
    case 0x200000:
        result = 0x48;
        break;
    case 0x400000:
        result = 0x43;
        break;
    default:
        result = 0;
        break;
    }

    return result;
}
}   // namespace ns_BGSProjectile_GetProjectileRefFormType

// @f4 0x1402face0
namespace ns_BGSProjectile_UsesCollisionRadius {
unsigned char BGSProjectile_UsesCollisionRadius(unsigned int auiArg0)
{
	if ((unsigned int)auiArg0 != 0x10000)
	{
	if ((unsigned int)auiArg0 != 0x20000)
	{
	if ((unsigned int)auiArg0 != 0x100000)
	{
	if ((unsigned int)auiArg0 != 0x400000)
	{
	return 0;
	}
	}
	}
	}
	return 1;
}
}   // namespace ns_BGSProjectile_UsesCollisionRadius

// @f4 0x1402fad10
namespace ns_BGSProjectile_GetSoundLevelValue {
struct Object;

struct Object
{
	char pad00[0x180];
	unsigned int u180;
};

void AiFormulas_GetSoundLevelValue(unsigned int, float);

void BGSProjectile_GetSoundLevelValue(Object* apThis)
{
	AiFormulas_GetSoundLevelValue(apThis->u180, 1.0f);
}
}   // namespace ns_BGSProjectile_GetSoundLevelValue

// @f4 0x1402fb090
namespace ns_BGSProjectile_GetActivateText {
template <class CharT, int N>
class DynamicMemoryManagementPol
{
};

template <class CharT, int N, template <class, int> class AllocPol>
class BSStringT : public AllocPol<CharT, N>
{
public:
    CharT* pString;
    uint16_t sLen;
    uint16_t sMaxLen;

    int32_t SPrintF(const char* apFmt, ...);
};

class ExtraDataList
{
public:
    int16_t GetCount() const;
};

class Projectile
{
public:
    uint8_t pad00[0x260];
    uint64_t uiFlags;

    bool IsDisabled() const { return (uiFlags & 0x200) != 0; }
};

class TESObjectREFR
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v028(); virtual void v030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform(); virtual void IsBoundObject(); virtual void IsObject();
    virtual void IsMagicItem(); virtual void IsWater(); virtual void v190(); virtual void v198();
    virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy(); virtual void BelongsInGroup();
    virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual void GetFormEditorID(); virtual void SetFormEditorID();
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate();
    virtual void Activate(); virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame();
    virtual void GetObjectTemplate(); virtual void GetPreviewTransform(); virtual void GetSoundTagComponent(); virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl(); virtual void GetDesirability(); virtual void Predestroy(); virtual void PreModelLoaderQueueing();
    virtual void v260(); virtual void v268(); virtual void IsTalking(); virtual void ForceEditorLocation();
    virtual void Update3DPosition(); virtual void UpdateSoundCallBack(); virtual void SetDialoguewithPlayer(); virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS(); virtual void GetFullLODRef(); virtual void SetFullLODRef(); virtual void GetSequencer();
    virtual void QCanUpdateSync(); virtual void GetAllowPromoteToPersistent(); virtual void DoesFloat(); virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene(); virtual void SetCurrentScene(); virtual void UpdateInDialogue(); virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch(); virtual void StopCurrentDialogue(); virtual void FadeCurrentDialogue(); virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue(); virtual void SetActorCause(); virtual void GetActorCause(); virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound(); virtual void GetStartingAngle(); virtual void GetStartingLocation(); virtual void SetStartingPosition();
    virtual void UpdateRefLight(); virtual void RemoveItem(); virtual void AddWornOutfitImpl(); virtual void AddWornItem();
    virtual void v380(); virtual void v388(); virtual void SetEquipStateLocked(); virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot(); virtual void RemoveAllObjectsWorn(); virtual void PostRemoveWornObject(); virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags(); virtual void AdjustItemWeight(); virtual void AddObjecttoContainer(); virtual void GetLookingAtLocation();
    virtual void GetMagicCaster(); virtual void GetMagicTarget(); virtual void IsChild(); virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase(); virtual void GetFaceNodeSkinned(); virtual void GetFaceNode(); virtual void ClampToGround();
    virtual void DetachHavok(); virtual void InitHavok(); virtual void Load3D(); virtual void Release3DRelatedData();
    virtual void Set3D(); virtual void ShouldBackgroundClone(); virtual void IsReadyForAttach(); virtual void v458();
    virtual void v460(); virtual void GetFullyLoaded3D(); virtual void Is3rdPersonVisible(); virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel(); virtual void GetVisualsRace(); virtual void GetPhysicsTransform(); virtual void GetBoundMin();
    virtual void GetBoundMax(); virtual void GetBehaviorRootNameOverrides(); virtual void GetBehaviorRootNameReplacement(); virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized(); virtual void InitNonNPCAnimation(); virtual void CheckAndFixSkinAndBoneOrder(); virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading(); virtual void ShouldSaveAnimationOnSaving(); virtual void ShouldPerformRevert(); virtual void UpdateAnimation();
    virtual void CollectPickNodes(); virtual void v508(); virtual void v510(); virtual void GetCurrentBiped();
    virtual void SetBiped(); virtual void AttachWeapon(); virtual void RemoveWeapon(); virtual void CreateInventoryList();
    virtual void DestroyInventoryList(); virtual void SetRunsInLow(); virtual void SetObjectReference(); virtual void MoveHavok();
    virtual void GetLinearVelocity(); virtual void ApplyMovementDelta(); virtual void SetActionComplete(); virtual void SetMovementComplete();
    virtual void Disable(); virtual void ResetInventory(); virtual void GetCurrent3D(); virtual void v598();
    virtual void v5a0(); virtual void v5a8();
    virtual Projectile* AsProjectile();

    uint8_t pad08[0xf8];
    ExtraDataList* spExtraList;

    const char* GetDisplayFullName();
    bool IsCrimeToActivate();
};

struct BGSProjectileData
{
    uint32_t uiFlags;
};

class BGSProjectile
{
public:
    virtual ~BGSProjectile();
    uint8_t pad08[0xb8];
    BGSProjectileData Data;

    bool CanBeDisabled() const { return ((Data.uiFlags >> 5) & 1) != 0; }
    bool CanBePickedUp() const { return ((Data.uiFlags >> 6) & 1) != 0; }

    // src: PC_PDB_2019 0x1402fb090
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString);
};

extern const char* sDisarm_uValue_str;
extern const char* sTake_uValue_str;
extern const char* sSteal_uValue_str;
extern char str_s_s_i[];
extern char str_s_s_2[];

// src: PC_PDB_2019 0x1402fb090
bool BGSProjectile::GetActivateText(TESObjectREFR* apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol>& arstrResultString)
{
    int32_t iCount = apItemActivated ? apItemActivated->spExtraList->GetCount() : 0;
    Projectile* pProj = apItemActivated->AsProjectile();

    bool bResult = true;
    if (pProj && CanBeDisabled() && !pProj->IsDisabled())
    {
        arstrResultString.SPrintF(str_s_s_2, apItemActivated->GetDisplayFullName(), sDisarm_uValue_str);
    }
    else if (CanBePickedUp())
    {
        bool bCrime = apItemActivated->IsCrimeToActivate();
        if (iCount > 1)
        {
            arstrResultString.SPrintF(str_s_s_i, apItemActivated->GetDisplayFullName(), bCrime ? sSteal_uValue_str : sTake_uValue_str, iCount);
        }
        else
        {
            arstrResultString.SPrintF(str_s_s_2, apItemActivated->GetDisplayFullName(), bCrime ? sSteal_uValue_str : sTake_uValue_str);
        }
    }
    else
    {
        bResult = false;
    }

    return bResult;
}
}   // namespace ns_BGSProjectile_GetActivateText

// @f4 0x1402fb1a0
namespace ns_BGSProjectile_GetPreCloneCount {
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;                   // 0x00
    TBO_InstanceData* pInstanceData;    // 0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return (T*)pObject; }
    typename T::InstanceData* GetInstanceData() const { return (typename T::InstanceData*)pInstanceData; }
};

struct RangedData
{
    char pad00[0x2c];
    uint8_t ucNumProjectiles;           // 0x2c
};

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        char pad00[0x98];
        RangedData* pRangedData;  // 0x98
    };

    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    char pad00[0x198];
    InstanceData weaponData;            // 0x198
};

extern uint8_t TESObjectWEAP_ucDefaultNumProjectiles;           // default projectile count

class BGSProjectile
{
public:
    unsigned int GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP>& arSourceWeapon);

    char pad00[0xc0];
    uint32_t uiFlags;                   // 0xc0 (BGSProjectileData)
};

// src: PC_PDB_2019 0x1402fb1a0
unsigned int BGSProjectile::GetPreCloneCount(const BGSObjectInstanceT<TESObjectWEAP>& arSourceWeapon)
{
    TESObjectWEAP* weapon = arSourceWeapon.GetObject();
    if (!weapon || (uiFlags & 0x7f0000) == 0x80000)
        return 0;
    TESObjectWEAP::InstanceData* data = arSourceWeapon.GetInstanceData();
    uint8_t numProjectiles = TESObjectWEAP_ucDefaultNumProjectiles;
    RangedData* ranged = data ? data->pRangedData : 0;
    if (!ranged)
        ranged = weapon->weaponData.pRangedData;
    if (ranged)
        numProjectiles = ranged->ucNumProjectiles;
    unsigned int count = (unsigned int)(int64_t)(weapon->GetShotsPerSecond(data) * (float)numProjectiles);
    if (count > 16)
        return 16;
    return count < 1 ? 1 : count;
}
}   // namespace ns_BGSProjectile_GetPreCloneCount

// @f4 0x1402fb240
namespace ns_BGSProjectile_QueueModelsImpl {
struct VirtualTarget {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38(void* argument, uint32_t count, void* tag, uint64_t reserved);
};

struct CallbackHost {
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    VirtualTarget unkc0;
};

struct Node {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    CallbackHost* unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
};

struct KeySlot {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct CallArg {
    uint32_t value;
    uint32_t reserved;
    uint8_t flags;
};

uint32_t TES_GetLODMult(Node* node);
void** BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(void* argument);
void TESModelDB_TESQueuedHandles_AddRequest(void* target, void* key, CallArg* arg);

void BGSProjectile_QueueModelsImpl(Node* object, void* argument, uint32_t count, void* tag)
{
    Node* node = object;
    Node* previous = node - 1;
    void* key = previous ? (void*)((KeySlot*)node - 1) : 0;

    CallArg arg;
    arg.value = TES_GetLODMult(previous);
    arg.reserved = 0;
    arg.flags = (arg.flags & 0xfd) | 0x3d;

    void** manager = BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(argument);
    TESModelDB_TESQueuedHandles_AddRequest(*manager, key, &arg);

    arg.value = 3;
    arg.reserved = 0;
    arg.flags = (arg.flags & 0xfd) | 0x3d;

    manager = BSAutoQueuedResourceCollection_operator_arrow_AnimationSystemUtils(argument);
    TESModelDB_TESQueuedHandles_AddRequest(*manager, node + 1, &arg);

    CallbackHost* host = node->unk40;
    if (host)
        host->unkc0.unk38(argument, count, tag, 0);
}
}   // namespace ns_BGSProjectile_QueueModelsImpl

// @f4 0x1402fb340
namespace ns_BGSProjectile_lambda_733ac7e1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProjectile_lambda_733ac7e1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProjectile_lambda_733ac7e1_operator_call

// @f4 0x1402fb3c0
namespace ns_BGSProjectile_lambda_57ee0ef9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSProjectile_lambda_57ee0ef9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSProjectile_lambda_57ee0ef9_operator_call

// @f4 0x1402fb450
namespace ns_BGSProjectile_lambda_a9e1024e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProjectile_lambda_a9e1024e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProjectile_lambda_a9e1024e_operator_call

// @f4 0x1402fb4a0
namespace ns_BGSProjectile_lambda_a9e1024e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProjectile_lambda_a9e1024e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProjectile_lambda_a9e1024e_helper_func_cdecl

// @f4 0x1402fb520
namespace ns_BGSProjectile_lambda_2a3b83db_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSProjectile_lambda_2a3b83db_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSProjectile_lambda_2a3b83db_operator_call

// @f4 0x1402fb540
namespace ns_BGSProjectile_lambda_2a3b83db_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProjectile_lambda_2a3b83db_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProjectile_lambda_2a3b83db_helper_func_cdecl

// @f4 0x1402fb670
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED")
namespace ns_TESForm_InitItemTT_BGSCollisionLayer {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED
#define F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED
class BGSCollisionLayer : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSCollisionLayer(FormReference<BGSCollisionLayer>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSCollisionLayer*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSCollisionLayer
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSCollisionLayer_DEFINED")

// @f4 0x1402fb6f0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectWEAP_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectWEAP {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectWEAP_DEFINED
#define F4_FORM_REFERENCE_TESObjectWEAP_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectWEAP(FormReference<TESObjectWEAP>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectWEAP*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectWEAP
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectWEAP_DEFINED")

// @f4 0x1402fb770
namespace ns_ConcreteFormFactory_BGSProjectile_51_ctor {
class BGSProjectile;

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
ConcreteFormFactory<BGSProjectile, 51>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(51, this);
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_ctor

// @f4 0x1402fb7e0
namespace ns_ConcreteFormFactory_BGSProjectile_51_dtor {
class BGSProjectile;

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
ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(51);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_dtor

// @f4 0x1402fb840
namespace ns_TESForm_DefaultFormIDResolver_BGSCollisionLayer_operator_call {
// Looks up a form by its form ID and casts it to BGSCollisionLayer.

class BGSCollisionLayer : public TESForm
{
public:
    virtual ~BGSCollisionLayer();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

BGSCollisionLayer* TESForm_DefaultFormIDResolver_BGSCollisionLayer_operator_call(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<BGSCollisionLayer*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSCollisionLayer_operator_call

// @f4 0x1402fb870
namespace ns_TESForm_DefaultFormIDResolver_TESObjectWEAP_operator_call {
// Looks up a form by its form ID and casts it to TESObjectWEAP.


TESForm* TESForm_GetFormByNumericID(uint32_t formID);

TESObjectWEAP* TESForm_DefaultFormIDResolver_TESObjectWEAP_operator_call(void* context, const uint32_t* formID)
{
    (void)context;
    return dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectWEAP_operator_call

// @f4 0x1402fb8d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSProjectile_51_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSProjectile;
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

ConcreteFormFactory<BGSProjectile, 51>* ConcreteFormFactory_BGSProjectile_51_scalar_deleting_dtor(ConcreteFormFactory<BGSProjectile, 51>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402fb940
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSProjectile;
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

ConcreteFormFactory<BGSProjectile, 51>* ConcreteObjectFormFactory_BGSProjectile_51_32_6_scalar_deleting_dtor(ConcreteFormFactory<BGSProjectile, 51>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSProjectile, 51>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1402fb9b0
namespace ns_BGSProjectile_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProjectile_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProjectile_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSProjectile_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProjectile_scalar_deleting_dtor

// @f4 0x1402fbab0
namespace ns_ConcreteFormFactory_BGSProjectile_51_Create {
class MemoryManager;
class BGSProjectile;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSProjectile* BGSProjectile_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSProjectile, static_cast<ENUM_FORM_ID>(51)> {
public:
    virtual BGSProjectile* Create();
};

// src: RTTI identifies the form factory specialization.
BGSProjectile* ConcreteFormFactory<BGSProjectile, static_cast<ENUM_FORM_ID>(51)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x188;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return BGSProjectile_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_Create

// @f4 0x1402fbb10
namespace ns_ConcreteFormFactory_BGSProjectile_51_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSProjectile factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSProjectileFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x33);
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_GetFormID

// @f4 0x1402fbb20
namespace ns_ConcreteFormFactory_BGSProjectile_51_GetFormName {
class BGSProjectileFactory
{
public:
    virtual ~BGSProjectileFactory();
    virtual const char* ConcreteFormFactory_BGSProjectile_51_GetFormName() const;

private:
    const char* formName;
};

const char* BGSProjectileFactory::ConcreteFormFactory_BGSProjectile_51_GetFormName() const
{
    return formName;
}
}   // namespace ns_ConcreteFormFactory_BGSProjectile_51_GetFormName

// @f4 0x1402fbb30
namespace ns_BGSProjectile_GetHasExplosion {
// Reasoned: bit 1 of the flags at 0xc0.
struct BGSProjectile_GetHasExplosion_Object
{
    bool BGSProjectile_GetHasExplosion() const;
    bool IsBit1() const { return bit1 ? true : false; }

    uint8_t  unk00[0xc0];
    uint32_t bit0 : 1; // 0xc0
    uint32_t bit1 : 1;
    uint32_t unkHigh : 30;
};

bool BGSProjectile_GetHasExplosion_Object::BGSProjectile_GetHasExplosion() const
{
    return IsBit1();
}
}   // namespace ns_BGSProjectile_GetHasExplosion

// @f4 0x1402fbb40
namespace ns_BGSProjectile_GetHitScan {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    unsigned char unk6c;
    unsigned char unk6d;
    unsigned char unk6e;
    unsigned char unk6f;
    unsigned char unk70;
    unsigned char unk71;
    unsigned char unk72;
    unsigned char unk73;
    unsigned char unk74;
    unsigned char unk75;
    unsigned char unk76;
    unsigned char unk77;
    unsigned char unk78;
    unsigned char unk79;
    unsigned char unk7a;
    unsigned char unk7b;
    unsigned char unk7c;
    unsigned char unk7d;
    unsigned char unk7e;
    unsigned char unk7f;
    unsigned char unk80;
    unsigned char unk81;
    unsigned char unk82;
    unsigned char unk83;
    unsigned char unk84;
    unsigned char unk85;
    unsigned char unk86;
    unsigned char unk87;
    unsigned char unk88;
    unsigned char unk89;
    unsigned char unk8a;
    unsigned char unk8b;
    unsigned char unk8c;
    unsigned char unk8d;
    unsigned char unk8e;
    unsigned char unk8f;
    unsigned char unk90;
    unsigned char unk91;
    unsigned char unk92;
    unsigned char unk93;
    unsigned char unk94;
    unsigned char unk95;
    unsigned char unk96;
    unsigned char unk97;
    unsigned char unk98;
    unsigned char unk99;
    unsigned char unk9a;
    unsigned char unk9b;
    unsigned char unk9c;
    unsigned char unk9d;
    unsigned char unk9e;
    unsigned char unk9f;
    unsigned char unka0;
    unsigned char unka1;
    unsigned char unka2;
    unsigned char unka3;
    unsigned char unka4;
    unsigned char unka5;
    unsigned char unka6;
    unsigned char unka7;
    unsigned char unka8;
    unsigned char unka9;
    unsigned char unkaa;
    unsigned char unkab;
    unsigned char unkac;
    unsigned char unkad;
    unsigned char unkae;
    unsigned char unkaf;
    unsigned char unkb0;
    unsigned char unkb1;
    unsigned char unkb2;
    unsigned char unkb3;
    unsigned char unkb4;
    unsigned char unkb5;
    unsigned char unkb6;
    unsigned char unkb7;
    unsigned char unkb8;
    unsigned char unkb9;
    unsigned char unkba;
    unsigned char unkbb;
    unsigned char unkbc;
    unsigned char unkbd;
    unsigned char unkbe;
    unsigned char unkbf;
    bool flag : 1;
};
bool BGSProjectile_GetHitScan(const Record* record)
{
    return record->flag;
}
}   // namespace ns_BGSProjectile_GetHitScan

// @f4 0x1402fbb50
namespace ns_TESObjectWEAP_GetNumProjectiles {
struct Arg1;
struct Type1_98;
struct Object;
struct Type3_230;

struct Arg1
{
	char pad00[0x98];
	Type1_98* p98;
};

struct Type1_98
{
	char pad00[0x2c];
	unsigned char u2c;
};

struct Object
{
	char pad00[0x230];
	Type3_230* p230;
};

struct Type3_230
{
	char pad00[0x2c];
	unsigned char u2c;
};

extern unsigned char TESObjectWEAP_ucDefaultNumProjectiles;

unsigned int TESObjectWEAP_GetNumProjectiles(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	Type1_98* p982 = apArg1->p98;
	if (p982)
	{
	return p982->u2c;
	}
	}
	if (apThis->p230)
	{
	return apThis->p230->u2c;
	}
	return TESObjectWEAP_ucDefaultNumProjectiles;
}
}   // namespace ns_TESObjectWEAP_GetNumProjectiles

// @f4 0x1402fbb80
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSProjectile factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSProjectileFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectCategory

// @f4 0x1402fbb90
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectName

// @f4 0x1402fbba0
namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSProjectile factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(32);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSProjectile_51_32_6_GetObjectType

// @f4 0x1402fbbb0
namespace ns_BGSProjectile_GetPassThroughSmTransp {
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
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int flags;
};
unsigned char BGSProjectile_GetPassThroughSmTransp(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 9);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_BGSProjectile_GetPassThroughSmTransp

// @f4 0x1402fbbc0
namespace ns_BGSProjectile_GetSoundLevel {
struct Obj {
    char m_pad[0x180];
    int m_value;
};

int BGSProjectile_GetSoundLevel(Obj* self) { return self->m_value; }
}   // namespace ns_BGSProjectile_GetSoundLevel

// @f4 0x1402fbbd0
namespace ns_Projectile_IsFlagSet {
// Projectile_IsFlagSet: true when any of the given flag bits is set in the 64-bit flags at offset 0x260.  src: reasoned name (placeholder kept)
bool Projectile_IsFlagSet(char* self, uint64_t mask)
{
    return (*(uint64_t *)&((fields::Projectile *)self)->uiFlags & mask) != 0;
}
}   // namespace ns_Projectile_IsFlagSet

// @f4 0x1402fbbe0
namespace ns_Projectile_QAmmoSource {
struct Obj {
    char m_pad_0x0[0x248];
    void* m_value;
};

void* Projectile_QAmmoSource(Obj* self) { return self->m_value; }
}   // namespace ns_Projectile_QAmmoSource

// @f4 0x1402fbbf0
namespace ns_BGSCollisionLayer_QCollisionIdx {
struct UnknownRecord
{
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    __int64 unk18;
    __int64 unk20;
    __int64 unk28;
    __int64 unk30;
    int unk38;
};
int BGSCollisionLayer_QCollisionIdx(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_BGSCollisionLayer_QCollisionIdx

// @f4 0x1402fbc00
namespace ns_BGSProjectile_QCollisionLayer {
uintptr_t BGSProjectile_QCollisionLayer(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const uintptr_t*>(data + 0x138);
}
}   // namespace ns_BGSProjectile_QCollisionLayer

// @f4 0x1402fbc10
namespace ns_BGSProjectile_QRelaunchInterval {
struct Obj {
    char m_pad_0x0[0x12c];
    float m_value;
};

float BGSProjectile_QRelaunchInterval(Obj* self) { return self->m_value; }
}   // namespace ns_BGSProjectile_QRelaunchInterval

// @f4 0x1402fbc20
namespace ns_Projectile_QSpell {
struct Obj {
    char m_pad_0x0[0x1c8];
    void* m_value;
};

void* Projectile_QSpell(Obj* self) { return self->m_value; }
}   // namespace ns_Projectile_QSpell

// @f4 0x1402fbc30
namespace ns_Projectile_SetClonePoolKey {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

void Projectile_SetClonePoolKey(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_Projectile_SetClonePoolKey

// @f4 0x1402fbc40
namespace ns_BGSProjectile_SetExplosion {
struct Obj {
    char m_pad_0x0[0xe8];
    void* m_value;
};

void BGSProjectile_SetExplosion(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_BGSProjectile_SetExplosion

// @f4 0x1429c22e0
namespace ns_init_DEG_15_BGSProjectile {
extern float DEG_1_BGSProjectile;
extern float real_41700000;
extern float DEG_15_BGSProjectile;

void init_DEG_15_BGSProjectile()
{
	DEG_15_BGSProjectile = real_41700000 * DEG_1_BGSProjectile;
}
}   // namespace ns_init_DEG_15_BGSProjectile

// @f4 0x1429c2300
namespace ns_init_DEG_1_BGSProjectile {
extern float DEG_TO_RAD_BGSProjectile;
extern float DEG_1_BGSProjectile;

void init_DEG_1_BGSProjectile()
{
    DEG_1_BGSProjectile = DEG_TO_RAD_BGSProjectile;
}
}   // namespace ns_init_DEG_1_BGSProjectile

// @f4 0x1429c2320
namespace ns_init_DefaultRicochetSound_DO {
extern unsigned char DefaultRicochetSound_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DefaultRicochetSound_DO();

void init_DefaultRicochetSound_DO()
{
    BGSDefaultObject_ctor(DefaultRicochetSound_DO, "DefaultRicochetSound_DO", 0x84, "Default sound played when a projectile ricochets.");
    atexit_atonexit(atexit_DefaultRicochetSound_DO);
}
}   // namespace ns_init_DefaultRicochetSound_DO

// @f4 0x1429c2360
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProjectile {
extern unsigned char EmptyIdentifierSC_BGSProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProjectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProjectile

// @f4 0x1429c2530
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProjectile {
extern float fHk2BSScaleSC_BGSProjectile;
extern float fBS2HkScaleSC_BGSProjectile;

float init_bhkConvert_fBS2HkScaleSC_BGSProjectile()
{
    fBS2HkScaleSC_BGSProjectile = 1.0f / fHk2BSScaleSC_BGSProjectile;
    return 1.0f / fHk2BSScaleSC_BGSProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProjectile

// @f4 0x1429c25c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProjectile {
extern float DEG_15_BGSProjectile;
extern float fMaxAngleToConsiderForwardC_BGSProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProjectile()
{
    fMaxAngleToConsiderForwardC_BGSProjectile = DEG_15_BGSProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProjectile

// @f4 0x1429c25e0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProjectile {
extern float DEG_1_BGSProjectile;
extern float fSmallAngleS_BGSProjectile;

void init_Movement_Constants_fSmallAngleS_BGSProjectile()
{
    fSmallAngleS_BGSProjectile = DEG_1_BGSProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProjectile

// @f4 0x1429c2600
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProjectile {
extern float DEG_1_BGSProjectile;
extern float fSmallAngleSpeedS_BGSProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProjectile()
{
    fSmallAngleSpeedS_BGSProjectile = DEG_1_BGSProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProjectile

// @f4 0x1429c2620
namespace ns_init_sProjectileFactory {
extern void* sProjectileFactory;
extern void* ConcreteObjectFormFactory_BGSProjectile_51_32_6_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sProjectileFactory();
int atexit_atonexit(void (*apFunc)());

void init_sProjectileFactory()
{
	IFormFactory_RegisterFormFactory(0x33, &sProjectileFactory);
	sProjectileFactory = ConcreteObjectFormFactory_BGSProjectile_51_32_6_vftable;
	atexit_atonexit(atexit_sProjectileFactory);
}
}   // namespace ns_init_sProjectileFactory

// @f4 0x1429c2650
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProjectile {
extern "C" float fBS2HkScaleSC_BGSProjectile;
extern "C" float vBS2HkScaleSC_BGSProjectile;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSProjectile;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSProjectile;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSProjectile()
{
    float v = fBS2HkScaleSC_BGSProjectile;
    vBS2HkScaleSC_BGSProjectile = v;
    vBS2HkScaleSC_m128_f32_1_BGSProjectile = v;
    vBS2HkScaleSC_m128_f32_2_BGSProjectile = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProjectile

// @f4 0x1429c2680
extern "C" float fHk2BSScaleSC_BGSProjectile;
extern "C" float vHk2BSScaleSC_BGSProjectile;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSProjectile;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSProjectile;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSProjectile()
{
    float v = fHk2BSScaleSC_BGSProjectile;
    vHk2BSScaleSC_BGSProjectile = v;
    vHk2BSScaleSC_m128_f32_1_BGSProjectile = v;
    vHk2BSScaleSC_m128_f32_2_BGSProjectile = v;
}

// @f4 0x142b63400
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProjectile {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProjectile()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProjectile

// @f4 0x142b63490
namespace ns_atexit_DefaultRicochetSound_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultRicochetSound_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_DefaultRicochetSound_DO() { BGSDefaultObject_dtor(&DefaultRicochetSound_DO); }
}   // namespace ns_atexit_DefaultRicochetSound_DO
