// Functions of shared/tesforms/gameplay/BGSImpactData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <string.h>

// @f4 0x1404ab820
namespace ns_lambda_b4f61d57_operator_call_BGSImpactData {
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

int lambda_b4f61d57_operator_call_BGSImpactData(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_lambda_b4f61d57_operator_call_BGSImpactData

// @f4 0x1404ab880
namespace ns_lambda_8070c6ed_operator_call_BGSImpactData {
// lambda_8070c6ed_operator_call_BGSImpactData: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t lambda_8070c6ed_operator_call_BGSImpactData(void* a_key, Item* a_item);
};

uint32_t Callback::lambda_8070c6ed_operator_call_BGSImpactData(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_BGSImpactData

// @f4 0x1404ab8c0
namespace ns_BGSImpactData_ctor {
extern uint8_t BGSImpactData_vftable[];
extern uint8_t BGSImpactData_vftable_2[];
void TESForm_ctor();
void TESModel_ctor(uint64_t);
void DecalData_ctor(uint64_t);

uint64_t * BGSImpactData_ctor(uint64_t *argument1)

{
  TESForm_ctor();
  TESModel_ctor((uint64_t)(argument1 + 4));
  *argument1 = (uint64_t)BGSImpactData_vftable;
  argument1[4] = (uint64_t)BGSImpactData_vftable_2;
  DecalData_ctor((uint64_t)(argument1 + 0x13));
  *(uint8_t *)((int64_t)argument1 + 0x1a) = 0x67;
  argument1[10] = 0;
  argument1[0xb] = 0;
  argument1[0xc] = 0;
  argument1[0xd] = 0;
  argument1[0xe] = 0;
  argument1[0xf] = 0;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  argument1[0x12] = 0;
  *(uint32_t *)((int64_t)argument1 + 0xbc) = 0;
  *(uint32_t *)(argument1 + 10) = 0x3e800000;
  *(uint32_t *)((int64_t)argument1 + 0x54) = 2;
  *(uint32_t *)(argument1 + 0xb) = 0x41700000;
  *(uint32_t *)((int64_t)argument1 + 0x5c) = 0x41800000;
  *(uint32_t *)(argument1 + 0xc) = 1;
  return argument1;
}
}   // namespace ns_BGSImpactData_ctor

// @f4 0x1404ab970
namespace ns_BGSImpactData_dtor {
struct Member98
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x70];
	Member98 k98;
};
extern void* BGSImpactData_vftable[];
extern void* BGSImpactData_vftable_2[];
void DecalData_dtor(void* apThis);
void TESModel_dtor(void* apThis);
void TESForm_dtor(Object* apThis);

void BGSImpactData_dtor(Object* apThis)
{
	apThis->pVtable = BGSImpactData_vftable;
	apThis->pVtable20 = BGSImpactData_vftable_2;
	DecalData_dtor(&apThis->k98);
	TESModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSImpactData_dtor

// @f4 0x1404ab9d0
namespace ns_BGSImpactData_InitializeData {
// Gives a new impact data form its default data: a quarter-second effect, orientation 2, a 15 degree angle
// threshold, a 16 unit placement radius and sound level 1, no decals, sounds, explosion or hazard, and no maximum
// footstep particle distance.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class BGSTextureSet;
class BGSSoundDescriptorForm;
class BGSExplosion;
class BGSHazard;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
struct IMPACT_DATA_DATA
{
    float effectDuration;
    int32_t orient;       // BGSImpactData::ORIENTATION
    float angleThreshold;
    float placementRadius;
    int32_t soundLevel;   // SOUND_LEVEL
    int8_t flags;
    int8_t resultOverride;
};

// src: RTTI (BGSImpactData)
class BGSImpactData
{
public:
    virtual ~BGSImpactData();
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    IMPACT_DATA_DATA data;
    BGSTextureSet* decalTextureSet;
    BGSTextureSet* decalTextureSet2;
    BGSSoundDescriptorForm* sound1;
    BGSSoundDescriptorForm* sound2;
    BGSExplosion* explosion;
    BGSHazard* hazard;
    unsigned char unknown098[0x24];
    float maxFootstepParticleDist;
};

void BGSImpactData::InitializeData()
{
    memset(&data, 0, sizeof(data));
    data.effectDuration = 0.25f;
    data.orient = 2;
    data.angleThreshold = 15.0f;
    data.placementRadius = 16.0f;
    decalTextureSet = 0;
    decalTextureSet2 = 0;
    sound1 = 0;
    sound2 = 0;
    explosion = 0;
    hazard = 0;
    data.soundLevel = 1;
    maxFootstepParticleDist = 0.0f;
}
}   // namespace ns_BGSImpactData_InitializeData

// @f4 0x1404aba30
namespace ns_BGSImpactData_Load {
class TESFile
{
public:
    int32_t lastError;
    TESFile* parent;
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

struct ObjectForm
{
    void** dispatch;
    uint32_t recordFlags;
    uint32_t formID;
    uint64_t formSource;
    uint64_t formMetadata;
};

struct ImpactModel
{
    void** dispatch;
    const char* path;
    void* textures;
    void* materials;
    void* alternateTextures;
    void* textureData;
};
class DecalData
{
public:
    float minWidth, maxWidth, minHeight, maxHeight, depth, shininess, parallaxScale;
    unsigned char passes, flags;
    unsigned color;
};
struct ImpactData
{
    float duration;
    unsigned orientation;
    float threshold, placementRadius;
    unsigned soundLevel, result;
};
struct OldImpact {
    float minWidth, duration, parallaxScale;
    unsigned orientation;
    unsigned char flags, passes;
    float maxWidth, depth, minHeight, maxHeight, shininess, threshold, placementRadius;
    unsigned color, soundLevel;
};
struct Impact : ObjectForm, ImpactModel {
    ImpactData impact;
    uint64_t primaryTexture, secondaryTexture, sound, firstSound, weaponSound, secondSound;
    DecalData decal;
    unsigned footstep;
    bool BGSImpactData_Load(TESFile*);
};
bool LoadDecalData(DecalData&, TESFile*);
int TESFile_GetTESForm(TESFile*);
void TESForm_LoadData(Impact*, TESFile*, void*, unsigned);
extern __declspec(thread) int32_t etMemContextS_2;
void TESForm_LoadForm(Impact*, TESFile*);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_void_u_int(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(Impact*, TESFile*);
void TESModel_LoadModelChunk(ImpactModel*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(Impact*, TESFile*);
enum SubrecordType {
    kVMAD = 0x44414d56,
    kOBND = 0x444e424f,
    kEDID = 0x44494445,
    kOBTE = 0x4554424f,
    kOBLT = 0x544c424f,
    kOBML = 0x4c4d424f,
    kSTCP = 0x50435453,
    kPTRN = 0x4e525450,
    kDATA = 0x41544144,
    kMODL = 0x4c444f4d,
    kMODT = 0x54444f4d,
    kDODT = 0x54444f44,
    kFNAM = 0x4d414e46,
    kDNAM = 0x4d414e44,
    kENAM = 0x4d414e45,
    kSNAM = 0x4d414e53,
    kNAM1 = 0x314d414e,
    kNAM3 = 0x334d414e,
    kNAM2 = 0x324d414e
};
struct AllocationContext
{
    int32_t previous;
    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

bool Impact::BGSImpactData_Load(TESFile* file) {
    AllocationContext allocation;
    uint32_t id = 0;
    allocation.Enter(98);
    if (TESFile_GetTESForm(file) != 103) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, file);
    int32_t chunk = TESFile_GetTESChunk(file);
    typedef void (*ReadComponent)(Impact*, TESFile*);
    typedef void (*SetEditorID)(Impact*, const char*);
    typedef void* (*GetObjectTemplate)(Impact*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, file);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            ScratchChunk text;
            MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData_void_u_int(file, name, file->chunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&text);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* objectTemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (objectTemplate)
                BGSMod_Template_Items_Load(objectTemplate, file);
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kDATA:
            if (file->formVersion < 10) {
                OldImpact old;
                memset(&old, 0, offsetof(OldImpact, maxWidth));
                memset(&old.maxWidth, 0, sizeof(old) - offsetof(OldImpact, maxWidth));
                TESForm_LoadData(this, file, &old, sizeof(old));
                memset(&impact, 0, sizeof(impact));
                impact.duration = old.duration;
                impact.placementRadius = old.placementRadius;
                impact.threshold = old.threshold;
                impact.orientation = old.orientation;
                impact.soundLevel = old.soundLevel;
                decal.minWidth = old.minWidth;
                decal.maxWidth = old.maxWidth;
                decal.minHeight = old.minHeight;
                decal.maxHeight = old.maxHeight;
                decal.depth = old.depth;
                decal.shininess = old.shininess;
                decal.parallaxScale = old.parallaxScale;
                decal.passes = old.passes;
                decal.flags = old.flags;
                decal.color = old.color;
            } else {
                memset(&impact, 0, sizeof(impact));
                TESForm_LoadData(this, file, &impact, sizeof(impact));
            }
            break;
        case kMODL:
        case kMODT:
            TESModel_LoadModelChunk(static_cast<ImpactModel*>(this), file);
            break;
        case kDODT:
            LoadDecalData(decal, file);
            break;
        case kFNAM:
            TESFile_GetChunkData_void_u_int(file, &footstep, 4);
            break;
        case kDNAM:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                primaryTexture = id;
            break;
        case kENAM:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                secondaryTexture = id;
            break;
        case kSNAM:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                sound = id;
            break;
        case kNAM1:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                firstSound = id;
            break;
        case kNAM3:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                weaponSound = id;
            break;
        case kNAM2:
            if (TESFile_GetChunkData_void_u_int(file, &id, 4))
                secondSound = id;
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace ns_BGSImpactData_Load

// @f4 0x1404abee0
namespace ns_BGSImpactData_InitItemImpl {
class TESFile;
class TESForm;
class BGSTextureSet;
struct DecalData;

void DecalData_Copy(DecalData* target, const DecalData* source);

// Decal placement parameters shared by texture sets and impacts.
struct DecalData
{
    float minWidth;         // 0x00
    float maxWidth;         // 0x04
    float minHeight;        // 0x08
    float maxHeight;        // 0x0C
    float depth;            // 0x10
    float shininess;        // 0x14
    float parallaxScale;    // 0x18
    uint8_t parallaxPasses; // 0x1C
    uint8_t flags;          // 0x1D
    uint16_t unk1E;         // 0x1E
    uint32_t color;         // 0x20
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);

extern const DecalData DecalData_DefaultDecalData;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* TESForm_GetFile(int32_t index);
    void SetInitialized(bool altered);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    void* sourceFiles;      // 0x08
    uint32_t formFlags;     // 0x10
    uint32_t formID;        // 0x14
    uint16_t unk18;         // 0x18
    uint8_t unk1A;          // 0x1A
    uint8_t formType;       // 0x1B
};

class BGSSoundDescriptorForm;
class BGSExplosion : public TESForm {};
class BGSHazard : public TESForm {};

BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_u_int(uint32_t formID);

class BGSTextureSet : public TESForm
{
public:
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* unk38;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    void* unk58;            // 0x58
    void* unk60;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* unk78;            // 0x78
    void* unk80;            // 0x80
    void* unk88;            // 0x88
    void* unk90;            // 0x90
    void* unk98;            // 0x98
    void* unkA0;            // 0xA0
    void* unkA8;            // 0xA8
    void* unkB0;            // 0xB0
    void* unkB8;            // 0xB8
    void* unkC0;            // 0xC0
    void* unkC8;            // 0xC8
    void* unkD0;            // 0xD0
    void* unkD8;            // 0xD8
    void* unkE0;            // 0xE0
    void* unkE8;            // 0xE8
    void* unkF0;            // 0xF0
    void* unkF8;            // 0xF8
    DecalData* decalData;   // 0x100

    // The texture set's own decal data, or the shared defaults when it has none.
    const DecalData* GetDecalData() const { return decalData ? decalData : &DecalData_DefaultDecalData; }
};

class BGSImpactData : public TESForm
{
public:
    void InitItemImpl();

    void* unk20;                        // 0x20
    void* unk28;                        // 0x28
    void* unk30;                        // 0x30
    void* unk38;                        // 0x38
    void* unk40;                        // 0x40
    void* unk48;                        // 0x48
    void* unk50;                        // 0x50
    void* unk58;                        // 0x58
    uint32_t unk60;                     // 0x60
    uint8_t flags;                      // 0x64
    BGSTextureSet* textureSet;          // 0x68
    BGSTextureSet* secondaryTextureSet; // 0x70
    BGSSoundDescriptorForm* sound1;     // 0x78
    BGSSoundDescriptorForm* sound2;     // 0x80
    BGSExplosion* explosion;            // 0x88
    BGSHazard* hazard;                  // 0x90
    DecalData decal;                    // 0x98
};

// Resolves the form IDs loaded from the plugin into form pointers and copies the decal data of the
// texture set when the impact has decals.
void BGSImpactData::InitItemImpl()
{
    if (IsInitialized())
        return;

    uint32_t id = (uint32_t)(uintptr_t)textureSet;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        textureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)secondaryTextureSet;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        secondaryTextureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)sound1;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        sound1 = BGSAudio_GetSoundDescriptor_u_int(id);
    }

    id = (uint32_t)(uintptr_t)sound2;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        sound2 = BGSAudio_GetSoundDescriptor_u_int(id);
    }

    id = (uint32_t)(uintptr_t)explosion;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        explosion = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(id));
    }

    id = (uint32_t)(uintptr_t)hazard;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(-1));
        hazard = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(id));
    }

    if (flags & 1) {
        if (textureSet)
            DecalData_Copy(&decal, textureSet->GetDecalData());
        else
            DecalData_Copy(&decal, &DecalData_DefaultDecalData);
    }

    SetInitialized(true);
}
}   // namespace ns_BGSImpactData_InitItemImpl

// @f4 0x1429cfd70
namespace ns_init_sImpactDataFactory {
class BGSImpactData;

// src: RTTI
struct IFormFactory
{
    virtual void unk00();
};

void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory); // registers the factory for its form type
void atexit_sImpactDataFactory();                                       // destroys the factory at exit
int  atexit_atonexit(void (*function)());                     // atexit

// src: RTTI
template <class T, uint32_t FormType, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public IFormFactory
{
public:
    // The registration (IFormFactory_RegisterFormFactory) runs before this; the constructor only installs the vtable.
    ConcreteObjectFormFactory() {}
    virtual void unk00();
};

typedef ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6> ImpactDataFactory;

extern ImpactDataFactory sImpactDataFactory;

// Start-up initialiser: constructs the factory for impact data forms (form type 0x67) and registers its destructor.
int init_sImpactDataFactory()
{
    IFormFactory_RegisterFormFactory(103, &sImpactDataFactory);
    sImpactDataFactory.ConcreteObjectFormFactory<BGSImpactData, 103, 44, 6>::ConcreteObjectFormFactory();
    return atexit_atonexit(atexit_sImpactDataFactory);
}
}   // namespace ns_init_sImpactDataFactory
