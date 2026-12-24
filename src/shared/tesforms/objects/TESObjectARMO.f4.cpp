// Functions of shared/tesforms/objects/TESObjectARMO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140331710
namespace ns_TESObjectARMO_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESEnchantableForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESEnchantableForm();
    virtual ~TESEnchantableForm();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESBipedModelForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESBipedModelForm();
    virtual ~TESBipedModelForm();
    uint8_t pad08[0x100];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSEquipType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSEquipType();
    virtual ~BGSEquipType();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBipedObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBipedObjectForm();
    virtual ~BGSBipedObjectForm();
    uint8_t pad08[0x8];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSBlockBashData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSBlockBashData();
    virtual ~BGSBlockBashData();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESDescription : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESDescription();
    virtual ~TESDescription();
    uint8_t pad08[0x10];
};
// A part of a form.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSInstanceNamingRulesForm();
    virtual ~BGSInstanceNamingRulesForm();
    uint8_t pad08[0x8];
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};
// The base of an object's instance data.  src: PC_PDB_2019 (class name)
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    Allocator allocator;
    BSTArrayBase base;
};
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

// A piece of armor or clothing.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectARMO();
    virtual ~TESObjectARMO();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();

    // The armor's own instance data.  src: PC_PDB_2019 (class name); layout src: reasoned
    class InstanceData : public TBO_InstanceData {
    public:
        InstanceData()
            : enchantments(0), materialSwaps(0), blockBashData(0), keywords(0), damageTypes(0), actorValues(0),
              weight(0.0f), colorRemappingIndex(3.402823466e+38f), value(0), health(0), rating(0), stagger(0)
        {
        }
        void* enchantments;          // +10
        void* materialSwaps;         // +18
        void* blockBashData;         // +20
        void* keywords;              // +28
        void* damageTypes;           // +30
        void* actorValues;           // +38
        float weight;                // +40
        float colorRemappingIndex;   // +44
        uint32_t value;              // +48
        uint32_t health;             // +4C
        uint32_t rating;             // +50
        uint32_t stagger;            // +54
    };

    InstanceData data;                                      // +250
    // BSTArray<TESObjectARMO::ArmorAddon>; the element type is not needed here.
    BSTArray<void*, BSTArrayHeapAllocator> ModelArray;      // +2A8
    TESObjectARMO* pTemplate;                               // +2C0
    BGSAttachParentArray AttachParents;                     // +2C8
};

// Builds an empty armor form and sets its data to the defaults.
// src: PC_PDB_2019 0x140331710
TESObjectARMO::TESObjectARMO()
{
    formType = 0x1d;
    InitializeData();
}
}   // namespace ns_TESObjectARMO_ctor

// @f4 0x140331c80
namespace ns_TESObjectARMO_Load {
class BGSAttachParentArray;
class BGSDestructibleObjectForm;
class BGSKeywordForm;
class BGSMessageIcon;
class BGSModelMaterialSwap;
class TESDescription;
class TESFile;
class TESForm;
class TESFullName;
class TESModel;
class TESTexture;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

class TESFile {
public:
  char fileState[0x2b0];
  unsigned short formVersion;
  char chunkHeader[6];
  unsigned uiChunkSize;
};
extern int TESFile_GetTESForm(TESFile *self);
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern int TESFile_GetTESChunk(TESFile *self);
extern bool TESFile_GetChunkData_char(TESFile *self, char *apData);
extern bool TESFile_NextChunk(TESFile *self);
extern void BGSMessageIcon_SetMessageIconTextureName(BGSMessageIcon *self, char const *apTexture);
extern void TESTexture_SetTextureName(TESTexture *self, char const *apTextureName);
extern void BGSTypedFormValuePair_Load(void *arpPairs, class TESFile *apFile);
extern bool TESFile_GetChunkData_void_u_int(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void TESForm_LoadVMData(TESForm const *self, class TESFile *apFile);
extern void TESDescription_LoadDescriptionData(class TESDescription *apDesc, class TESFile *apFile);
extern void BGSModelMaterialSwap_LoadColorRemappingIndexChunk(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void BGSMod_Template_Items_Load(void *self, class TESFile *apFile);
extern void BGSAttachParentArray_Load_TESFile_TESForm(BGSAttachParentArray *self, class TESFile *apFile,
                          class TESForm *apOwner);
extern void TESObjectARMO_InstanceData_Load(void *self, class TESFile *apFile);
extern void TESFullName_LoadFullNameChunk(class TESFullName *apFullName, class TESFile *apFile);
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase *self, void *arFunctor,
                                  unsigned int auiAllocSize,
                                  unsigned int auiElemSize);
extern void BGSModelMaterialSwap_LoadModelMaterialSwapChunk(class BGSModelMaterialSwap *apModel,
                          class TESFile *apFile);
extern void TESForm_LoadSoundTagComponent(TESForm *self, class TESFile *apFile);
extern void TESModel_LoadModelChildDataChunk(class TESModel *apModel, class TESFile *apFile);
extern void BGSKeywordForm_Load(BGSKeywordForm *self, class TESFile *apFile);
extern void BGSDestructibleObjectForm_LoadChunk(class BGSDestructibleObjectForm *apDestruct,
                          class TESFile *apFile);
class TESForm {
public:
  virtual ~TESForm();
  virtual void Reserved1();
  virtual void Reserved2();
  virtual void Reserved3();
  virtual void Reserved4();
  virtual void Reserved5();
  virtual void Reserved6();
  virtual void Reserved7();
  virtual void ClearData();
  virtual void Reserved9();
  virtual void Reserved10();
  virtual void Reserved11();
  virtual void Reserved12();
  virtual void Reserved13();
  virtual void Reserved14();
  virtual void Reserved15();
  virtual void Reserved16();
  virtual void Reserved17();
  virtual void Reserved18();
  virtual void Reserved19();
  virtual void Reserved20();
  virtual void Reserved21();
  virtual void Reserved22();
  virtual void Reserved23();
  virtual void Reserved24();
  virtual void Reserved25();
  virtual void Reserved26();
  virtual void Reserved27();
  virtual void Reserved28();
  virtual void Reserved29();
  virtual void Reserved30();
  virtual void Reserved31();
  virtual void Reserved32();
  virtual void Reserved33();
  virtual void Reserved34();
  virtual void Reserved35();
  virtual void Reserved36();
  virtual void Reserved37();
  virtual void Reserved38();
  virtual void Reserved39();
  virtual void Reserved40();
  virtual void Reserved41();
  virtual void Reserved42();
  virtual void LoadBoundObjectData(TESFile *);
  virtual void Reserved44();
  virtual void LoadPreviewTransform(TESFile *);
  virtual void Reserved46();
  virtual void Reserved47();
  virtual void Reserved48();
  virtual void Reserved49();
  virtual void Reserved50();
  virtual void Reserved51();
  virtual void Reserved52();
  virtual void Reserved53();
  virtual void Reserved54();
  virtual void Reserved55();
  virtual void Reserved56();
  virtual void Reserved57();
  virtual void Reserved58();
  virtual bool SetFormEditorID(const char *);
  virtual void Reserved60();
  virtual void Reserved61();
  virtual void Reserved62();
  virtual void Reserved63();
  virtual void Reserved64();
  virtual void Reserved65();
  virtual void Reserved66();
  virtual void Reserved67();
  virtual void *GetObjectTemplate();
  char formData[0x18];
};

class TESObjectARMA;
class TESRace;
class EnchantmentItem;
class BGSSoundDescriptorForm;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSInstanceNamingRules;
class TESBoundObject : public TESForm {
  char boundState[0x68 - 0x20];
};
class TESFullName {
public:
  void *methods;
  void *strFullName;
};
class TESRaceForm {
public:
  void *methods;
  TESRace *pRace;
};
class TESEnchantableForm {
public:
  void *methods;
  EnchantmentItem *pFormEnchanting;
  unsigned short castingType, usEnchantmentAmount;
};
class BGSDestructibleObjectForm {
public:
  void *methods;
  void *pData;
};
class BGSPickupPutdownSounds {
public:
  void *methods;
  BGSSoundDescriptorForm *pPickupSound;
  BGSSoundDescriptorForm *pPutdownSound;
};
class TESModel {
public:
  void *methods;
  char state[40];
  void SetModel(const char *path) {
    typedef void (*Fn)(TESModel *, const char *);
    static_cast<Fn *>(methods)[8](this, path);
  }
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture {
public:
  void *methods;
  void *TextureName;
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
public:
  void *methods;
  TESIcon icon;
};
class TESBipedModelForm {
public:
  void *methods;
  BGSModelMaterialSwap worldModel[2];
  TESIcon inventoryIcon[2];
  BGSMessageIcon messageIcon[2];
  TESModel ConstraintTemplate;
};
class BGSEquipType {
public:
  void *methods;
  BGSEquipSlot *pEquipSlot;
  void SetEquipSlot(BGSEquipSlot *slot) {
    typedef void (*Fn)(BGSEquipType *, BGSEquipSlot *);
    static_cast<Fn *>(methods)[8](this, slot);
  }
};
class BGSBipedObjectForm {
public:
  void *methods;
  unsigned slotMask, flags;
};
class BGSBlockBashData {
public:
  void *methods;
  BGSImpactDataSet *pImpactDataSet;
  BGSMaterialType *pMaterialType;
};
class BGSKeywordForm {
public:
  char state[32];
};
class TESDescription {
public:
  char state[24];
};
class BGSInstanceNamingRulesForm {
public:
  void *methods;
  BGSInstanceNamingRules *pInstanceNamingRules;
};
class BGSAttachParentArray {
public:
  char state[24];
};
struct ArrayAllocation {
  const void *methods;
  BSTArrayHeapAllocator *allocator;
};
extern const void *const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *const BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> struct BSTArray : public BSTArrayHeapAllocator {
  BSTArrayBase base;
};
class TESObjectARMO : public TESBoundObject {
public:
  TESFullName fullName;
  TESRaceForm raceForm;
  TESEnchantableForm enchantable;
  BGSDestructibleObjectForm destructible;
  BGSPickupPutdownSounds pickupPutdownSounds;
  TESBipedModelForm bipedModel;
  BGSEquipType equipType;
  BGSBipedObjectForm bipedObject;
  BGSBlockBashData blockBashData;
  BGSKeywordForm keywords;
  TESDescription description;
  BGSInstanceNamingRulesForm instanceNamingRules;

  struct InstanceData {
    char instanceState[0x30];
    void *pDamageTypesA;
    void *pActorValuesA;
    float fWeight, fColorRemappingIndex;
    unsigned uiValue, uiHealth, eStaggerRating;
    unsigned short usRating, usIndex;
  } data;
  struct ArmorAddon {
    unsigned short usIndex;
    TESObjectARMA *pArmorAddon;
  };
  BSTArray<ArmorAddon> ModelArray;
  TESObjectARMO *pTemplate;
  BGSAttachParentArray AttachParents;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x140331c80
bool TESObjectARMO::Load(TESFile *apFile) {
  unsigned char form = static_cast<unsigned char>(TESFile_GetTESForm(apFile));
  unsigned short usindex = 0;
  if (form != 29)
    return false;
  BSTArray<ArmorAddon> &models = ModelArray;
  if (models.data)
    models.base.size = 0;
  TESForm_LoadForm(this, apFile);
  TESForm_SetInitialized(this, false);
  while (int chunk = TESFile_GetTESChunk(apFile)) {
    switch (chunk) {
    case 'DIDE': {
      MemoryContext editorContext(0x62);
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_void_u_int(apFile, buffer, apFile->uiChunkSize);
      SetFormEditorID(buffer);
      break;
    }
    case 'DNBO':
      LoadBoundObjectData(apFile);
      break;
    case 'DAMV':
      TESForm_LoadVMData(this, apFile);
      break;
    case 'LMBO':
    case 'ETBO':
    case 'TLBO':
      if (void *items = GetObjectTemplate())
        BGSMod_Template_Items_Load(items, apFile);
      break;
    case 'PCTS':
      TESForm_LoadSoundTagComponent(this, apFile);
      break;
    case 'NRTP':
      LoadPreviewTransform(apFile);
      break;
    case 'LLUF':
      TESFullName_LoadFullNameChunk(&fullName, apFile);
      break;
    case '2OCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      TESTexture_SetTextureName(&bipedModel.inventoryIcon[1], buffer);
      break;
    }
    case 'NOCI': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      TESTexture_SetTextureName(&bipedModel.inventoryIcon[0], buffer);
      break;
    }
    case '2CIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      BGSMessageIcon_SetMessageIconTextureName(&bipedModel.messageIcon[1], buffer);
      break;
    }
    case 'OCIM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      BGSMessageIcon_SetMessageIconTextureName(&bipedModel.messageIcon[0], buffer);
      break;
    }
    case '2DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.worldModel[0].SetModel(buffer);
      break;
    }
    case '4DOM': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.worldModel[1].SetModel(buffer);
      break;
    }
    case 'TCMB': {
      MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
      char *buffer = scrap.pPtr;
      TESFile_GetChunkData_char(apFile, buffer);
      bipedModel.ConstraintTemplate.SetModel(buffer);
      break;
    }
    case 'C2OM':
      BGSModelMaterialSwap_LoadColorRemappingIndexChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'S2OM':
      BGSModelMaterialSwap_LoadModelMaterialSwapChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'T2OM':
      TESModel_LoadModelChildDataChunk(&bipedModel.worldModel[0], apFile);
      break;
    case 'C4OM':
      BGSModelMaterialSwap_LoadColorRemappingIndexChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'S4OM':
      BGSModelMaterialSwap_LoadModelMaterialSwapChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'T4OM':
      TESModel_LoadModelChildDataChunk(&bipedModel.worldModel[1], apFile);
      break;
    case 'DRNI': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      instanceNamingRules.pInstanceNamingRules =
          reinterpret_cast<BGSInstanceNamingRules *>(static_cast<size_t>(id));
      break;
    }
    case 'MANZ': {
      unsigned uiputdownTemp = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uiputdownTemp, 4);
      pickupPutdownSounds.pPutdownSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uiputdownTemp));
      break;
    }
    case 'MANY': {
      unsigned uipickupTemp = 0;
      TESFile_GetChunkData_void_u_int(apFile, &uipickupTemp, 4);
      pickupPutdownSounds.pPickupSound =
          reinterpret_cast<BGSSoundDescriptorForm *>(
              static_cast<size_t>(uipickupTemp));
      break;
    }
    case 'MANR': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      raceForm.pRace = reinterpret_cast<TESRace *>(static_cast<size_t>(id));
      break;
    }
    case 'MANT': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      pTemplate = reinterpret_cast<TESObjectARMO *>(static_cast<size_t>(id));
      break;
    }
    case 'MTIE': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      enchantable.pFormEnchanting =
          reinterpret_cast<EnchantmentItem *>(static_cast<size_t>(id));
      break;
    }
    case 'SDIB': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      blockBashData.pImpactDataSet =
          reinterpret_cast<BGSImpactDataSet *>(static_cast<size_t>(id));
      break;
    }
    case 'TMAB': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      blockBashData.pMaterialType =
          reinterpret_cast<BGSMaterialType *>(static_cast<size_t>(id));
      break;
    }

    case 'MANP':
    case 'DGPA':
    case 'MANG':
    case 'RPPA':
      BGSAttachParentArray_Load_TESFile_TESForm(&AttachParents, apFile, this);
      break;
    case 'ATAD': {
      struct OldData {
        unsigned value;
        float weight;
        unsigned health;
      } olddata;
      olddata.value = 0;
      olddata.weight = 0;
      olddata.health = 0;
      TESFile_GetChunkData_void_u_int(apFile, &olddata, sizeof(olddata));
      data.fWeight = olddata.weight;
      data.uiValue = olddata.value;
      data.uiHealth = olddata.health;
      break;
    }
    case 'AMAD':
      BGSTypedFormValuePair_Load(&data.pDamageTypesA, apFile);
      break;
    case 'GMVA':
      BGSTypedFormValuePair_Load(&data.pActorValuesA, apFile);
      break;
    case 'CMAD':
    case 'DTSD':
    case 'TSED':
      BGSDestructibleObjectForm_LoadChunk(&destructible, apFile);
      break;
    case 'CSED':
      TESDescription_LoadDescriptionData(&description, apFile);
      break;
    case 'LDOM': {
      unsigned id;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      ArmorAddon addon;
      addon.usIndex = usindex;
      addon.pArmorAddon =
          reinterpret_cast<TESObjectARMA *>(static_cast<size_t>(id));
      unsigned oldCapacity = models.capacity;
      ArrayAllocation f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, &models};
      unsigned index =
          BSTArrayBase_AddUninitialized(&models.base, &f, oldCapacity, sizeof(ArmorAddon));
      f.methods = BSTArrayBase_IAllocatorFunctor_vftable;
      new (static_cast<ArmorAddon *>(models.data) + index) ArmorAddon(addon);
      break;
    }
    case 'MANF':
      TESObjectARMO_InstanceData_Load(&data, apFile);
      if (apFile->formVersion < 68)
        data.usRating = static_cast<unsigned short>(data.usRating * 0.01f);
      break;
    case 'PYTE': {
      unsigned id = 0;
      TESFile_GetChunkData_void_u_int(apFile, &id, 4);
      equipType.SetEquipSlot(
          reinterpret_cast<BGSEquipSlot *>(static_cast<size_t>(id)));
      break;
    }
    case '2DOB':
    case 'TDMB':
      TESFile_GetChunkData_void_u_int(apFile, &bipedObject.slotMask, 4);
      break;
    case 'TMAE': {
      unsigned short stempval = 0;
      TESFile_GetChunkData_void_u_int(apFile, &stempval, 2);
      enchantable.usEnchantmentAmount = stempval;
      break;
    }
    case 'XDNI':
      TESFile_GetChunkData_void_u_int(apFile, &usindex, 2);
      break;
    case 'ZISK':
      BGSKeywordForm_Load(&keywords, apFile);
      break;
    }
    if (!TESFile_NextChunk(apFile))
      break;
  }
  return true;
}
}   // namespace ns_TESObjectARMO_Load

// @f4 0x140332660
namespace ns_TESObjectARMO_CopyHelper {
extern const void* const BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator functor for the length of one call. When it goes out of scope the functor's destructor
// leaves the table of its base class (BSTArrayBase::IAllocatorFunctor, at BSTArrayBase_IAllocatorFunctor_vftable) in the object.
template <class Allocator>
struct BSTArrayAllocatorFunctorScope {
    BSTArrayAllocatorFunctorScope(Allocator* allocator) : functor(allocator) {}
    ~BSTArrayAllocatorFunctorScope() { *reinterpret_cast<const void* const**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable; }

    BSTArrayAllocatorFunctor<Allocator> functor;
};

// The engine's dynamic array.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(data); }
    const T* GetData() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int uiIndex) const { return GetData()[uiIndex]; }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    // Makes room for one more element and returns its index, or -1 when the array could not grow.
    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctorScope<Allocator> scope(this);
        unsigned int uiIndex = capacity;
        uiIndex = BSTArrayBase::AddUninitialized(scope.functor, uiIndex, sizeof(T));
        return uiIndex;
    }

    unsigned int Add(const T& arValue)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFF) {
            new (GetData() + uiIndex) T(arValue);
        }
        return uiIndex;
    }
};

class TESObjectARMA;

class TESObjectARMO {
public:
    // The values of one armor instance.
    struct InstanceData {
        const InstanceData& operator=(const InstanceData& arOther);

        char unk00[0x58];
    };

    // One of the armor's models, with the index it is attached at.
    struct ArmorAddon {
        unsigned short usIndex;
        TESObjectARMA* pArmorAddon;
    };

    void CopyHelper(TESObjectARMO* apCopy);

    char unk000[0x250];
    InstanceData Data;
    BSTArray<ArmorAddon> ModelArray;
};

// src: PC_PDB_2019 0x140332660
void TESObjectARMO::CopyHelper(TESObjectARMO* apCopy)
{
    Data = apCopy->Data;
    ModelArray.Clear();
    for (unsigned int i = 0; i < apCopy->ModelArray.GetSize(); ++i) {
        ModelArray.Add(apCopy->ModelArray[i]);
    }
}
}   // namespace ns_TESObjectARMO_CopyHelper

// @f4 0x140334b10
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 29 (0x1d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectARMO;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_140334b10 {
public:
    IFormFactory_140334b10(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_140334b10();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_140334b10* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_140334b10 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_140334b10(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESObjectARMO, 29, 1, 1>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_ctor

// @f4 0x140334c90
namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMO, 29>::ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectARMO_29_1_1_dtor

// @f4 0x140334cf0
namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor {
// The destructor of ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESObjectARMO, 29>::ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESObjectARMO_29_1_1_dtor

// @f4 0x1429c5230
namespace ns_init_fPropModScaleArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c5230: fPropModScaleArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c5230 and its atexit
// destructor 0x142b64b20.
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
}   // namespace ns_init_fPropModScaleArmofColorRemappingIndex

// @f4 0x1429c52a0
namespace ns_init_fPropModScaleArmofWeight {
// src: PC_PDB_2019 0x1429c52a0: fPropModScaleArmofWeight. One definition, two functions: its dynamic initializer 0x1429c52a0 and its atexit
// destructor 0x142b64b60.
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
}   // namespace ns_init_fPropModScaleArmofWeight

// @f4 0x1429c5310
namespace ns_init_fPropModScaleArmouiHealth {
// src: PC_PDB_2019 0x1429c5310: fPropModScaleArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5310 and its atexit
// destructor 0x142b64ba0.
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
}   // namespace ns_init_fPropModScaleArmouiHealth

// @f4 0x1429c5380
namespace ns_init_fPropModScaleArmouiValue {
// src: PC_PDB_2019 0x1429c5380: fPropModScaleArmouiValue. One definition, two functions: its dynamic initializer 0x1429c5380 and its atexit
// destructor 0x142b64be0.
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
}   // namespace ns_init_fPropModScaleArmouiValue

// @f4 0x1429c53f0
namespace ns_init_fPropModScaleArmousIndex {
// src: PC_PDB_2019 0x1429c53f0: fPropModScaleArmousIndex. One definition, two functions: its dynamic initializer 0x1429c53f0 and its atexit
// destructor 0x142b64c20.
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
}   // namespace ns_init_fPropModScaleArmousIndex

// @f4 0x1429c5460
namespace ns_init_fPropModScaleArmousRating {
// src: PC_PDB_2019 0x1429c5460: fPropModScaleArmousRating. One definition, two functions: its dynamic initializer 0x1429c5460 and its atexit
// destructor 0x142b64c60.
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
}   // namespace ns_init_fPropModScaleArmousRating

// @f4 0x1429c5550
namespace ns_init_sPropModNameArmoEnchantment {
// src: PC_PDB_2019 0x1429c5550: sPropModNameArmoEnchantment. One definition, two functions: its dynamic initializer 0x1429c5550 and its atexit
// destructor 0x142b64cd0.
SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
}   // namespace ns_init_sPropModNameArmoEnchantment

// @f4 0x1429c55b0
namespace ns_init_sPropModNameArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c55b0: sPropModNameArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c55b0 and its atexit
// destructor 0x142b64d10.
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");
}   // namespace ns_init_sPropModNameArmofColorRemappingIndex

// @f4 0x1429c5610
namespace ns_init_sPropModNameArmofWeight {
// src: PC_PDB_2019 0x1429c5610: sPropModNameArmofWeight. One definition, two functions: its dynamic initializer 0x1429c5610 and its atexit
// destructor 0x142b64d50.
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
}   // namespace ns_init_sPropModNameArmofWeight

// @f4 0x1429c5670
namespace ns_init_sPropModNameArmouiHealth {
// src: PC_PDB_2019 0x1429c5670: sPropModNameArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5670 and its atexit
// destructor 0x142b64d90.
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");
}   // namespace ns_init_sPropModNameArmouiHealth

// @f4 0x1429c56d0
namespace ns_init_sPropModNameArmouiValue {
// src: PC_PDB_2019 0x1429c56d0: sPropModNameArmouiValue. One definition, two functions: its dynamic initializer 0x1429c56d0 and its atexit
// destructor 0x142b64dd0.
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");
}   // namespace ns_init_sPropModNameArmouiValue

// @f4 0x1429c5730
namespace ns_init_sPropModNameArmousIndex {
// src: PC_PDB_2019 0x1429c5730: sPropModNameArmousIndex. One definition, two functions: its dynamic initializer 0x1429c5730 and its atexit
// destructor 0x142b64e10.
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");
}   // namespace ns_init_sPropModNameArmousIndex

// @f4 0x1429c5790
namespace ns_init_sPropModNameArmousRating {
// src: PC_PDB_2019 0x1429c5790: sPropModNameArmousRating. One definition, two functions: its dynamic initializer 0x1429c5790 and its atexit
// destructor 0x142b64e50.
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
}   // namespace ns_init_sPropModNameArmousRating

// @f4 0x142b64b20
namespace ns_atexit_fPropModScaleArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c5230: fPropModScaleArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c5230 and its atexit
// destructor 0x142b64b20.
SettingT<GameSettingCollection> fPropModScaleArmofColorRemappingIndex("fPropModScaleArmofColorRemappingIndex", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmofColorRemappingIndex

// @f4 0x142b64b60
namespace ns_atexit_fPropModScaleArmofWeight {
// src: PC_PDB_2019 0x1429c52a0: fPropModScaleArmofWeight. One definition, two functions: its dynamic initializer 0x1429c52a0 and its atexit
// destructor 0x142b64b60.
SettingT<GameSettingCollection> fPropModScaleArmofWeight("fPropModScaleArmofWeight", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmofWeight

// @f4 0x142b64ba0
namespace ns_atexit_fPropModScaleArmouiHealth {
// src: PC_PDB_2019 0x1429c5310: fPropModScaleArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5310 and its atexit
// destructor 0x142b64ba0.
SettingT<GameSettingCollection> fPropModScaleArmouiHealth("fPropModScaleArmouiHealth", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmouiHealth

// @f4 0x142b64be0
namespace ns_atexit_fPropModScaleArmouiValue {
// src: PC_PDB_2019 0x1429c5380: fPropModScaleArmouiValue. One definition, two functions: its dynamic initializer 0x1429c5380 and its atexit
// destructor 0x142b64be0.
SettingT<GameSettingCollection> fPropModScaleArmouiValue("fPropModScaleArmouiValue", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmouiValue

// @f4 0x142b64c20
namespace ns_atexit_fPropModScaleArmousIndex {
// src: PC_PDB_2019 0x1429c53f0: fPropModScaleArmousIndex. One definition, two functions: its dynamic initializer 0x1429c53f0 and its atexit
// destructor 0x142b64c20.
SettingT<GameSettingCollection> fPropModScaleArmousIndex("fPropModScaleArmousIndex", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmousIndex

// @f4 0x142b64c60
namespace ns_atexit_fPropModScaleArmousRating {
// src: PC_PDB_2019 0x1429c5460: fPropModScaleArmousRating. One definition, two functions: its dynamic initializer 0x1429c5460 and its atexit
// destructor 0x142b64c60.
SettingT<GameSettingCollection> fPropModScaleArmousRating("fPropModScaleArmousRating", 1.0f);
}   // namespace ns_atexit_fPropModScaleArmousRating

// @f4 0x142b64ca0
namespace ns_atexit_sArmorFactory {
// Destroys the global ConcreteFormFactory<TESObjectARMO, 29>: clears the factory slot of form type 29 (0x1d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectARMO;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESObjectARMO (form type 29).
extern ConcreteFormFactory<TESObjectARMO, 29> sArmorFactory;

// Destroys the global factory at shutdown.
void atexit_sArmorFactory()
{
    sArmorFactory.ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sArmorFactory

// @f4 0x142b64cd0
namespace ns_atexit_sPropModNameArmoEnchantment {
// src: PC_PDB_2019 0x1429c5550: sPropModNameArmoEnchantment. One definition, two functions: its dynamic initializer 0x1429c5550 and its atexit
// destructor 0x142b64cd0.
SettingT<GameSettingCollection> sPropModNameArmoEnchantment("sPropModNameArmoEnchantment", "Enchantment");
}   // namespace ns_atexit_sPropModNameArmoEnchantment

// @f4 0x142b64d10
namespace ns_atexit_sPropModNameArmofColorRemappingIndex {
// src: PC_PDB_2019 0x1429c55b0: sPropModNameArmofColorRemappingIndex. One definition, two functions: its dynamic initializer 0x1429c55b0 and its atexit
// destructor 0x142b64d10.
SettingT<GameSettingCollection> sPropModNameArmofColorRemappingIndex("sPropModNameArmofColorRemappingIndex", "fColorRemappingIndex");
}   // namespace ns_atexit_sPropModNameArmofColorRemappingIndex

// @f4 0x142b64d50
namespace ns_atexit_sPropModNameArmofWeight {
// src: PC_PDB_2019 0x1429c5610: sPropModNameArmofWeight. One definition, two functions: its dynamic initializer 0x1429c5610 and its atexit
// destructor 0x142b64d50.
SettingT<GameSettingCollection> sPropModNameArmofWeight("sPropModNameArmofWeight", "fWeight");
}   // namespace ns_atexit_sPropModNameArmofWeight

// @f4 0x142b64d90
namespace ns_atexit_sPropModNameArmouiHealth {
// src: PC_PDB_2019 0x1429c5670: sPropModNameArmouiHealth. One definition, two functions: its dynamic initializer 0x1429c5670 and its atexit
// destructor 0x142b64d90.
SettingT<GameSettingCollection> sPropModNameArmouiHealth("sPropModNameArmouiHealth", "uiHealth");
}   // namespace ns_atexit_sPropModNameArmouiHealth

// @f4 0x142b64dd0
namespace ns_atexit_sPropModNameArmouiValue {
// src: PC_PDB_2019 0x1429c56d0: sPropModNameArmouiValue. One definition, two functions: its dynamic initializer 0x1429c56d0 and its atexit
// destructor 0x142b64dd0.
SettingT<GameSettingCollection> sPropModNameArmouiValue("sPropModNameArmouiValue", "uiValue");
}   // namespace ns_atexit_sPropModNameArmouiValue

// @f4 0x142b64e10
namespace ns_atexit_sPropModNameArmousIndex {
// src: PC_PDB_2019 0x1429c5730: sPropModNameArmousIndex. One definition, two functions: its dynamic initializer 0x1429c5730 and its atexit
// destructor 0x142b64e10.
SettingT<GameSettingCollection> sPropModNameArmousIndex("sPropModNameArmousIndex", "usIndex");
}   // namespace ns_atexit_sPropModNameArmousIndex

// @f4 0x142b64e50
namespace ns_atexit_sPropModNameArmousRating {
// src: PC_PDB_2019 0x1429c5790: sPropModNameArmousRating. One definition, two functions: its dynamic initializer 0x1429c5790 and its atexit
// destructor 0x142b64e50.
SettingT<GameSettingCollection> sPropModNameArmousRating("sPropModNameArmousRating", "usRating");
}   // namespace ns_atexit_sPropModNameArmousRating
