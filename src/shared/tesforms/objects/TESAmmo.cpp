// Functions of shared/tesforms/objects/TESAmmo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <cstdint>

// @f4 0x14030c560
namespace ns_TESAmmo_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESAmmo_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESAmmo_lambda_3763db3e_ctor

// @f4 0x14030c580
namespace ns_TESAmmo_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESAmmo_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESAmmo_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESAmmo_lambda_3763db3e_operator_call

// @f4 0x14030c5c0
namespace ns_TESAmmo_lambda_b4f61d57_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESAmmo_lambda_b4f61d57_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESAmmo_lambda_b4f61d57_ctor

// @f4 0x14030c5e0
namespace ns_TESAmmo_lambda_b4f61d57_operator_call {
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

int TESAmmo_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_TESAmmo_lambda_b4f61d57_operator_call

// @f4 0x14030c640
namespace ns_TESAmmo_lambda_8070c6ed_operator_call {
// TESAmmo_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t TESAmmo_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESAmmo_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_TESAmmo_lambda_8070c6ed_operator_call

// @f4 0x14030c880
namespace ns_TESAmmo_dtor {
extern uint8_t BaseFormComponent_vftable[];
extern uint8_t TESAmmo_vftable_TESBoundObject[];
extern uint8_t TESAmmo_vftable_TESFullName[];
extern uint8_t TESAmmo_vftable_BGSModelMaterialSwap[];
extern uint8_t TESAmmo_vftable_TESIcon[];
extern uint8_t TESAmmo_vftable_BGSMessageIcon[];
extern uint8_t TESAmmo_vftable_TESValueForm[];
extern uint8_t TESAmmo_vftable_BGSDestructibleObjectForm[];
extern uint8_t TESAmmo_vftable_BGSPickupPutdownSounds[];
extern uint8_t TESAmmo_vftable_TESDescription[];
extern uint8_t TESAmmo_vftable_BaseFormComponent[];
extern uint8_t TESAmmo_vftable_IKeywordFormBase[];
extern uint8_t TESAmmo_vftable_TESWeightForm[];
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void BGSMessageIcon_dtor(uint64_t);
extern void BGSPickupPutdownSounds_dtor(uint64_t);
extern void TESModel_dtor(uint64_t);
extern void TESTexture_dtor(uint64_t);
extern void TESValueForm_dtor(uint64_t);
extern void TESWeightForm_dtor(uint64_t);
extern void TESBoundObject_dtor(uint64_t);
extern void BSFixedStringCS_dtor(uint64_t);

void TESAmmo_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESBoundObject);
  argument1[0xd] = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESFullName);
  argument1[0xf] = reinterpret_cast<uint64_t>(TESAmmo_vftable_BGSModelMaterialSwap);
  argument1[0x17] = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESIcon);
  argument1[0x19] = reinterpret_cast<uint64_t>(TESAmmo_vftable_BGSMessageIcon);
  argument1[0x1c] = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESValueForm);
  argument1[0x1e] = reinterpret_cast<uint64_t>(TESAmmo_vftable_BGSDestructibleObjectForm);
  argument1[0x20] = reinterpret_cast<uint64_t>(TESAmmo_vftable_BGSPickupPutdownSounds);
  argument1[0x23] = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESDescription);
  argument1[0x26] = reinterpret_cast<uint64_t>(TESAmmo_vftable_BaseFormComponent);
  argument1[0x27] = reinterpret_cast<uint64_t>(TESAmmo_vftable_IKeywordFormBase);
  argument1[0x2a] = reinterpret_cast<uint64_t>(TESAmmo_vftable_TESWeightForm);
  TESModel_dtor((uint64_t)(argument1 + 0x30));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0x2f));
  TESWeightForm_dtor((uint64_t)(argument1 + 0x2a));
  BGSKeywordForm_dtor((uint64_t)(argument1 + 0x26));
  argument1[0x23] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSPickupPutdownSounds_dtor((uint64_t)(argument1 + 0x20));
  BGSDestructibleObjectForm_dtor((uint64_t)(argument1 + 0x1e));
  TESValueForm_dtor((uint64_t)(argument1 + 0x1c));
  BGSMessageIcon_dtor((uint64_t)(argument1 + 0x19));
  TESTexture_dtor((uint64_t)(argument1 + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(argument1 + 0xf));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESBoundObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_TESAmmo_dtor

// @f4 0x14030ca10
namespace ns_TESAmmo_InitializeData {
extern "C" void BGSLocalizedString_SetString(void* p, int zero);

struct Blk {
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; void* f30; void* f38;
};

struct LocalCb {
    virtual void s0() {}
    virtual void s1() {}
    virtual void invoke() {}
};

struct Self {
    Blk b0, b1, b2, b3, b4, b5, b6;
};

void TESAmmo_InitializeData(Self* self)
{
    self->b5.f20 = nullptr;
    self->b5.f28 = nullptr;
    self->b5.f30 = nullptr;
    BGSLocalizedString_SetString(&self->b5.f38, 0);
    ((LocalCb*)((char*)self + 0x180))->invoke();
}
}   // namespace ns_TESAmmo_InitializeData

// @f4 0x14030ca60
namespace ns_TESAmmo_Load {
struct PluginFile
{
    int32_t lastError;
    PluginFile* parent;
    unsigned char threadFileMap[0x30];
    void* pageCache;
    void* lockedFile;
    void* file;
    void* formUserDataBits;
    void* formVersionBits;
    void* formIDBits;
    char filename[260];
    char directory[260];
    char* buffer;
    uint32_t bufferCapacity;
    uint32_t firstCellOffset;
    uint32_t currentCellOffset;
    void* currentCell;
    uint32_t currentReferenceOffset;
    uint32_t formType;
    uint32_t formSize;
    uint32_t formFlags;
    uint32_t formID;
    uint32_t versionControl;
    uint16_t formVersion;
    uint16_t versionControlRevision;
    uint32_t chunkType;
    uint32_t chunkSize;
};

struct ScratchChunk
{
    void* data;
};

struct FullNameComponent
{
    void** dispatch;
    const char* name;
};

struct DescriptionComponent
{
    void** dispatch;
    uint64_t descriptionOffset;
    uint64_t descriptionLength;
};

struct ModelComponent
{
    void** dispatch;
    const char* modelPath;
    void* textures;
    void* materials;
    void* alternateTextures;
    uint64_t materialSwap;
    uint64_t colorRemapIndex;
    float colorRemapScale;
};

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};


struct BoundAmmo : ObjectForm { char boundData[0x48]; };
struct Icon { void** dispatch; const char* path; };
struct MessageIcon { void** dispatch; const char* path; char iconData[0x18]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct EquipSounds { uint64_t pickup, drop; };
struct AmmoData { uint64_t projectile; unsigned health; unsigned char flags; float damage; };
struct AmmoRecord { unsigned projectile; unsigned char flags; float damage; unsigned health; };
struct Ammo : BoundAmmo, FullNameComponent, ModelComponent, Icon, MessageIcon, Destructible, EquipSounds, DescriptionComponent {
    char keywordData[0x30];
    AmmoData ammo;
    uint64_t shortName;
    ModelComponent casing;
    bool TESAmmo_Load(PluginFile*);
};
extern __declspec(thread) int32_t etMemContextS;
unsigned char TESFile_GetTESForm(PluginFile*);
void TESForm_LoadData(Ammo*,PluginFile*,void*,unsigned);
void TESModel_LoadModelChildDataChunk(ModelComponent*,PluginFile*);
void TESFile_GetChunkData_char(PluginFile*,void*);
void BGSLocalizedString_LoadChunk(void*,PluginFile*);
void TESTexture_LoadTextureChunk(Icon*,PluginFile*);
void BGSMessageIcon_LoadMessageIcon(MessageIcon*,PluginFile*);
void BGSKeywordForm_Load(void*,PluginFile*);
void BGSDestructibleObjectForm_LoadChunk(Destructible*,PluginFile*);
void TESForm_LoadForm(Ammo*, PluginFile*);
void TESForm_SetInitialized(Ammo*, bool);
int32_t TESFile_GetTESChunk(PluginFile*);
bool TESFile_NextChunk(PluginFile*);
bool TESFile_GetChunkData_uint(PluginFile*, void*, uint32_t);
void TESForm_LoadVMData(Ammo*, PluginFile*);
void TESDescription_LoadDescriptionData(DescriptionComponent*, PluginFile*);
void TESModel_LoadModelChunk(ModelComponent*, PluginFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, PluginFile*);
void BGSMod_Template_Items_Load(void*, PluginFile*);
void TESForm_LoadSoundTagComponent(Ammo*, PluginFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kDESC = 0x43534544,
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kFULL = 0x4c4c5546,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kMODS = 0x53444f4d,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kNAM2 = 0x324d414e,
    kNAM1 = 0x314d414e,
    kDAMC = 0x434d4144,
    kDSTD = 0x44545344,
    kDEST = 0x54534544,
    kICON = 0x4e4f4349,
    kMICO = 0x4f43494d,
    kKSIZ = 0x5a49534b,
    kYNAM = 0x4d414e59,
    kZNAM = 0x4d414e5a,
    kONAM = 0x4d414e4f,
    kDNAM = 0x4d414e44
};

struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool Ammo::TESAmmo_Load(PluginFile* file)
{
    if(TESFile_GetTESForm(file)!=44) return false;
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(file);


    typedef void (*ReadComponent)(Ammo*, PluginFile*);
    typedef void (*SetEditorID)(Ammo*, const char*);
    typedef void* (*GetObjectTemplate)(Ammo*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kDESC:
            TESDescription_LoadDescriptionData(static_cast<DescriptionComponent*>(this), file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            TESFile_GetChunkData_uint(file, &colorRemap, sizeof(colorRemap));
            static_cast<ModelComponent*>(this)->colorRemapScale = colorRemap;
            break;
        }
        case kMODD:
        case kMODL:
        case kMODT:
        case kMOSD:
            TESModel_LoadModelChunk(static_cast<ModelComponent*>(this), file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData_uint(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
        case kFULL:
            TESFullName_LoadFullNameChunk(static_cast<FullNameComponent*>(this), file);
            break;
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                BGSMod_Template_Items_Load(objectTemplate, file);
            break;
        }
        case kMODS: {
            uint32_t materialSwapID = 0;
            TESFile_GetChunkData_uint(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kDATA:
            if(file->formVersion<62) TESForm_LoadData(this,file,&ammo,24);
            else TESForm_LoadData(this,file,0,0);
            break;
        case kNAM2:
            if(file->chunkSize) TESModel_LoadModelChildDataChunk(&casing,file);
            break;
        case kNAM1:
            if(file->chunkSize) {
                ScratchChunk buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer,file->chunkSize,8);
                void* text=buffer.data;
                TESFile_GetChunkData_char(file,text);
                typedef void (*SetPath)(ModelComponent*,void*);
                reinterpret_cast<SetPath>(casing.dispatch[8])(&casing,text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
            }
            break;
        case kDAMC: case kDSTD: case kDEST:
            BGSDestructibleObjectForm_LoadChunk(static_cast<Destructible*>(this),file); break;
        case kICON: TESTexture_LoadTextureChunk(static_cast<Icon*>(this),file); break;
        case kMICO: BGSMessageIcon_LoadMessageIcon(static_cast<MessageIcon*>(this),file); break;
        case kKSIZ: BGSKeywordForm_Load(keywordData,file); break;
        case kYNAM: { unsigned id=0; TESFile_GetChunkData_uint(file,&id,4); pickup=id; break; }
        case kZNAM: { unsigned id=0; TESFile_GetChunkData_uint(file,&id,4); drop=id; break; }
        case kONAM: BGSLocalizedString_LoadChunk(&shortName,file); break;
        case kDNAM: {
            AmmoRecord record; record.projectile=0; record.flags=0; record.damage=0.f; record.health=0;
            TESFile_GetChunkData_uint(file,&record,sizeof(record));
            ammo.flags=record.flags;
            ammo.damage=record.damage;
            ammo.health=record.health;
            ammo.projectile=record.projectile;
            break;
        }
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    return true;
}
}   // namespace ns_TESAmmo_Load

// @f4 0x14030cfc0
namespace ns_TESAmmo_InitItemImpl {
uint64_t TESForm_SetInitialized(uint64_t, uint8_t);
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSProjectile_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void TESAmmo_InitItemImpl(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value61 >> 3)) & 1) != 0)) {
        const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg1 + 0x160);
        outputValue1 = value191;
        if (!(value191 == 0)) {
            const uint64_t callResult361 = TESForm_GetFile(arg1, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
            const uint32_t value541 = outputValue1;
            const uint64_t callResult581 = TESForm_GetFormByNumericID(value541);
            const uint64_t callResult901 = RTDynamicCast(callResult581, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSProjectile_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x160) = callResult901;
        }
        TESForm_SetInitialized(arg1, 1);
    }
}
}   // namespace ns_TESAmmo_InitItemImpl

// @f4 0x14030d040
namespace ns_TESAmmo_Clone3D {
class NiAVObject;

class NiNodeController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void v3c();
    virtual void Detach(NiAVObject* object);
};

class NiAVObject {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);

    uint8_t unk08[0x20];
    NiNodeController* controller;
};

struct ActorBase {
    uint8_t unk00[0x100];
    void* race;
};

extern BSFixedString FixedStrings_strAmmoSingle;
extern BSFixedString FixedStrings_strAmmoMultiple;
int16_t ExtraDataList_GetCount(void* race);
void bhkUtilFunctions_RecalcPhysicsSystem_NiAVObject_1(NiAVObject** root);
void bhkUtilFunctions_MoveFirstCollisionObjectToRoot(NiAVObject* root, void* unused);

struct ModelLoader {
    void TESBoundObject_Clone3D_bool(ActorBase* base, NiAVObject** root);
    void TESAmmo_Clone3D(ActorBase* base, NiAVObject** root);

    uint8_t unk00[0x16c];
    uint8_t flags;
};

// Finishes the loaded model and detaches the named sub-node.
void ModelLoader::TESAmmo_Clone3D(ActorBase* base, NiAVObject** root) {
    TESBoundObject_Clone3D_bool(base, root);
    if ((flags & 4) && *root) {
        NiAVObject* found = (*root)->GetObjectByName(base && ExtraDataList_GetCount(base->race) != 1 ? FixedStrings_strAmmoSingle : FixedStrings_strAmmoMultiple);
        if (found && found != *root) {
            found->controller->Detach(found);
            NiAVObject* object = *root;
            bhkUtilFunctions_RecalcPhysicsSystem_NiAVObject_1(&object);
        }
        bhkUtilFunctions_MoveFirstCollisionObjectToRoot(*root, 0);
    }
}
}   // namespace ns_TESAmmo_Clone3D

// @f4 0x14030d0f0
namespace ns_TESAmmo_GetDefaultKeyword {
// TESAmmo_GetDefaultKeyword: the pointer at +0x750 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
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
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    void*    value;  // 750
};

Inner* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void* TESAmmo_GetDefaultKeyword()
{
    return BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->value;
}
}   // namespace ns_TESAmmo_GetDefaultKeyword

// @f4 0x14030d110
namespace ns_TESAmmo_GetInventoryAmmoTotal {
class TESForm {
public:
    char formHeader[0x1a];
    unsigned char formType;
};
class TESBoundObject : public TESForm {};
class TESObjectREFR;
class TESAmmo : public TESBoundObject {
public:
    char components[0x160 - sizeof(TESBoundObject)];
    struct AMMO_DATA {
        void* projectile;
        unsigned int health;
    } data;
    static unsigned int GetInventoryAmmoTotal(TESObjectREFR& arRef, TESAmmo* apAmmo);
};
struct AmmoStackVisitor {
    unsigned int& total;
    TESAmmo*& ammo;
    float& healthMult;
};
class BGSInventoryItem;
extern const float real_3f800000;
bool BGSInventoryItem_ForEachStack_lambda_6d0ff646(const BGSInventoryItem*, const AmmoStackVisitor&);
class TESObjectREFR : public TESForm {
public:
    const BGSInventoryItem* GetInventoryItem(const TESBoundObject*) const;
    unsigned int GetInventoryObjectCount(const TESBoundObject*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(TESForm*, TBO_InstanceData*);
    void ReleaseInstanceData() {
        TBO_InstanceData* data = instanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
};
class BGSEntryPoint {
public:
    enum ENTRY_POINT { kModAmmoHealthMult = 125 };
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x14030d110
unsigned int TESAmmo::GetInventoryAmmoTotal(TESObjectREFR& arRef, TESAmmo* apAmmo)
{
    unsigned int uitotalAmmo = 0;
    if (apAmmo) {
        if (apAmmo->data.health > 0) {
            const BGSInventoryItem* item = arRef.GetInventoryItem(apAmmo);
            if (item) {
                Actor* actor = arRef.formType == 0x41 ? static_cast<Actor*>(&arRef) : nullptr;
                BGSObjectInstance ammoInstance(apAmmo, nullptr);
                float fammoHealthMult = real_3f800000;
                if (actor)
                    BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModAmmoHealthMult, actor, &ammoInstance, &fammoHealthMult);
                AmmoStackVisitor visitor = { uitotalAmmo, apAmmo, fammoHealthMult };
                BGSInventoryItem_ForEachStack_lambda_6d0ff646(item, visitor);
                ammoInstance.ReleaseInstanceData();
            }
        } else {
            uitotalAmmo = arRef.GetInventoryObjectCount(apAmmo);
        }
    }
    return uitotalAmmo;
}
}   // namespace ns_TESAmmo_GetInventoryAmmoTotal

// @f4 0x14030d220
namespace ns_TESAmmo_GetReloadsWithAmmoRef {
extern "C" {
    extern void* AmmoJunkJet_DO_pForm;
    extern void* AmmoSyringer_DO_pForm;
}

extern "C" bool TESAmmo_GetReloadsWithAmmoRef(void* self)
{
    if (self != nullptr)
    {
        if (self == AmmoJunkJet_DO_pForm || self == AmmoSyringer_DO_pForm)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_TESAmmo_GetReloadsWithAmmoRef

// @f4 0x14030d250
namespace ns_TESAmmo_SaveGame {
// Saves an ammunition form for a save game: the form's own state, then its value component.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; the bases and their offsets after CommonLibF4
// TESBoundObjects.h and FormComponents.h.
class BGSSaveFormBuffer;

class TESForm
{
public:
    virtual ~TESForm();
    void SaveGame(BGSSaveFormBuffer* buffer);   // TESForm::SaveGame (src: CommonLibF4 TESForms.h, slot 11)

    unsigned char unknown008[0x18];
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

class TESFullName
{
public:
    virtual ~TESFullName();

    unsigned char unknown008[0x8];
};

class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();

    unsigned char unknown008[0x38];
};

class TESIcon
{
public:
    virtual ~TESIcon();

    unsigned char unknown008[0x8];
};

class BGSMessageIcon
{
public:
    virtual ~BGSMessageIcon();

    unsigned char unknown008[0x10];
};

class TESValueForm
{
public:
    virtual ~TESValueForm();
    void SaveGame(BGSSaveFormBuffer* buffer);

    unsigned char unknown008[0x8];
};

// src: RTTI (TESAmmo)
class TESAmmo :
    public TESBoundObject,
    public TESFullName,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESValueForm
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);
};

void TESAmmo::SaveGame(BGSSaveFormBuffer* buffer)
{
    TESForm::SaveGame(buffer);
    TESValueForm::SaveGame(buffer);
}
}   // namespace ns_TESAmmo_SaveGame

// @f4 0x14030d290
namespace ns_TESAmmo_LoadGame {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0xe0.  src: reasoned name
struct Owner {
    char unknown000[0xe0];
    Member member;

    void TESAmmo_LoadGame(Arg* arg);
};

void TESForm_LoadGame(Owner* owner, Arg* arg);
void TESValueForm_LoadGame(Member* member, Arg* arg);

// Lets the object and then its member handle the argument.
void Owner::TESAmmo_LoadGame(Arg* arg)
{
    TESForm_LoadGame(this, arg);
    TESValueForm_LoadGame(&member, arg);
}
}   // namespace ns_TESAmmo_LoadGame

// @f4 0x14030d2d0
namespace ns_TESAmmo_HandleRemoveItemFromContainer {
extern "C" void ExtraDataList_RemoveExtra_uchar(void* self, uint8_t value);

struct Obj {
    uint8_t unk000[0x160];
    void* unk160;
};

struct Sub {
    uint8_t unk000[0xc0];
    uint32_t unk0c0;
};

struct Arg {
    uint8_t unk000[0x100];
    void* unk100;
};

extern "C" void TESAmmo_HandleRemoveItemFromContainer(Obj* self, Arg* arg)
{
    void* p = self->unk160;
    if (p != nullptr) {
        uint32_t ecx = reinterpret_cast<Sub*>(p)->unk0c0;
        uint32_t eax = ecx & 0x7f0000;
        if (eax == 0x400000) {
            ecx >>= 6;
            uint8_t cl = static_cast<uint8_t>(ecx);
            if ((cl & 1) != 0) {
                ExtraDataList_RemoveExtra_uchar(arg->unk100, 0x98);
            }
        }
    }
}
}   // namespace ns_TESAmmo_HandleRemoveItemFromContainer

// @f4 0x14030d320
namespace ns_TESAmmo_GetFilledSlotsImpl {
class TESAmmo;

unsigned int TESAmmo_GetFilledSlotsImpl(const TESAmmo*)
{
    return 0x28u;
}
}   // namespace ns_TESAmmo_GetFilledSlotsImpl

// @f4 0x14030d330
namespace ns_TESAmmo_GetDesirability {
float GamePlayFormulas_GetActorAmmoDesirability(uint16_t value); // a 16-bit value as a float

// Reasoned: the float at 0x170 rounded through a 16-bit integer.
struct TESAmmo_GetDesirability_Object
{
    float TESAmmo_GetDesirability() const;

    uint8_t unk000[0x170];
    float   value; // 0x170
};

float TESAmmo_GetDesirability_Object::TESAmmo_GetDesirability() const
{
    return GamePlayFormulas_GetActorAmmoDesirability((uint16_t)value);
}
}   // namespace ns_TESAmmo_GetDesirability

// @f4 0x14030d350
namespace ns_TESAmmo_ClearData {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x180];
    Base m_base;
};

void TESAmmo_ClearData(Obj* self) { self->m_base.target(); }
}   // namespace ns_TESAmmo_ClearData

// @f4 0x14030d370
namespace ns_TESAmmo_lambda_6d0ff646_ctor {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* TESAmmo_lambda_6d0ff646_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace ns_TESAmmo_lambda_6d0ff646_ctor

// @f4 0x14030d390
namespace ns_TESAmmo_lambda_6d0ff646_operator_call {
extern const float real_3f800000;  // 1.0f

class ExtraDataList {
public:
    float GetHealthPerc() const;
};

// Reasoned layout: only the member this lambda reads (the object's base value).
class TESBoundObject {
public:
    char pad000[0x168];
    unsigned int uiValue;  // 168
};

// src: PC_PDB_2019 (class name).  Reasoned layout: one stack of an inventory item.
struct InventoryStack {
    char pad00[0x18];
    ExtraDataList* pExtra;  // 18
    unsigned int uiCount;   // 20
};

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

// The closure: adds each stack's value, scaled by its health and a multiplier, to a running total.
struct lambda_6d0ff64618133919ea31a0498591426b {
    unsigned int& uiTotal;
    TESBoundObject*& pObject;
    float& fMult;

    BSContainer::ForEachResult operator()(const InventoryStack& arStack) const;
};

// src: PC_PDB_2019 0x14030d390
BSContainer::ForEachResult lambda_6d0ff64618133919ea31a0498591426b::operator()(const InventoryStack& arStack) const
{
    ExtraDataList* pExtra = arStack.pExtra;
    float fHealth = pExtra->GetHealthPerc();
    if (!(fHealth >= 0.0f))
        fHealth = real_3f800000;
    unsigned int uiValue = pObject->uiValue;
    uiTotal += (unsigned int)(((float)uiValue) * (arStack.uiCount * fHealth) * fMult);
    return BSContainer::kContinue;
}
}   // namespace ns_TESAmmo_lambda_6d0ff646_operator_call

// @f4 0x14030d420
namespace ns_TESAmmo_lambda_1bb8b0d9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESAmmo_lambda_1bb8b0d9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESAmmo_lambda_1bb8b0d9_operator_call

// @f4 0x14030d4a0
namespace ns_TESAmmo_lambda_08d59b5d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESAmmo_lambda_08d59b5d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESAmmo_lambda_08d59b5d_operator_call

// @f4 0x14030d530
namespace ns_TESAmmo_lambda_85fcba63_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESAmmo_lambda_85fcba63_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESAmmo_lambda_85fcba63_operator_call

// @f4 0x14030d580
namespace ns_TESAmmo_lambda_85fcba63_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESAmmo_lambda_85fcba63_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESAmmo_lambda_85fcba63_helper_func_cdecl

// @f4 0x14030d600
namespace ns_TESAmmo_lambda_15b03ed2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESAmmo_lambda_15b03ed2_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESAmmo_lambda_15b03ed2_operator_call

// @f4 0x14030d620
namespace ns_TESAmmo_lambda_15b03ed2_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESAmmo_lambda_15b03ed2_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESAmmo_lambda_15b03ed2_helper_func_cdecl

// @f4 0x14030d680
namespace ns_TESAmmo_lambda_2f1ad5b4_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void BSScrapArrayAllocator_Deallocate() throw();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray.
template <class T>
class Unknown_Array {
public:
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* Data() const { return static_cast<T*>(allocator.data); }

    Unknown_Iterator<T> begin() const
    {
        T* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<T>(first);
    }
    Unknown_Iterator<T> end() const
    {
        T* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<T>(last);
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    void Push(const T& item)
    {
        T value = item;
        uint32_t index = AddUninitialized();
        new (&Data()[index]) T(value);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

typedef Unknown_Array<uint32_t> Unknown_ValueArray;

void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(Unknown_ValueArray* array, const Unknown_ValueArray* other) throw();

// A key and the values gathered for it.
struct Unknown_Entry {
    Unknown_Entry(const Unknown_Entry& other) : key(other.key)
    {
        BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(&values, &other.values);
    }

    void* key;
    Unknown_ValueArray values;
};

class Unknown_EntryArray;

void BSTArray_ConstructDefaultItems_bhkUtilFunctions(Unknown_EntryArray* array, uint32_t index, uint32_t count);

// The entries, one per key.
class Unknown_EntryArray : public Unknown_Array<Unknown_Entry> {
};

// The event: a key and a value.
struct Unknown_Event {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* key;
    uint32_t value;
};

// Gathers the values of the events by key.
class Unknown {
public:
    uint32_t TESAmmo_lambda_2f1ad5b4_operator_call(const Unknown_Event* event);

    Unknown_EntryArray* entries;
};

// Adds the event's value to the values of its key, adding an entry for a new key.
uint32_t Unknown::TESAmmo_lambda_2f1ad5b4_operator_call(const Unknown_Event* event)
{
    void* key = event->key;
    if (key) {
        uint32_t index = 0xffffffff;
        uint32_t i = 0;
        for (Unknown_Entry entry : *entries) {
            if (entry.key == key) {
                index = i;
                break;
            }
            ++i;
        }
        if (index == 0xffffffff) {
            Unknown_EntryArray* array = entries;
            index = array->AddUninitialized();
            if (index != 0xffffffff) {
                BSTArray_ConstructDefaultItems_bhkUtilFunctions(array, index, 1);
            }
            entries->Data()[index].key = key;
        }
        Unknown_Entry& entry = entries->Data()[index];
        entry.values.Push(event->value);
    }
    return 0;
}
}   // namespace ns_TESAmmo_lambda_2f1ad5b4_operator_call

// @f4 0x14030d870
namespace ns_TESAmmo_lambda_ac199c06_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual __int64 s40(__int64);
    ~vc0() throw() {}
};

int TESAmmo_lambda_ad6e5855_operator_call(__int64, __int64);
int BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855(__int64, __int64);

static __forceinline void Help_1(__int64& v1009, __int64& a0, __int64& v1010, __int64& a1)
{
    v1009 = ((__int64)(a0));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a1))));
}

int TESAmmo_lambda_ac199c06_operator_call(__int64 a0, __int64 a1)
{
    int ret_p2;
    __int64 v1011;
    __int64 v1010;
    unsigned int v1113;
    struct { __int64 q[3]; } lframe;
    __int64 v1009;


    __int64 v1012;
    __int64 v1013;
    __int64 v1018;
    __declspec(align(8)) __int64 v_lh2;

    __int64 v1028;
    __declspec(align(8)) int v_lh1;
    __int64 v1029;
    __int64 v1030;

    unsigned int v1032;

    __int64 v1034;
    __int64 v1035;

    __int64 v1041;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1056;
    __int64 v1065;
    __int64 v1066;

    __int64 v1080;
    unsigned int v1081;
    unsigned int v1082;
    __int64 v1083;
    __int64 v1084;


    int v1091;
    int v1106;
    unsigned int v1109;

    {
        __int64& v1009_in1 = v1009;
        __int64& a0_in1 = a0;
        __int64& v1010_in1 = v1010;
        __int64& a1_in1 = a1;
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a1_in1))));
        v1009_in1 = ((__int64)(a0_in1));
        v1010_in1 = (__int64)(*(__int64*)((char*)((__int64)(a1_in1))));
    }
    v1011 = (__int64)((__int64)(a1));
    v1012 = (__int64)(*(__int64*)((char*)(v1010)));
    v1013 = (__int64)((__int64)(a1) + (__int64)8);
    v1018 = (__int64)((vc0*)(v1010))->s40((__int64)(v1013));
    v_lh2 = (__int64)(v1018);
    __int64 v1071;
    __int64 v1036;

    __int64 v1027;
    __int64 v1033;
    if (v1018 != (__int64)0) {
        __int64 v1086;
        __int64 v1031;
        __int64 v1085;
        v1027 = (__int64)(*(__int64*)((char*)(v1009)));
        *(unsigned char*)((char*)(v1027)) = (bool)((unsigned char)1);
        v1028 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v_lh1 = (unsigned int)((int)0);
        v1029 = (__int64)(v1028 + (__int64)8);
        if (v1028 != v1029) {
            do {
                v1030 = (__int64)(*(__int64*)((char*)(v1028)));
                v1031 = (__int64)((__int64)&v_lh1);
                v1032 = (unsigned int)((unsigned int)0);
                *(__int64*)((char*)((__int64)&lframe) + 8u) = (__int64)(v1031);
                v1033 = (__int64)((__int64)&v_lh2);
                *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1011);
                *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1033);
                if (v1030 != (__int64)0) {
                    v1034 = (__int64)(*(__int64*)((char*)(v1030) + 256));
                    if (v1034 != (__int64)0) {
                        v1035 = (__int64)(*(__int64*)((char*)(v1034)));
                        v1036 = (__int64)(v1034);
                        v1041 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1035) + 200)))((__int64)(v1036));
                        if (v1041 != (__int64)0) {
                            v1051 = (__int64)(v1034);
                            v1050 = (__int64)((__int64)&lframe);
                            v1056 = (int)TESAmmo_lambda_ad6e5855_operator_call((__int64)(v1050), (__int64)(v1051));
                            v1032 = (unsigned int)(v1056);
                        }
                    }
                    if (v1032 != (unsigned int)2) {
                    v1065 = (__int64)(*(__int64*)((char*)(v1030)));
                    v1066 = (__int64)(v1030);
                    v1071 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1065) + 32)))((__int64)(v1066));
                    v1080 = (__int64)(v1071);
                    if (v1071 != (__int64)0) {
                        v1081 = (int)(*(unsigned short*)((char*)(v1071) + 306));
                        v1082 = (unsigned int)((unsigned int)0);
                        if (v1081 != (unsigned int)0) {
                            v1083 = (unsigned int)((unsigned int)0);
                            LocalL:;
                            if (v1032 != (unsigned int)1) {
                                v1084 = (*(__int64*)((char*)(v1080) + 296));
                                v1086 = (__int64)(*(__int64*)((char*)(v1083) + v1084));
                                v1085 = (__int64)((__int64)&lframe);
                                v1086 = (__int64)(*(__int64*)((char*)(v1083) + v1084));
                                v1091 = (int)BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855((__int64)(v1086), (__int64)(v1085));
                                v1032 = (unsigned int)(v1091);
                                v1082 = (unsigned int)(v1082 + (int)1);
                                v1083 = (__int64)(v1083 + (__int64)8);

                                if (v1082 < v1081) goto LocalL;
                            }
                        }
                    }
                    }
                }
                v1028 = (__int64)(v1028 + (__int64)8);
            } while (v1028 != v1029);
        }
    }
    return 1;
}
}   // namespace ns_TESAmmo_lambda_ac199c06_operator_call

// @f4 0x14030da10
namespace ns_TESAmmo_lambda_ad6e5855_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object2* m0;
    Object4* m8;
    Object5* m10;
};

struct Object2
{
    void* m0;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x8];
    void* m20;
};

struct Object4
{
    int m0;
};

struct Object5
{
    void* m0;
};

struct Object6
{
    uint8_t pad0[0x100];
    Object8* m100;
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object8
{
    virtual void vf0();
    virtual void* vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40(void*);
    int m8;
    uint8_t padc[0x4];
    void* m10;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void* bhkNPCollisionObject_ctor(void*, int, void*);

int TESAmmo_lambda_ad6e5855_operator_call(Object* apArg1, Object3* apArg2)
{
    if ((void*)apArg2->m20 == (void*)apArg1->m0->m0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x30, 0, 0);
        if (result2 != 0)
        {
            result2 = bhkNPCollisionObject_ctor(result2, apArg1->m8->m0, apArg1->m10->m0);
        }
        Object6* value10 = apArg2->m10;
        if ((void*)apArg2->m10->m100 != (void*)result2)
        {
            Object6* value7 = apArg2->m10;
            Object8* value8 = apArg2->m10->m100;
            if (result2 != 0)
            {
                void* value5 = apArg2->m10;
                void* value6 = apArg2->m10->m100;
                _InterlockedIncrement((long*)((uint8_t*)result2 + 8));
                value7 = (Object6*)value5;
                value8 = (Object8*)value6;
            }
            value7->m100 = (Object8*)result2;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)((uint8_t*)value8 + 8));
                if (count0 == 0)
                {
                    value8->vf1();
                }
            }
            value10 = value7;
        }
        if (value10->m100 != 0 && (void*)value10->m100->m10 != (void*)value10)
        {
            value10->m100->vf40(value10);
        }
        ++apArg1->m8->m0;
    }
    return 0;
}
}   // namespace ns_TESAmmo_lambda_ad6e5855_operator_call

// @f4 0x14030dae0
namespace ns_BSTArray_ForEach_lambda_ac199c06 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t TESAmmo_lambda_ac199c06_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_ac199c06(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_ac199c06(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->TESAmmo_lambda_ac199c06_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ac199c06

// @f4 0x14030db60
namespace ns_BGSInventoryItem_ForEachStack_lambda_6d0ff646 {
// BGSInventoryItem::ForEachStack<<lambda_6d0ff64618133919ea31a0498591426b> >
// addr: 0x14030db60
// src: public symbol name, PC_PDB_2019 0x14030db60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class ExtraBase
{
public:
    char pad[1];
};

class ExtraDataList : public ExtraBase
{
public:
    float GetHealthPerc() const;
};

class TESBoundObject
{
public:
    char pad[0x168];
    unsigned int uiValue; // +0x168
};


class LocalBGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad[0x10];
        Stack* pNextStack;       // +0x10
        ExtraDataList* pExtra;   // +0x18
        unsigned int uiCount;    // +0x20
    };

    // lambda: [&uiTotal, &pObject, &fMult](const Stack& arStack)
    struct Lambda
    {
        unsigned int& uiTotal;
        TESBoundObject*& pObject;
        float& fMult;
        BSContainer::ForEachResult operator()(const Stack& arStack) const
        {
            float fHealth = arStack.pExtra->GetHealthPerc();
            if (!(fHealth >= 0.0f))
                fHealth = 1.0f;
            uiTotal += (unsigned int)((float)arStack.uiCount * fHealth * (float)pObject->uiValue * fMult);
            return BSContainer::kContinue;
        }
    };

    void* pObject;
    Stack* pStackData;           // +0x08

    BSContainer::ForEachResult BGSInventoryItem_ForEachStack_lambda_6d0ff646(const Lambda& arFunctor) const;
};

BSContainer::ForEachResult LocalBGSInventoryItem::BGSInventoryItem_ForEachStack_lambda_6d0ff646(const Lambda& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    const Stack* s = pStackData;
    do
    {
        if (!s)
            break;
        BSContainer::ForEachResult res = arFunctor(*s);
        result = res;
        s = s->pNextStack;
    } while (result == BSContainer::kContinue);
    return result;
}
}   // namespace ns_BGSInventoryItem_ForEachStack_lambda_6d0ff646

// @f4 0x14030dd50
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_2f1ad5b4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESAmmo_lambda_2f1ad5b4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_2f1ad5b4(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESAmmo_lambda_2f1ad5b4_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_2f1ad5b4(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_2f1ad5b4

// @f4 0x14030de30
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int TESAmmo_lambda_ad6e5855_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = TESAmmo_lambda_ad6e5855_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_ad6e5855

// @f4 0x14030df10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_bhkUtilFunctions_SystemIndexData_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_bhkUtilFunctions_SystemIndexData_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace ns_BSScrapArray_bhkUtilFunctions_SystemIndexData_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030df80
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 40);
    return storage;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x14030e010
namespace ns_ConcreteFormFactory_TESAmmo_44_ctor {
class TESForm;
class TESAmmo;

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
ConcreteFormFactory<TESAmmo, 44>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(44, this);
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_ctor

// @f4 0x14030e090
namespace ns_bhkUtilFunctions_SystemIndexData_ctor_TESAmmo {
// Reference-counted pointer member: its assignment operator keeps the count in
// the header ahead of the pointee.
struct RefPtr {
    void* pointee;
};

// Assigns the reference-counted pointer member at offset 8 from another object.
void BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(RefPtr* self, const RefPtr* rhs);

struct RefCountedHolder {
    int64_t unk00;
    RefPtr unk08;
};

// Copy assignment: copies the first member and assigns the counted pointer.
RefCountedHolder* bhkUtilFunctions_SystemIndexData_ctor_TESAmmo(RefCountedHolder* self, const RefCountedHolder* rhs)
{
    self->unk00 = rhs->unk00;
    BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_BSDismemberUtils(&self->unk08, &rhs->unk08);
    return self;
}
}   // namespace ns_bhkUtilFunctions_SystemIndexData_ctor_TESAmmo

// @f4 0x14030e0c0
namespace ns_bhkUtilFunctions_SystemIndexData_ctor_TESAmmo_2 {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSScrapArrayAllocator;

struct Cls {
    void* unk00;
    uint8_t unk08[0x18];
    uint8_t unk20[0x18];
};

extern "C" Cls* bhkUtilFunctions_SystemIndexData_ctor_TESAmmo_2(Cls* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    self->unk00 = nullptr;
    *reinterpret_cast<void**>(rbx) = nullptr;
    *reinterpret_cast<void**>(rbx + 8) = nullptr;
    *reinterpret_cast<uint32_t*>(rbx + 0x10) = 0;
    BSTArrayBase_ctor(rbx + 0x18);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(rbx));
    *reinterpret_cast<void**>(&functor) = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(rbx + 0x18, &functor, 0x20, 4);
    return self;
}
}   // namespace ns_bhkUtilFunctions_SystemIndexData_ctor_TESAmmo_2

// @f4 0x14030e140
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_dtor {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_dtor(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(value1 + -6));
          *value1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value1));
        value1 = value1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x18));
  return;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_dtor

// @f4 0x14030e1e0
namespace ns_ConcreteFormFactory_TESAmmo_44_dtor {
class TESForm;
class TESAmmo;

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
ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(44);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_dtor

// @f4 0x14030e240
namespace ns_bhkUtilFunctions_SystemIndexData_dtor {
extern "C" {
    void BSScrapArrayAllocator_Deallocate(void* param);
    void BSTArrayBase_dtor(void* param);
}

struct TargetObject {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint32_t field_18;
};

void bhkUtilFunctions_SystemIndexData_dtor(TargetObject* self) {
    TargetObject* sub_obj = reinterpret_cast<TargetObject*>(reinterpret_cast<uint8_t*>(self) + 8);

    if (self->field_10 != 0) {
        BSScrapArrayAllocator_Deallocate(sub_obj);
        sub_obj->field_18 = 0;
    }

    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(sub_obj) + 0x18));
}
}   // namespace ns_bhkUtilFunctions_SystemIndexData_dtor

// @f4 0x14030e330
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESAmmo_44_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESAmmo;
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

ConcreteFormFactory<TESAmmo, 44>* ConcreteFormFactory_TESAmmo_44_scalar_deleting_dtor(ConcreteFormFactory<TESAmmo, 44>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030e3a0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESAmmo;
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

ConcreteFormFactory<TESAmmo, 44>* ConcreteObjectFormFactory_TESAmmo_44_20_1_scalar_deleting_dtor(ConcreteFormFactory<TESAmmo, 44>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESAmmo, 44>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14030e410
namespace ns_bhkUtilFunctions_SystemIndexData_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class BSScrapArrayAllocator {
public:
    void Deallocate();

    void* pScrapHeap;         // 00
    void* pBuffer;            // 08
    unsigned int uiCapacity;  // 10
};

// BSTArrayBase::~BSTArrayBase (protected; called by placeholder until BSTArray.h declares it)
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

namespace bhkUtilFunctions {
    class bhkPhysicsSystem;

    // src: PC_PDB_2019 (struct and member names, layout)
    struct SystemIndexData {
        static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
        static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }

        bhkPhysicsSystem* pOldSystem;          // 00
        BSScrapArray<unsigned int> BodyIdxA;   // 08
    };

    // src: PC_PDB_2019 0x14030e410 (the compiler-generated scalar deleting destructor, emitted by these deletes)
    inline void DeleteSystemIndexData(SystemIndexData** appData)
    {
        for (int i = 0; i < 3; ++i)
            delete appData[i];
    }

    extern void (*const spfnDeleteSystemIndexData)(SystemIndexData**) = &DeleteSystemIndexData;
}
}   // namespace ns_bhkUtilFunctions_SystemIndexData_scalar_deleting_dtor

// @f4 0x14030e490
namespace ns_TESAmmo_scalar_deleting_dtor {
struct TESAmmo;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESAmmo_dtor(TESAmmo* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

TESAmmo* TESAmmo_scalar_deleting_dtor(TESAmmo* object, uint32_t deletionFlags)
{
    TESAmmo_dtor(object);
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESAmmo_scalar_deleting_dtor

// @f4 0x14030e4f0
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_Add {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArray_ConstructDefaultItems_bhkUtilFunctions(uint8_t*, uint32_t, uint32_t);

// src: REASONED adds a slot, initializes one new entry on success, and returns the index.
uint32_t AppendDefaultScrapEntryOfSize28(uint8_t* fields) {
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 0x10);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t index = entries->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x28);
    if (index != UINT32_MAX) {
        BSTArray_ConstructDefaultItems_bhkUtilFunctions(fields, index, 1);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_Add

// @f4 0x14030e550
namespace ns_BSTArray_AddUninitialized_bhkUtilFunctions {
struct BhkUtilFunctions_SystemIndexData;  // bhkUtilFunctions::SystemIndexData
class ScrapHeap;

// BSTArray<bhkUtilFunctions::SystemIndexData, BSScrapArrayAllocator>
struct BhkUtilFunctions_SystemIndexDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkUtilFunctions_SystemIndexDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(bhkUtilFunctions::SystemIndexData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkUtilFunctions

// @f4 0x14030e590
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_Clear {
void BSScrapArrayAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);

void BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_Clear(int64_t argument1,char argument2)

{
  uint32_t *destination1;
  uint64_t value2;

  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      destination1 = (uint32_t *)(*(int64_t *)(argument1 + 8) + 0x20);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(destination1 + -4) != 0) {
          BSScrapArrayAllocator_Deallocate((uint64_t)(destination1 + -6));
          *destination1 = 0;
        }
        BSTArrayBase_dtor((uint64_t)(destination1));
        destination1 = destination1 + 10;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSScrapArrayAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_Clear

// @f4 0x14030e6f0
namespace ns_ConcreteFormFactory_TESAmmo_44_Create {
class MemoryManager;
class TESAmmo;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESAmmo* TESAmmo_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESAmmo, static_cast<ENUM_FORM_ID>(44)> {
public:
    virtual TESAmmo* Create();
};

// src: RTTI identifies the form factory specialization.
TESAmmo* ConcreteFormFactory<TESAmmo, static_cast<ENUM_FORM_ID>(44)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1b0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESAmmo_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_Create

// @f4 0x14030e740
namespace ns_BSTArray_DestructItems_bhkUtilFunctions {
struct ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
    uint32_t unknown14;
};

struct ElementArray {
    ScrapAllocator allocator;
    BSTArrayBase base;

    void Destroy();
};

struct Element {
    void* unknown00;
    ElementArray array;
};

struct ElementContainer {
    void* heap;
    Element* data;
    uint32_t capacity;
    uint32_t unknown14;
};

void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* base);

void ElementArray::Destroy()
{
    if (allocator.data != 0) {
        BSScrapArrayAllocator_Deallocate(&allocator);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}

void BSTArray_DestructItems_bhkUtilFunctions(ElementContainer* self, uint32_t index, uint32_t count)
{
    Element* element = self->data + index;
    for (uint32_t i = 0; i < count; ++i, ++element) {
        element->array.Destroy();
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkUtilFunctions

// @f4 0x14030e7b0
namespace ns_ConcreteFormFactory_TESAmmo_44_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESAmmoFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2c);
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_GetFormID

// @f4 0x14030e7c0
namespace ns_ConcreteFormFactory_TESAmmo_44_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESAmmo_44_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESAmmo_44_GetFormName

// @f4 0x14030e7d0
namespace ns_TESAmmo_GetIsPlayable {
// Reasoned: true while bit 1 of the flag byte at 0x16c is clear.
struct TESAmmo_GetIsPlayable_Object
{
    bool TESAmmo_GetIsPlayable() const;
    bool IsBit1() const { return bit1 ? true : false; }

    uint8_t unk000[0x16c];
    uint8_t bit0 : 1; // 0x16c
    uint8_t bit1 : 1;
    uint8_t unkHigh : 6;
};

bool TESAmmo_GetIsPlayable_Object::TESAmmo_GetIsPlayable() const
{
    return IsBit1() ? false : true;
}
}   // namespace ns_TESAmmo_GetIsPlayable

// @f4 0x14030e7e0
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESAmmoFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectCategory

// @f4 0x14030e7f0
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectName

// @f4 0x14030e800
namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESAmmo factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESAmmoFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x14);
}
}   // namespace ns_ConcreteObjectFormFactory_TESAmmo_44_20_1_GetObjectType

// @f4 0x14030e810
namespace ns_TESAmmo_GetPlayable {
// Playable unless bit 0x2 of the data flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TBO_InstanceData;

// Private stand-ins until include/ has the types; data after CommonLibF4 TESBoundObjects.h (flags read unsigned,
// as the code reads them).
struct AMMO_DATA
{
    unsigned char unknown00[0xC];
    uint8_t flags;
};

// src: RTTI (TESAmmo)
class TESAmmo
{
public:
    virtual ~TESAmmo();
    bool GetPlayable(const TBO_InstanceData* instance) const;   // GetPlayable (src: CommonLibF4 TESForms.h, slot 0x1D)

    unsigned char unknown008[0x158];
    AMMO_DATA data;
};

bool TESAmmo::GetPlayable(const TBO_InstanceData* instance) const
{
    if (data.flags & 0x2)
        return false;
    return true;
}
}   // namespace ns_TESAmmo_GetPlayable

// @f4 0x14030e820
namespace ns_TESAmmo_GetProjectile {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void* TESAmmo_GetProjectile(Obj* self) { return self->m_value; }
}   // namespace ns_TESAmmo_GetProjectile

// @f4 0x14030e830
namespace ns_TESAmmo_HasCountBased3D {
struct Obj {
    char pad[0x16c];
    uint8_t a:2; uint8_t b:1; uint8_t c:5;
};
uint8_t TESAmmo_HasCountBased3D(Obj* self)
{
    return self->b;
}
}   // namespace ns_TESAmmo_HasCountBased3D

// @f4 0x14030e840
namespace ns_BSTArray_InitialReserve_bhkUtilFunctions {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_bhkUtilFunctions(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_bhkUtilFunctions(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 40);
}
}   // namespace ns_BSTArray_InitialReserve_bhkUtilFunctions

// @f4 0x14030e8b0
namespace ns_TESAmmo_QSupportsCountPerInstance {
class TESAmmo;

// src: RTTI and CommonLibF4, TESAmmo::QSupportsCountPerInstance, slot 0x5A.
extern "C" bool TESAmmo_QSupportsCountPerInstance(const TESAmmo*)
{
    return true;
}
}   // namespace ns_TESAmmo_QSupportsCountPerInstance

// @f4 0x14030e8c0
namespace ns_TESAmmo_SetProjectile {
struct Obj {
    char m_pad_0x0[0x160];
    void* m_value;
};

void TESAmmo_SetProjectile(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_TESAmmo_SetProjectile

// @f4 0x14030e8d0
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_begin {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t unknown008;
    uint8_t unknown010[0x8];
    uint32_t unknown018;
};

uint64_t* BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_begin(Object* object, uint64_t* result)
{
    if (object->unknown018 == 0)
    {
        *result = 0;
    }
    else
    {
        *result = object->unknown008;
    }
    return result;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_begin

// @f4 0x14030e8f0
namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_end {
struct Object
{
    uint8_t unknown000[0x8];
    uint64_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;

    uint64_t** BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_end(uint64_t** result);
};

uint64_t** Object::BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_end(uint64_t** result)
{
    if (count == 0)
    {
        *result = 0;
        return result;
    }
    uint64_t index = (uint64_t)count * 5;
    *result = entries + index;
    return result;
}
}   // namespace ns_BSTArray_bhkUtilFunctions_SystemIndexData_BSScrapArrayAllocator_end

// @f4 0x1429c30f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo

// @f4 0x1429c3120
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESAmmo {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESAmmo(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESAmmo

// @f4 0x1429c3130
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo

// @f4 0x1429c3140
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo

// @f4 0x1429c3150
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo

// @f4 0x1429c3160
namespace ns_init_AmmoJunkJet_DO {
extern unsigned char AmmoJunkJet_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AmmoJunkJet_DO();

void init_AmmoJunkJet_DO()
{
    BGSDefaultObject_ctor(AmmoJunkJet_DO, "AmmoJunkJet_DO", 0x2c, "Ammo used by the Junk Jet");
    atexit_atonexit(atexit_AmmoJunkJet_DO);
}
}   // namespace ns_init_AmmoJunkJet_DO

// @f4 0x1429c31a0
namespace ns_init_AmmoSyringer_DO {
extern unsigned char AmmoSyringer_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_AmmoSyringer_DO();

void init_AmmoSyringer_DO()
{
    BGSDefaultObject_ctor(AmmoSyringer_DO, "AmmoSyringer_DO", 0x2c, "Ammo used by the Syringer");
    atexit_atonexit(atexit_AmmoSyringer_DO);
}
}   // namespace ns_init_AmmoSyringer_DO

// @f4 0x1429c31e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESAmmo {
extern unsigned char EmptyIdentifierSC_TESAmmo[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESAmmo()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESAmmo, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESAmmo

// @f4 0x1429c31f0
namespace ns_init_NotJunkJetAmmo_DO {
extern unsigned char NotJunkJetAmmo_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NotJunkJetAmmo_DO();

void init_NotJunkJetAmmo_DO()
{
    BGSDefaultObject_ctor(NotJunkJetAmmo_DO, "NotJunkJetAmmo_DO", 4, "Marks a misc item as being invalid junk jet ammo");
    atexit_atonexit(atexit_NotJunkJetAmmo_DO);
}
}   // namespace ns_init_NotJunkJetAmmo_DO

// @f4 0x1429c3230
namespace ns_init_ObjectTypeSyringerAmmo_DO {
extern unsigned char ObjectTypeSyringerAmmo_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ObjectTypeSyringerAmmo_DO();

void init_ObjectTypeSyringerAmmo_DO()
{
    BGSDefaultObject_ctor(ObjectTypeSyringerAmmo_DO, "ObjectTypeSyringerAmmo_DO", 4, "Marks a potion item as being valid syringer ammo");
    atexit_atonexit(atexit_ObjectTypeSyringerAmmo_DO);
}
}   // namespace ns_init_ObjectTypeSyringerAmmo_DO

// @f4 0x1429c32d0
namespace ns_init_sAmmoFactory {
extern void* sAmmoFactory;
extern void* ConcreteObjectFormFactory_TESAmmo_44_20_1_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAmmoFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAmmoFactory()
{
	IFormFactory_RegisterFormFactory(0x2c, &sAmmoFactory);
	sAmmoFactory = ConcreteObjectFormFactory_TESAmmo_44_20_1_vftable;
	atexit_atonexit(atexit_sAmmoFactory);
}
}   // namespace ns_init_sAmmoFactory

// @f4 0x142b63ad0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESAmmo

// @f4 0x142b63b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESAmmo

// @f4 0x142b63b40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESAmmo

// @f4 0x142b63b50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESAmmo

// @f4 0x142b63b60
namespace ns_atexit_AmmoJunkJet_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AmmoJunkJet_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_AmmoJunkJet_DO() { BGSDefaultObject_dtor(&AmmoJunkJet_DO); }
}   // namespace ns_atexit_AmmoJunkJet_DO

// @f4 0x142b63b70
namespace ns_atexit_AmmoSyringer_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AmmoSyringer_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_AmmoSyringer_DO() { BGSDefaultObject_dtor(&AmmoSyringer_DO); }
}   // namespace ns_atexit_AmmoSyringer_DO

// @f4 0x142b63b80
namespace ns_atexit_NotJunkJetAmmo_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NotJunkJetAmmo_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_NotJunkJetAmmo_DO() { BGSDefaultObject_dtor(&NotJunkJetAmmo_DO); }
}   // namespace ns_atexit_NotJunkJetAmmo_DO

// @f4 0x142b63b90
namespace ns_atexit_ObjectTypeSyringerAmmo_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ObjectTypeSyringerAmmo_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_ObjectTypeSyringerAmmo_DO() { BGSDefaultObject_dtor(&ObjectTypeSyringerAmmo_DO); }
}   // namespace ns_atexit_ObjectTypeSyringerAmmo_DO
