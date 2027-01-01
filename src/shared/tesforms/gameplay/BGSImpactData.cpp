// Functions of shared/tesforms/gameplay/BGSImpactData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <string.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include "BaseFormComponent.h"
#include <DirectXMath.h>
#include "MemoryManager.h"
#include "Setting.h"
#include "shared/IFormFactory.h"
#include "shared/TESModel.h"
#include "fields/BGSImpactData.h"
#include "types/DecalData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSTransform.h"
#include "enums/OBJECT_CATEGORY_TYPE.h"
#include "enums/OBJECT_TYPE.h"

// @f4 0x1404ab820  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* bres;            // 0x00
    MaskResponder14b5* __this;    // 0x08
};

int BGSImpactData_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->__this;
        unsigned char* flags = self->bres;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1404ab880  bsmain/Setting.h:728
// BGSImpactData_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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
    bool*              bres;   // 00
    Checker* __this;  // 08

    uint32_t BGSImpactData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::BGSImpactData_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *bres &= __this->Unk04(a_item);
    }
    return 1;
}

// @f4 0x1404ab8c0  shared/tesforms/gameplay/BGSImpactData.cpp:41
namespace ns_BGSImpactData_ctor {
extern uint8_t BGSImpactData_vftable_TESForm[];
extern uint8_t BGSImpactData_vftable_TESModel[];
void TESForm_ctor();
void TESModel_ctor(uint64_t);
void DecalData_ctor(uint64_t);

uint64_t * BGSImpactData_ctor(uint64_t *self)

{
  fields::BGSImpactData* pThis = reinterpret_cast<fields::BGSImpactData*>(self);
  TESForm_ctor();
  TESModel_ctor((uint64_t)(self + 4));
  *self = (uint64_t)BGSImpactData_vftable_TESForm;
  self[4] = (uint64_t)BGSImpactData_vftable_TESModel;
  DecalData_ctor((uint64_t)(self + 0x13));
  ((fields::BGSImpactData *)self)->cFormType = 0x67;
  self[10] = 0;
  self[0xb] = 0;
  self[0xc] = 0;
  reinterpret_cast<uint64_t&>(pThis->pDecalTextureSet) = 0;
  reinterpret_cast<uint64_t&>(pThis->pDecalTextureSet2) = 0;
  reinterpret_cast<uint64_t&>(pThis->pSound1) = 0;
  reinterpret_cast<uint64_t&>(pThis->pSound2) = 0;
  reinterpret_cast<uint64_t&>(pThis->pExplosion) = 0;
  reinterpret_cast<uint64_t&>(pThis->pHazard) = 0;
  *(uint32_t *)&((fields::BGSImpactData *)self)->MaxFootstepParticleDist = 0;
  reinterpret_cast<uint32_t&>(pThis->Data_fEffectDuration) = 0x3e800000;
  *(uint32_t *)&((fields::BGSImpactData *)self)->Data_eOrient = 2;
  reinterpret_cast<uint32_t&>(pThis->Data_fAngleThreshold) = 0x41700000;
  *(uint32_t *)&((fields::BGSImpactData *)self)->Data_fPlacementRadius = 0x41800000;
  *(uint32_t *)(self + 0xc) = 1;
  return self;
}
}   // namespace ns_BGSImpactData_ctor

// @f4 0x1404ab970  shared/tesforms/gameplay/BGSImpactData.cpp:49
namespace ns_BGSImpactData_dtor {
struct DecalData
{
	char data[0x8];
};

struct BGSImpactData
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x70];
	DecalData DData;
};
extern void* BGSImpactData_vftable_TESForm[];
extern void* BGSImpactData_vftable_TESModel[];
void DecalData_dtor(void* apThis);
void TESModel_dtor(void* apThis);
void TESForm_dtor(BGSImpactData* apThis);

void BGSImpactData_dtor(BGSImpactData* apThis)
{
	apThis->pVtable = BGSImpactData_vftable_TESForm;
	apThis->pVtable20 = BGSImpactData_vftable_TESModel;
	DecalData_dtor(&apThis->DData);
	TESModel_dtor(&apThis->pVtable20);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSImpactData_dtor

// @f4 0x1404ab9d0  shared/tesforms/gameplay/BGSImpactData.cpp:54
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
    float fEffectDuration;
    int32_t eOrient;       // BGSImpactData::ORIENTATION
    float fAngleThreshold;
    float fPlacementRadius;
    int32_t eSoundLevel;   // SOUND_LEVEL
    int8_t cFlags;
    int8_t cResultOverride;
};

// src: RTTI (BGSImpactData)
class BGSImpactData
{
public:
    virtual ~BGSImpactData();
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    IMPACT_DATA_DATA Data;
    BGSTextureSet* pDecalTextureSet;
    BGSTextureSet* pDecalTextureSet2;
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
    BGSExplosion* pExplosion;
    BGSHazard* pHazard;
    unsigned char unknown098[0x24];
    float MaxFootstepParticleDist;
};

void BGSImpactData::InitializeData()
{
    memset(&Data, 0, sizeof(Data));
    Data.fEffectDuration = 0.25f;
    Data.eOrient = 2;
    Data.fAngleThreshold = 15.0f;
    Data.fPlacementRadius = 16.0f;
    pDecalTextureSet = 0;
    pDecalTextureSet2 = 0;
    pSound1 = 0;
    pSound2 = 0;
    pExplosion = 0;
    pHazard = 0;
    Data.eSoundLevel = 1;
    MaxFootstepParticleDist = 0.0f;
}
}   // namespace ns_BGSImpactData_InitializeData

// @f4 0x1404aba30  shared/tesforms/gameplay/BGSImpactData.cpp:82
namespace ns_BGSImpactData_Load {
class BSFile;
class TESObjectCELL;
class TESFile
{
public:
    int32_t m_lastError;
    TESFile* pThreadSafeParent;
    unsigned char ThreadSafeFileMap[0x30];
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    void* pFormUserDataBitArray;
    void* pFormVersionBitArray;
    void* pFormIDBitArray;
    char m_Filename[260];
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    uint32_t m_currentform_form;
    uint32_t m_currentform_length;
    uint32_t m_currentform_flags;
    uint32_t m_currentform_iFormID;
    uint32_t m_currentform_iVersionControl;
    uint16_t m_currentform_sFormVersion;
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;
};

struct MemoryManager_AutoScrapBuffer
{
    void* pPtr;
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
    float Data_fDecalMinWidth, Data_fDecalMaxWidth, Data_fDecalMinHeight, Data_fDecalMaxHeight, Data_fDepth, Data_fShininess, Data_fParallaxScale;
    unsigned char Data_cParallaxPasses, Data_cFlags;
    unsigned Data_iColor;
};
struct IMPACT_DATA_DATA
{
    float fEffectDuration;
    unsigned eOrient;
    float fAngleThreshold, fPlacementRadius;
    unsigned eSoundLevel, result;
};
struct BGSImpactData_OLD_IMPACT_DATA_DATA {
    float fDecalMinWidth, fEffectDuration, fParallaxScale;
    unsigned eOrient;
    unsigned char cFlags, cParallaxPasses;
    float fDecalMaxWidth, fDepth, fDecalMinHeight, fDecalMaxHeight, fShininess, fAngleThreshold, fPlacementRadius;
    unsigned iColor, eSoundLevel;
};
struct BGSImpactData : ObjectForm, ImpactModel {
    IMPACT_DATA_DATA Data;
    uint64_t pDecalTextureSet, pDecalTextureSet2, pSound1, pSound2, pExplosion, pHazard;
    DecalData DData;
    unsigned MaxFootstepParticleDist;
    bool BGSImpactData_Load(TESFile*);
};
bool LoadDecalData(DecalData&, TESFile*);
int TESFile_GetTESForm(TESFile*);
void TESForm_LoadData(BGSImpactData*, TESFile*, void*, unsigned);
extern __declspec(thread) int32_t etMemContextS;
void TESForm_LoadForm(BGSImpactData*, TESFile*);
int32_t TESFile_GetTESChunk(TESFile*);
bool TESFile_NextChunk(TESFile*);
bool TESFile_GetChunkData_uint(TESFile*, void*, uint32_t);
void TESForm_LoadVMData(BGSImpactData*, TESFile*);
void TESModel_LoadModelChunk(ImpactModel*, TESFile*);
void MemoryManager_AutoScrapBuffer_ctor_uint64(MemoryManager_AutoScrapBuffer*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(MemoryManager_AutoScrapBuffer*);
void BGSMod_Template_Items_Load(void*, TESFile*);
void TESForm_LoadSoundTagComponent(BGSImpactData*, TESFile*);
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
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

bool BGSImpactData::BGSImpactData_Load(TESFile* apFile) {
    AllocationContext allocation;
    uint32_t uitempID = 0;
    allocation.Enter(98);
    if (TESFile_GetTESForm(apFile) != IPCT_ID) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, apFile);
    int32_t chunkid = TESFile_GetTESChunk(apFile);
    typedef void (*ReadComponent)(BGSImpactData*, TESFile*);
    typedef void (*SetEditorID)(BGSImpactData*, const char*);
    typedef void* (*GetObjectTemplate)(BGSImpactData*);
    while (chunkid) {
        switch (chunkid) {
        case kVMAD:
            TESForm_LoadVMData(this, apFile);
            break;
        case kOBND:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[43])(this, apFile);
            break;
        case kEDID: {
            AllocationContext context;
            context.Enter(98);
            MemoryManager_AutoScrapBuffer buffer;
            MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
            char* name = static_cast<char*>(buffer.pPtr);
            TESFile_GetChunkData_uint(apFile, name, apFile->m_actualChunkSize);
            reinterpret_cast<SetEditorID>(ObjectForm::dispatch[59])(this, name);
            MemoryManager_AutoScrapBuffer_dtor(&buffer);
            context.Leave();
            break;
        }
        case kOBTE:
        case kOBLT:
        case kOBML: {
            void* ptemplate = reinterpret_cast<GetObjectTemplate>(ObjectForm::dispatch[68])(this);
            if (ptemplate)
                BGSMod_Template_Items_Load(ptemplate, apFile);
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, apFile);
            break;

        case kDATA:
            if (apFile->m_currentform_sFormVersion < 10) {
                BGSImpactData_OLD_IMPACT_DATA_DATA olddata;
                memset(&olddata, 0, offsetof(BGSImpactData_OLD_IMPACT_DATA_DATA, fDecalMaxWidth));
                memset(&olddata.fDecalMaxWidth, 0, sizeof(olddata) - offsetof(BGSImpactData_OLD_IMPACT_DATA_DATA, fDecalMaxWidth));
                TESForm_LoadData(this, apFile, &olddata, sizeof(olddata));
                memset(&Data, 0, sizeof(Data));
                Data.fEffectDuration = olddata.fEffectDuration;
                Data.fPlacementRadius = olddata.fPlacementRadius;
                Data.fAngleThreshold = olddata.fAngleThreshold;
                Data.eOrient = olddata.eOrient;
                Data.eSoundLevel = olddata.eSoundLevel;
                DData.Data_fDecalMinWidth = olddata.fDecalMinWidth;
                DData.Data_fDecalMaxWidth = olddata.fDecalMaxWidth;
                DData.Data_fDecalMinHeight = olddata.fDecalMinHeight;
                DData.Data_fDecalMaxHeight = olddata.fDecalMaxHeight;
                DData.Data_fDepth = olddata.fDepth;
                DData.Data_fShininess = olddata.fShininess;
                DData.Data_fParallaxScale = olddata.fParallaxScale;
                DData.Data_cParallaxPasses = olddata.cParallaxPasses;
                DData.Data_cFlags = olddata.cFlags;
                DData.Data_iColor = olddata.iColor;
            } else {
                memset(&Data, 0, sizeof(Data));
                TESForm_LoadData(this, apFile, &Data, sizeof(Data));
            }
            break;
        case kMODL:
        case kMODT:
            TESModel_LoadModelChunk(this, apFile);
            break;
        case kDODT:
            LoadDecalData(DData, apFile);
            break;
        case kFNAM:
            TESFile_GetChunkData_uint(apFile, &MaxFootstepParticleDist, 4);
            break;
        case kDNAM:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pDecalTextureSet = uitempID;
            break;
        case kENAM:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pDecalTextureSet2 = uitempID;
            break;
        case kSNAM:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pSound1 = uitempID;
            break;
        case kNAM1:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pSound2 = uitempID;
            break;
        case kNAM3:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pExplosion = uitempID;
            break;
        case kNAM2:
            if (TESFile_GetChunkData_uint(apFile, &uitempID, 4))
                pHazard = uitempID;
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunkid = TESFile_GetTESChunk(apFile);
    }

    allocation.Leave();
    return true;
}
}   // namespace ns_BGSImpactData_Load

// @f4 0x1404abee0  shared/tesforms/gameplay/BGSImpactData.cpp:210
namespace ns_BGSImpactData_InitItemImpl {
class TESFile;
class TESForm;
class BGSTextureSet;

void DecalData_Copy(DecalData* target, const DecalData* source);


TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_AddCompileIndex(uint32_t* formID, TESFile* file);

extern const DecalData DecalData_DefaultDecalData;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFile* TESForm_GetFile(int32_t index);
    void SetInitialized(bool altered);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    TESFileArray* sourceFiles;      // 0x08
    uint32_t formFlags;     // 0x10
    uint32_t formID;        // 0x14
    uint16_t sInGameFormFlags;         // 0x18
    uint8_t cFormType;          // 0x1A
    uint8_t formType;       // 0x1B
};

class BGSExplosion : public TESForm {};
class BGSHazard : public TESForm {};

BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);

class BGSTextureSet : public TESForm
{
public:
    void* unk20;            // 0x20
    void* unk28;            // 0x28
    void* unk30;            // 0x30
    void* ObjectTemplate_ItemA_pBuffer;            // 0x38
    void* unk40;            // 0x40
    void* unk48;            // 0x48
    void* unk50;            // 0x50
    BGSTransform* PreviewTransform_pTransform;            // 0x58
    void* SoundTagComponent;            // 0x60
    void* unk68;            // 0x68
    void* unk70;            // 0x70
    void* cMaterialName_pData;            // 0x78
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
    DecalData* pDecalData;   // 0x100

    // The texture set's own decal data, or the shared defaults when it has none.
    const DecalData* GetDecalData() const { return pDecalData ? pDecalData : &DecalData_DefaultDecalData; }
};

class BGSImpactData : public TESForm
{
public:
    void InitItemImpl();

    void* unk20;                        // 0x20
    void* cModel_pData;                        // 0x28
    void* pTexturesA;                        // 0x30
    void* pMaterialsA;                        // 0x38
    void* pAddonsA;                        // 0x40
    void* unk48;                        // 0x48
    void* unk50;                        // 0x50
    void* unk58;                        // 0x58
    uint32_t Data_eSoundLevel;                     // 0x60
    uint8_t Data_cFlags;                      // 0x64
    BGSTextureSet* pDecalTextureSet;          // 0x68
    BGSTextureSet* pDecalTextureSet2; // 0x70
    BGSSoundDescriptorForm* pSound1;     // 0x78
    BGSSoundDescriptorForm* pSound2;     // 0x80
    BGSExplosion* pExplosion;            // 0x88
    BGSHazard* pHazard;                  // 0x90
    DecalData DData;                    // 0x98
};

// Resolves the form IDs loaded from the plugin into form pointers and copies the decal data of the
// texture set when the impact has decals.
void BGSImpactData::InitItemImpl()
{
    if (IsInitialized())
        return;

    uint32_t uitemp = (uint32_t)(uintptr_t)pDecalTextureSet;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pDecalTextureSet = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(uitemp));
    }

    uitemp = (uint32_t)(uintptr_t)pDecalTextureSet2;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pDecalTextureSet2 = dynamic_cast<BGSTextureSet*>(TESForm_GetFormByNumericID(uitemp));
    }

    uitemp = (uint32_t)(uintptr_t)pSound1;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pSound1 = BGSAudio_GetSoundDescriptor_uint(uitemp);
    }

    uitemp = (uint32_t)(uintptr_t)pSound2;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pSound2 = BGSAudio_GetSoundDescriptor_uint(uitemp);
    }

    uitemp = (uint32_t)(uintptr_t)pExplosion;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pExplosion = dynamic_cast<BGSExplosion*>(TESForm_GetFormByNumericID(uitemp));
    }

    uitemp = (uint32_t)(uintptr_t)pHazard;
    if (uitemp) {
        TESForm_AddCompileIndex(&uitemp, TESForm_GetFile(-1));
        pHazard = dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(uitemp));
    }

    if (Data_cFlags & 1) {
        if (pDecalTextureSet)
            DecalData_Copy(&DData, pDecalTextureSet->GetDecalData());
        else
            DecalData_Copy(&DData, &DecalData_DefaultDecalData);
    }

    SetInitialized(true);
}
}   // namespace ns_BGSImpactData_InitItemImpl

// @f4 0x1404ac130  shared/tesforms/gameplay/BGSImpactData.cpp:254

extern "C" void AiFormulas_GetSoundLevelValue(uint32_t ecx, float xmm1);

void BGSImpactData_GetSoundLevelValue(uint64_t* rcx) {
    uint32_t val = (uint32_t)rcx[0x60 / 8];
    float f_val = 1.0f;

    AiFormulas_GetSoundLevelValue(val, f_val);
}

// @f4 0x1404ac150  shared/tesforms/gameplay/BGSImpactData.cpp:261
extern "C" float fDefaultFootstepParticleMaxDist_uValue_str;

struct Target {
    uint8_t unk00[0xbc];
    float MaxFootstepParticleDist;
};

extern "C" float BGSImpactData_GetMaxFootstepParticleDist(Target* self)
{
    float a = self->MaxFootstepParticleDist;
    float b = 0.0f;
    if (!(a > b))
    {
        a = fDefaultFootstepParticleMaxDist_uValue_str;
    }
    return a;
}

// @f4 0x1404ac180  shared/tesforms/gameplay/BGSImpactData.cpp:272
namespace ns_BGSImpactData_CalculateOrientationVector {
// src: PC_PDB_2019 0x1404ac180 (function name, parameter names)
// src: PDB 1.10.155 (class, members, methods, parameter names and layouts of the stand-in types; untouched
// ranges are gaps named by their offset)

// The infinity vector the normalized length compares against: DirectX::g_XMInfinity (src: PDB 1.10.155, the global
// XMVECTORI32 in the game's read-only data), which has no name in the shared map.
extern const __m128 DirectX_g_XMInfinity;

class NiPoint3A;
class BGSExplosion;
class BGSHazard;
class BGSSoundDescriptorForm;
class BGSTextureSet;
class BGSModelMaterialSwap;
enum SOUND_LEVEL;


// src: PDB 1.10.155 (members at their offsets, the size, 0x24)
struct DECAL_DATA_DATA
{
    float fDecalMinWidth;
    float fDecalMaxWidth;
    float fDecalMinHeight;
    float fDecalMaxHeight;
    float fDepth;
    float fShininess;
    float fParallaxScale;
    unsigned char cParallaxPasses;
    unsigned char cFlags;
    unsigned int iColor;
};

// src: PDB 1.10.155 (the destructor, the constructor, members at their offsets, static members, the size, 0x24)
class DecalData
{
public:
    DecalData();
    ~DecalData();

    static DecalData DefaultDecalData;

    DECAL_DATA_DATA Data;
};

// src: PDB 1.10.155 (bases, the destructor, the constructor, parameter names, members at their offsets, the size, 0xc0)
class BGSImpactData : public TESForm, public TESModel
{
public:
    // src: PDB 1.10.155 (enumeration names and values)
    enum ORIENTATION
    {
        ORIENT_SURFACE_NORMAL = 0,
        ORIENT_PROJ_VECTOR = 1,
        ORIENT_PROJ_REFLECT = 2,
        ORIENT_COUNT = 3
    };

    // src: PDB 1.10.155 (members at their offsets, the size, 0x18)
    struct IMPACT_DATA_DATA
    {
        float fEffectDuration;
        BGSImpactData::ORIENTATION eOrient;
        float fAngleThreshold;
        float fPlacementRadius;
        SOUND_LEVEL eSoundLevel;
        unsigned char cFlags;
        unsigned char cResultOverride;
    };

    BGSImpactData();

    virtual ~BGSImpactData();

    static void CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec);

    BGSImpactData::IMPACT_DATA_DATA Data;
    BGSTextureSet* pDecalTextureSet;
    BGSTextureSet* pDecalTextureSet2;
    BGSSoundDescriptorForm* pSound1;
    BGSSoundDescriptorForm* pSound2;
    BGSExplosion* pExplosion;
    BGSHazard* pHazard;
    DecalData DData;
    float MaxFootstepParticleDist;
};

// src: PDB 1.10.155 (base, members, the conversion to __m128, the constructors, the assignments, the
// operators, NormalizeXM, Unitize and Dot with their parameters; the size, 0x10; the kit's NiPoint3A.h
// carries no members, so this private stand-in carries the ones the function uses)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; }
    NiPoint3A(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(reinterpret_cast<float*>(this), aRhs); }
    NiPoint3A(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }

    operator __m128() const { return _mm_load_ps(reinterpret_cast<const float*>(this)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs) { x = arRhs.x; y = arRhs.y; z = arRhs.z; return *this; }
    const NiPoint3A& operator=(const __m128& aXM) { _mm_store_ps(reinterpret_cast<float*>(this), aXM); return *this; }
    const NiPoint3A& operator=(const NiPoint3A& arRhs) { _mm_store_ps(reinterpret_cast<float*>(this), arRhs); return *this; }

    NiPoint3A operator+(const NiPoint3A& pt) const;
    NiPoint3A operator-(void) const { return NiPoint3A(_mm_sub_ps(DirectX::XMVectorZero(), *this)); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }
    NiPoint3A operator*(float fScalar) const { return NiPoint3A(_mm_mul_ps(*this, _mm_set1_ps(fScalar))); }
    float operator*(const NiPoint3A& pt) const;
    NiPoint3A operator/(float fScalar) const;
    NiPoint3A& operator+=(const NiPoint3A& pt);
    NiPoint3A& operator-=(const NiPoint3A& pt);
    NiPoint3A& operator*=(float fScalar);
    NiPoint3A& operator/=(float fScalar);

    static __m128 NormalizeXM(const __m128& aXM)
    {
        __m128 vLengthSq = DirectX::XMVector3Dot(aXM, aXM);
        __m128 vLength = _mm_sqrt_ps(_mm_shuffle_ps(vLengthSq, vLengthSq, 0));
        __m128 vResult = _mm_div_ps(aXM, vLength);
        __m128 vNotInfinity = _mm_cmpneq_ps(vLength, DirectX_g_XMInfinity);
        __m128 vNotZero = DirectX::XMVectorNotEqual(vLength, DirectX::XMVectorZero());
        return DirectX::XMVectorAndInt(DirectX::XMVectorAndInt(vResult, vNotZero), vNotInfinity);
    }

    void Unitize() { *this = NormalizeXM(*this); }
    float UnitizeGetLength();
    NiPoint3A Cross(const NiPoint3A& pt) const;
    NiPoint3A UnitCross(const NiPoint3A& pt) const;
    float Length() const;
    float SqrLength() const;
    float Dot(const NiPoint3A& pt) const { return _mm_cvtss_f32(DirectX::XMVector3Dot(*this, pt)); }
    bool CloseEnough(const NiPoint3A& aptOther, float afDelta) const;

    uint8_t unknown00c[0x4];
};

// src: PC_PDB_2019 0x1404ac180
void BGSImpactData::CalculateOrientationVector(BGSImpactData::ORIENTATION aeOrientation, const NiPoint3A& arProjectileMovement, const NiPoint3A& arSurfaceNormal, bool abBackface, NiPoint3A& arOrientationVec)
{
    switch (aeOrientation)
    {
    case ORIENT_SURFACE_NORMAL:
        arOrientationVec = arSurfaceNormal;
        break;
    case ORIENT_PROJ_VECTOR:
        arOrientationVec = abBackface ? arProjectileMovement : -arProjectileMovement;
        break;
    case ORIENT_PROJ_REFLECT:
        if (abBackface)
        {
            arOrientationVec = arProjectileMovement;
        }
        else
        {
            NiPoint3A normalVec = arSurfaceNormal;
            normalVec.Unitize();
            arOrientationVec = arProjectileMovement - normalVec * (arProjectileMovement.Dot(normalVec) * 2.0f);
        }
        break;
    default:
        arOrientationVec = arSurfaceNormal;
        break;
    }
    arOrientationVec.Unitize();
}
}   // namespace ns_BGSImpactData_CalculateOrientationVector

// @f4 0x1404ac2d0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSHazard_DEFINED")
namespace ns_TESForm_InitItemTT_BGSHazard_TESForm_DefaultFormIDResolver_BGSHazard {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSHazard_DEFINED
#define F4_FORM_REFERENCE_BGSHazard_DEFINED
class BGSHazard : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSHazard_TESForm_DefaultFormIDResolver_BGSHazard(FormReference<BGSHazard>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool bresult = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSHazard*>(form);
        bresult = apData.form != 0;
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSHazard_TESForm_DefaultFormIDResolver_BGSHazard
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSHazard_DEFINED")

// @f4 0x1404ac350  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_BGSImpactData_103_ctor {
class BGSImpactData;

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
ConcreteFormFactory<BGSImpactData, 103>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(103, this);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_ctor

// @f4 0x1404ac3c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_BGSImpactData_103_dtor {
class BGSImpactData;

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
ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(103);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_dtor

// @f4 0x1404ac420  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSHazard_operator_call {
// src: RTTI
class BGSHazard : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSHazard.
BGSHazard* TESForm_DefaultFormIDResolver_BGSHazard_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSHazard*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSHazard_operator_call

// @f4 0x1404ac460
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_BGSImpactData_103_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSImpactData;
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

ConcreteFormFactory<BGSImpactData, 103>* ConcreteFormFactory_BGSImpactData_103_scalar_deleting_dtor(ConcreteFormFactory<BGSImpactData, 103>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ac4d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSImpactData;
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

ConcreteFormFactory<BGSImpactData, 103>* ConcreteObjectFormFactory_BGSImpactData_103_44_6_scalar_deleting_dtor(ConcreteFormFactory<BGSImpactData, 103>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSImpactData, 103>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404ac540
namespace ns_BGSImpactData_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

void DecalData_dtor(void* member);

// The form base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESForm {
public:
    virtual void Unk00();
    uint64_t SourceFiles_pArray;
    uint64_t unk10;
    uint64_t unk18;
};

// The model base of BGSImpactData; its destructor runs out of line.  src: RTTI
class TESModel {
public:
    virtual void Unk00();
};

class BGSImpactData;
void TESModel_dtor(TESModel* model);
void TESForm_dtor(BGSImpactData* form);

// Impact data: what a hit on a material looks and sounds like.  src: RTTI
class BGSImpactData : public TESForm, public TESModel {
public:
    ~BGSImpactData() {
        DecalData_dtor(reinterpret_cast<char*>(this) + 0x98);
        TESModel_dtor(this);
        TESForm_dtor(this);
    }
    virtual void Unk00();
};

// Deleting destructor: destroys the impact data, then frees it when bit 0 of flags is set.
BGSImpactData* BGSImpactData_scalar_deleting_dtor(BGSImpactData* data, uint32_t flags) {
    data->~BGSImpactData();
    if (flags & 1) {
        GetMemoryManager().Deallocate(data, false);
    }
    return data;
}
}   // namespace ns_BGSImpactData_scalar_deleting_dtor

// @f4 0x1404ac5e0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_BGSImpactData_103_Create {
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void* MemoryManager_Allocate(Cache* cache, int size, int a3, int a4);
void BGSImpactData_ctor(void* entry);

// Allocates a 0xC0-byte cache entry and hands it to the initializer.
void ConcreteFormFactory_BGSImpactData_103_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* entry = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0xc0, 0, 0);
    if (entry)
        BGSImpactData_ctor(entry);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_Create

// @f4 0x1404ac640  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_BGSImpactData_103_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSImpactData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSImpactDataFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(IPCT_ID);
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_GetFormID

// @f4 0x1404ac650  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_BGSImpactData_103_GetFormName {
struct ConcreteFormFactory_BGSImpactData_103 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_BGSImpactData_103_GetFormName(ConcreteFormFactory_BGSImpactData_103* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_BGSImpactData_103_GetFormName

// @f4 0x1404ac660  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSImpactData factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSImpactDataFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(CATEGORY_EFFECT);
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectCategory

// @f4 0x1404ac670  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectName {
struct ConcreteObjectFormFactory_BGSImpactData_103_44_6 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectName(ConcreteObjectFormFactory_BGSImpactData_103_44_6* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectName

// @f4 0x1404ac680  shared/formcomponents/TESForm.h:234
class ImpactDataFormFactory
{
public:
    unsigned int ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectType() const;
};

// The factory's registered object type for BGSImpactData.
unsigned int ImpactDataFormFactory::ConcreteObjectFormFactory_BGSImpactData_103_44_6_GetObjectType() const
{
    return OBJECT_IMPACTDATA;
}

// @f4 0x1404ac690  shared/tesforms/gameplay/BGSImpactData.h:133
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
    unsigned char cFormType;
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
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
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
    bool flag : 1;
};
bool BGSImpactData_GetUseTextureSetDecalData(const Record* record)
{
    return record->flag;
}

// @f4 0x1404ac6a0  shared/tesforms/gameplay/BGSImpactData.h:219
namespace ns_BGSImpactData_SetDecalTextureSet {
class BGSTextureSet;
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* pDecalTextureSet;
    void SetDecalTextureSet(BGSTextureSet* value);
};

void BGSImpactData::SetDecalTextureSet(BGSTextureSet* apSet) {
    pDecalTextureSet = apSet;
}
}   // namespace ns_BGSImpactData_SetDecalTextureSet

// @f4 0x1404ac6b0  shared/tesforms/gameplay/BGSImpactData.h:240
namespace ns_BGSImpactData_SetExplosion {
class BGSExplosion;
struct BGSImpactData {
    char m_pad_0x0[0x88];
    void* pExplosion;
    void SetExplosion(BGSExplosion* v);
};

void BGSImpactData::SetExplosion(BGSExplosion* apExplosion) { pExplosion = apExplosion; }
}   // namespace ns_BGSImpactData_SetExplosion

// @f4 0x1404ac6c0  shared/tesforms/gameplay/BGSImpactData.h:244
namespace ns_BGSImpactData_SetHazard {
class BGSHazard;
struct BGSImpactData {
    char m_pad_0x0[0x90];
    void* pHazard;
    void SetHazard(BGSHazard* v);
};

void BGSImpactData::SetHazard(BGSHazard* apHazard) { pHazard = apHazard; }
}   // namespace ns_BGSImpactData_SetHazard

// @f4 0x1404ac6d0  shared/tesforms/gameplay/BGSImpactData.h:223
namespace ns_BGSImpactData_SetSecondaryDecalTextureSet {
class BGSTextureSet;
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pDecalTextureSet;
    void* pDecalTextureSet2;
    void SetSecondaryDecalTextureSet(BGSTextureSet* value);
};

void BGSImpactData::SetSecondaryDecalTextureSet(BGSTextureSet* apSet) {
    pDecalTextureSet2 = apSet;
}
}   // namespace ns_BGSImpactData_SetSecondaryDecalTextureSet

// @f4 0x1404ac6e0  shared/tesforms/gameplay/BGSImpactData.h:227
struct BGSImpactData {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t cModel;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t pDecalTextureSet;
    uint64_t pDecalTextureSet2;
    void* pSound1;
    void SetSound1(BGSSoundDescriptorForm* value);
};

void BGSImpactData::SetSound1(BGSSoundDescriptorForm* value) {
    pSound1 = value;
}

// @f4 0x1404ac6f0  shared/tesforms/gameplay/BGSImpactData.h:232
namespace ns_BGSImpactData_SetSound2 {
class BGSSoundDescriptorForm;
struct BGSImpactData {
    char m_pad_0x0[0x80];
    void* pSound2;
    void SetSound2(BGSSoundDescriptorForm* v);
};

void BGSImpactData::SetSound2(BGSSoundDescriptorForm* apSound) { pSound2 = apSound; }
}   // namespace ns_BGSImpactData_SetSound2

// @f4 0x1429cfd70  shared/tesforms/gameplay/BGSImpactData.cpp:36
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
