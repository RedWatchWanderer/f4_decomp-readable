// Functions of shared/magic/AlchemyItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140069b10
namespace ns_AlchemyItem_dtor {
// AlchemyItem::~AlchemyItem // src: PDB 1.10.155
// Restores the AlchemyItem subobject vftables, releases owned data, then destroys each base in reverse order.

extern void MagicItem_RemoveAllEffects(void* self);   // MagicItem::RemoveAllEffects
extern void TESForm_ClearData(void* self);   // TESForm::ClearData
extern void TESTexture_dtor(void* self);   // TESTexture::~TESTexture
extern void BSFixedStringCS_dtor(void* self);   // BSFixedStringCS::~BSFixedStringCS
extern void BGSCraftingUseSound_dtor(void* self);   // BGSCraftingUseSound::~BGSCraftingUseSound
extern void BGSPickupPutdownSounds_dtor(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void BGSDestructibleObjectForm_dtor(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void TESWeightForm_dtor(void* self);   // TESWeightForm::~TESWeightForm
extern void BGSMessageIcon_dtor(void* self);   // BGSMessageIcon::~BGSMessageIcon
extern void BGSModelMaterialSwap_dtor(void* self);   // BGSModelMaterialSwap::~BGSModelMaterialSwap
extern void MagicItem_dtor(void* self);   // MagicItem::~MagicItem

extern const unsigned char BaseFormComponent_vftable[];  // BaseFormComponent vftable
extern const unsigned char AlchemyItem_vftable[];
extern const unsigned char AlchemyItem_vftable_2[];
extern const unsigned char AlchemyItem_vftable_3[];
extern const unsigned char AlchemyItem_vftable_4[];
extern const unsigned char AlchemyItem_vftable_5[];
extern const unsigned char AlchemyItem_vftable_6[];
extern const unsigned char AlchemyItem_vftable_7[];
extern const unsigned char AlchemyItem_vftable_8[];
extern const unsigned char AlchemyItem_vftable_9[];
extern const unsigned char AlchemyItem_vftable_10[];
extern const unsigned char AlchemyItem_vftable_11[];
extern const unsigned char AlchemyItem_vftable_12[];
extern const unsigned char AlchemyItem_vftable_13[];

struct VftHolder {
    void* vftable;
};

struct BSFixedStringData {
    void* data;
};

struct TESTextureSub {
    void* vftable;
};

struct AlchemyItem {
    VftHolder magicItem;              // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    char pad070[0x8];                 // 0x070
    VftHolder keywordForm;            // 0x078
    VftHolder keywordBase;            // 0x080
    char pad088[0x48];                // 0x088
    VftHolder materialSwap;           // 0x0d0
    char pad0d8[0x38];                // 0x0d8
    VftHolder icon;                   // 0x110
    char pad118[0x8];                 // 0x118
    VftHolder messageIconForm;        // 0x120
    char pad128[0x10];                // 0x128
    VftHolder weightForm;             // 0x138
    char pad140[0x8];                 // 0x140
    VftHolder equipType;              // 0x148
    char pad150[0x8];                 // 0x150
    VftHolder destructible;           // 0x158
    char pad160[0x8];                 // 0x160
    VftHolder pickupPutdown;          // 0x168
    char pad170[0x10];                // 0x170
    VftHolder craftingUseSound;       // 0x180
    char pad188[0x8];                 // 0x188
    VftHolder description;            // 0x190
    char pad198[0x30];                // 0x198
    BSFixedStringData strAddictionNameStringData; // 0x1c8
    TESTextureSub messageIcon;        // 0x1d0
};

void AlchemyItem_dtor(AlchemyItem* self)
{
    self->magicItem.vftable = (void*)AlchemyItem_vftable;
    self->fullName.vftable = (void*)AlchemyItem_vftable_2;
    self->keywordForm.vftable = (void*)AlchemyItem_vftable_3;
    self->keywordBase.vftable = (void*)AlchemyItem_vftable_4;
    self->materialSwap.vftable = (void*)AlchemyItem_vftable_5;
    self->icon.vftable = (void*)AlchemyItem_vftable_6;
    self->messageIconForm.vftable = (void*)AlchemyItem_vftable_7;
    self->weightForm.vftable = (void*)AlchemyItem_vftable_8;
    self->equipType.vftable = (void*)AlchemyItem_vftable_9;
    self->destructible.vftable = (void*)AlchemyItem_vftable_10;
    self->pickupPutdown.vftable = (void*)AlchemyItem_vftable_11;
    self->craftingUseSound.vftable = (void*)AlchemyItem_vftable_12;
    self->description.vftable = (void*)AlchemyItem_vftable_13;

    MagicItem_RemoveAllEffects(self);
    TESForm_ClearData(self);
    TESTexture_dtor(&self->messageIcon);
    BSFixedStringCS_dtor(&self->strAddictionNameStringData);

    self->description.vftable = (void*)BaseFormComponent_vftable;
    BGSCraftingUseSound_dtor(&self->craftingUseSound);
    BGSPickupPutdownSounds_dtor(&self->pickupPutdown);
    BGSDestructibleObjectForm_dtor(&self->destructible);

    self->equipType.vftable = (void*)BaseFormComponent_vftable;
    TESWeightForm_dtor(&self->weightForm);
    BGSMessageIcon_dtor(&self->messageIconForm);
    TESTexture_dtor(&self->icon);
    BGSModelMaterialSwap_dtor(&self->materialSwap);

    return MagicItem_dtor(self);
}
}   // namespace ns_AlchemyItem_dtor

// @f4 0x140069ca0
namespace ns_AlchemyItem_InitializeData {
extern "C" void MagicItem_InitializeData(void*);

struct S {
    char unk00[0x1a8];
    int unk1a8;
    int unk1ac;
    uint64_t unk1b0;
    int unk1b8;
    char unk1bc[4];
    uint64_t unk1c0;
};

void AlchemyItem_InitializeData(S* self)
{
    self->unk1a8 = -1;
    self->unk1ac = 0;
    self->unk1b0 = 0;
    self->unk1b8 = 0;
    self->unk1c0 = 0;
    MagicItem_InitializeData(self);
}
}   // namespace ns_AlchemyItem_InitializeData

// @f4 0x140069ce0
namespace ns_AlchemyItem_ClearData {
void MagicItem_RemoveAllEffects(void* object);
void TESForm_ClearData(void* object);

void AlchemyItem_ClearData(void* object)
{
    MagicItem_RemoveAllEffects(object);
    TESForm_ClearData(object);
}
}   // namespace ns_AlchemyItem_ClearData

// @f4 0x140069d10
namespace ns_AlchemyItem_InitItemImpl {
class TESFile;

// The base of every game form.  src: modding community (layout), shared symbol map (member names)
class TESForm {
public:
    virtual void Unknown0();

    // Whether the form has already been through its post-load step.
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class SpellItem : public TESForm {
};

class BGSSoundDescriptorForm;

// An ingestible item.  src: RTTI (the class owning this virtual function)
class AlchemyItem : public TESForm {
public:
    void InitItemImpl();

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
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    SpellItem* addiction;
    uint64_t unk1B8;
    BGSSoundDescriptorForm* consumptionSound;
};

void MagicItem_InitItemImpl(AlchemyItem* item);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_u_int(uint32_t formID);

// Finishes loading the item: after the base class's step, the addiction spell and the consumption sound, which the
// record holds as form ids, are replaced by the forms they name.
// src: modding community (TESForm virtual function 0x16, InitItemImpl)
void AlchemyItem::InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }
    MagicItem_InitItemImpl(this);

    uint32_t formID;

    SpellItem* spell = addiction;
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(spell));
    if (formID) {
        AddCompileIndex(formID, GetFile(-1));
        spell = dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(formID));
    }
    addiction = spell;

    BGSSoundDescriptorForm* sound = consumptionSound;
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
    if (formID) {
        AddCompileIndex(formID, GetFile(-1));
        sound = BGSAudio_GetSoundDescriptor_u_int(formID);
    }
    consumptionSound = sound;
}
}   // namespace ns_AlchemyItem_InitItemImpl

// @f4 0x140069dd0
namespace ns_AlchemyItem_GetDefaultKeyword {
class AlchemyItem : public TESForm {
public:
    bool TESForm_QHasCurrents() const;
    const void* GetDefaultKeyword() const;
};

struct AlchemySharedDefaults;
extern AlchemySharedDefaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// src: RTTI for AlchemyItem, virtual slot 7.
const void* AlchemyItem::GetDefaultKeyword() const
{
    AlchemySharedDefaults* defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x790);
}
}   // namespace ns_AlchemyItem_GetDefaultKeyword

// @f4 0x140069df0
namespace ns_AlchemyItem_GetAssociatedSkill {
class AlchemyItem : public TESForm {
public:
    void* GetAssociatedSkill() const;
};
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

// src: RTTI for AlchemyItem, virtual slot 122.
void* AlchemyItem::GetAssociatedSkill() const
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace ns_AlchemyItem_GetAssociatedSkill

// @f4 0x140069e10
namespace ns_AlchemyItem_InitFromChunk {
extern "C" void TESFile_GetChunkDataStructStream_AlchemyItem_Data(void*, void*);

struct S {
    char unk00[0x1a8];
    int field;
};

void AlchemyItem_InitFromChunk(S* a, void* b)
{
    TESFile_GetChunkDataStructStream_AlchemyItem_Data(b, &a->field);
}
}   // namespace ns_AlchemyItem_InitFromChunk

// @f4 0x140069e30
namespace ns_AlchemyItem_LoadMagicItemChunk {
enum CHUNK_ID {
  DATA = 'ATAD',
  MODC = 'CDOM',
  DAMC = 'CMAD',
  DESC = 'CSED',
  MODD = 'DDOM',
  MOSD = 'DSOM',
  CUSD = 'DSUC',
  DSTD = 'DTSD',
  MODL = 'LDOM',
  DNAM = 'MAND',
  YNAM = 'MANY',
  ZNAM = 'MANZ',
  ICON = 'NOCI',
  MICO = 'OCIM',
  ETYP = 'PYTE',
  MODS = 'SDOM',
  MODT = 'TDOM',
  DEST = 'TSED'
};
class TESFile {
public:
  bool GetChunkData(void *, unsigned);
};
class TESForm {
public:
  virtual ~TESForm();
  void LoadData(TESFile *, void *, unsigned short);
};
class MagicItem : public TESForm {
  char formState[200];
};
class TESModel {
public:
  static void LoadModelChunk(TESModel *, TESFile *);
  void *methods;
  const char *cModel;
  void *pTexturesA;
  void *pMaterialsA;
  unsigned *pAddonsA;
  unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials,
      cFlags;
};
class BGSModelMaterialSwap : public TESModel {
public:
  class BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture {
public:
  void *methods;
  const char *texture;
  static void LoadTextureChunk(TESTexture *, TESFile *);
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
public:
  void *methods;
  TESIcon icon;
  static void LoadMessageIcon(BGSMessageIcon *, TESFile *);
};
class TESWeightForm {
  void *methods;
  float weight;
};
class BGSEquipType {
public:
  struct Methods {
    void *slots[8];
    void (*SetEquipSlot)(BGSEquipType *, size_t);
  } *methods;
  void *equipSlot;
  void setEquipSlot(size_t value) { methods->SetEquipSlot(this, value); }
};
class BGSDestructibleObjectForm {
  void *methods;
  void *destructibleData;

public:
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSPickupPutdownSounds {
public:
  void *methods;
  class BGSSoundDescriptorForm *pPickupSound, *pPutdownSound;
};
class BGSCraftingUseSound {
public:
  void *methods;
  size_t craftingUseSound;
};
class TESDescription {
  void *methods;
  unsigned uiFileOffset, uiChunkOffset;
  void *DescriptionText;

public:
  static void LoadDescriptionData(TESDescription *, TESFile *);
};
class BGSLocalizedString {
  void *text;

public:
  void LoadChunk(TESFile &);
};
extern bool ReadWidenedUnsignedValue(void *, unsigned __int64 *);
class AlchemyItem : public MagicItem,
                    public BGSModelMaterialSwap,
                    public TESIcon,
                    public BGSMessageIcon,
                    public TESWeightForm,
                    public BGSEquipType,
                    public BGSDestructibleObjectForm,
                    public BGSPickupPutdownSounds,
                    public BGSCraftingUseSound,
                    public TESDescription {
  struct Data {
    unsigned value, flags;
    class SpellItem *pAddictionItem;
    float fAddictionChance;
    BGSSoundDescriptorForm *pConsumptionSound;
    BGSLocalizedString strAddictionName;
  } data;
  TESIcon MessageIcon;

protected:
  virtual void LoadMagicItemChunk(TESFile *, CHUNK_ID);
};

// src: PC_PDB_2019 0x140069e30
void AlchemyItem::LoadMagicItemChunk(TESFile *apFile, CHUNK_ID apChunkID) {
  switch (apChunkID) {
  case DATA:
    LoadData(apFile, 0, 0);
    break;
  case MODC: {
    float fval = 0;
    apFile->GetChunkData(&fval, sizeof(fval));
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case MODD:
  case MOSD:
  case MODL:
  case MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case MODS: {
    unsigned uiid = 0;
    apFile->GetChunkData(&uiid, sizeof(uiid));
    static_cast<BGSModelMaterialSwap *>(this)->pSwapForm =
        reinterpret_cast<BGSMaterialSwap *>(size_t(uiid));
    break;
  }
  case ICON:
    TESTexture::LoadTextureChunk(static_cast<TESIcon *>(this), apFile);
    break;
  case MICO:
    BGSMessageIcon::LoadMessageIcon(this, apFile);
    break;
  case DAMC:
  case DSTD:
  case DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case DESC:
    TESDescription::LoadDescriptionData(this, apFile);
    break;
  case DNAM:
    data.strAddictionName.LoadChunk(*apFile);
    break;
  case CUSD:
    ReadWidenedUnsignedValue(apFile, &craftingUseSound);
    break;
  case YNAM: {
    unsigned uipickupTemp = 0;
    apFile->GetChunkData(&uipickupTemp, sizeof(uipickupTemp));
    pPickupSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uipickupTemp));
    break;
  }
  case ZNAM: {
    unsigned uiputdownTemp = 0;
    apFile->GetChunkData(&uiputdownTemp, sizeof(uiputdownTemp));
    pPutdownSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uiputdownTemp));
    break;
  }
  case ETYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, sizeof(uitempint));
    setEquipSlot(uitempint);
    break;
  }
  }
}
}   // namespace ns_AlchemyItem_LoadMagicItemChunk
