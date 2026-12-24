// Functions of shared/tesforms/objects/TESObjectACTI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x140327b50
namespace ns_TESObjectACTI_ctor {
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

class BGSSoundDescriptorForm;
class TESWaterForm;
// An activator.  src: PC_PDB_2019 (class name, bases and field names)
class TESObjectACTI : public TESBoundAnimObject, public TESFullName, public BGSModelMaterialSwap, public TESMagicTargetForm,
                      public BGSDestructibleObjectForm, public BGSOpenCloseForm, public BGSKeywordForm, public BGSPropertySheet,
                      public BGSForcedLocRefType, public BGSNativeTerminalForm, public BGSNavmeshableObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESObjectACTI();
    virtual ~TESObjectACTI();

    BGSSoundDescriptorForm* pSoundLoop;      // +128
    BGSSoundDescriptorForm* pSoundActivate;  // +130
    TESWaterForm* pWaterForm;                // +138
    uint16_t uiFlags;                        // +140
};

// Builds an empty activator and marks it initialized.
// src: PC_PDB_2019 0x140327b50
TESObjectACTI::TESObjectACTI()
{
    formType = 0x1b;
    pSoundLoop = 0;
    pSoundActivate = 0;
    pWaterForm = 0;
    uiFlags = 0;
    SetInitialized(true);
}
}   // namespace ns_TESObjectACTI_ctor

// @f4 0x140328160
namespace ns_TESObjectACTI_LoadActivatorData {
enum CHUNK_ID {
  CHUNK_ATTX = 0x58545441,
  CHUNK_CITC = 0x43544943,
  CHUNK_DAMC = 0x434d4144,
  CHUNK_DEST = 0x54534544,
  CHUNK_DSTD = 0x44545344,
  CHUNK_EDID = 0x44494445,
  CHUNK_FNAM = 0x4d414e46,
  CHUNK_FTYP = 0x50595446,
  CHUNK_FULL = 0x4c4c5546,
  CHUNK_KSIZ = 0x5a49534b,
  CHUNK_MODC = 0x43444f4d,
  CHUNK_MODD = 0x44444f4d,
  CHUNK_MODL = 0x4c444f4d,
  CHUNK_MODS = 0x53444f4d,
  CHUNK_MODT = 0x54444f4d,
  CHUNK_MOSD = 0x44534f4d,
  CHUNK_NTRM = 0x4d52544e,
  CHUNK_OBLT = 0x544c424f,
  CHUNK_OBML = 0x4c4d424f,
  CHUNK_OBND = 0x444e424f,
  CHUNK_OBTE = 0x4554424f,
  CHUNK_PRPS = 0x53505250,
  CHUNK_PTRN = 0x4e525450,
  CHUNK_RADR = 0x52444152,
  CHUNK_RNAM = 0x4d414e52,
  CHUNK_SNAM = 0x4d414e53,
  CHUNK_STCP = 0x50435453,
  CHUNK_VMAD = 0x44414d56,
  CHUNK_VNAM = 0x4d414e56,
  CHUNK_WNAM = 0x4d414e57
};

extern void *AllocateDefaultAlignedBytes(unsigned __int64);
namespace TESObjectACTIDefs {
struct RadioReceiverData {
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
  void *pSound;
  unsigned uiSettings;
  float fFrequency;
  bool bEnabled;
  bool bFlag;
  RadioReceiverData()
      : pSound(0), uiSettings(0), fFrequency(1.0f), bEnabled(true), bFlag(false) {}
};
}

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS) {
    etMemContextS = id;
  }
  ~MemoryContext() { etMemContextS = previous; }
};

class MemoryManager {
public:
  struct AutoScrapBuffer {
    char *pPtr;
    AutoScrapBuffer(unsigned __int64, unsigned __int64);
    ~AutoScrapBuffer();
  };
};

namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}

class TESFile;
class TESObjectACTI;
class BSFixedStringCS {
public:
  const char *pText;
  ~BSFixedStringCS();
};
class BGSLocalizedString : public BSFixedStringCS {
public:
  BGSLocalizedString();
  void LoadChunk(TESFile &);
};
class TESCondition {
public:
  void *pHead;
  TESCondition();
  void LoadCompact(TESFile *);
  static void *operator new(size_t n) { return AllocateDefaultAlignedBytes(n); }
};
namespace BGSMod {
namespace Template {
class Items {
public:
  void Load(TESFile *);
};
}
}

class TESFile {
public:
  CHUNK_ID GetTESChunk();
  bool GetChunkData(void *, unsigned);
  template <class T> bool GetChunkDataStructStream(T &);
  char pad0[0x2b8];
  unsigned uiChunkSize;
};

struct NoOpPreviousValueFunctor {};

inline unsigned HashKey(const unsigned &key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}

struct ConditionTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, TESCondition *const &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_TESCondition();
  __forceinline void SetAt(const unsigned &key, TESCondition *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_TESCondition();
  }
};
struct TextTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, const BGSLocalizedString &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_uint_BGSLocalizedString();
  __forceinline void SetAt(const unsigned &key, const BGSLocalizedString &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_uint_BGSLocalizedString();
  }
};
struct RadioTable {
  unsigned uiReserved, uiCapacity, uiFreeCount, uiFreeIndex;
  void *pSentinel, *pAllocator, *pEntries;
  bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(void *, unsigned, const unsigned &, TESObjectACTIDefs::RadioReceiverData *const &, NoOpPreviousValueFunctor &);
  void BSTScatterTableBase_Rehash_TESObjectACTIDefs();
  __forceinline void SetAt(const unsigned &key, TESObjectACTIDefs::RadioReceiverData *const &value) {
    NoOpPreviousValueFunctor handler;
    unsigned hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(pEntries, hash, key, value, handler))
      BSTScatterTableBase_Rehash_TESObjectACTIDefs();
  }
};
extern ConditionTable ConditionsMap_at_8;
extern TextTable AltActivateTextMap_at_8_TESObjectACTI;
extern RadioTable RadioReceiverDataMap_at_8;

class BGSSoundDescriptorForm;
class TESWaterForm;
class TESModel {
public:
  virtual ~TESModel();
  char pad0[0x28];
  static void LoadModelChunk(TESModel *, TESFile *);
};
class BGSModelMaterialSwap : public TESModel {
public:
  void *pMaterialSwap;
  float fColorRemappingIndex;
  unsigned pad1;
};
class TESFullName {
public:
  virtual ~TESFullName();
  char pad0[8];
  static void LoadFullNameChunk(TESFullName *, TESFile *);
};
class BGSDestructibleObjectForm {
public:
  virtual ~BGSDestructibleObjectForm();
  char pad0[8];
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSOpenCloseForm {
public:
  virtual ~BGSOpenCloseForm();
};
class BGSKeywordForm {
public:
  virtual ~BGSKeywordForm();
  char pad0[0x18];
  void Load(TESFile *);
};
class BGSPropertySheet {
public:
  virtual ~BGSPropertySheet();
  char pad0[8];
  static void Load(BGSPropertySheet *, TESFile *);
};
class BGSForcedLocRefType {
public:
  virtual ~BGSForcedLocRefType();
  void *pForcedType;
};
class BGSNativeTerminalForm {
public:
  virtual ~BGSNativeTerminalForm();
  void *pTerminal;
};
class BGSNavmeshableObject {
public:
  virtual ~BGSNavmeshableObject();
};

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
  virtual void Reserved8();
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
  virtual BGSMod::Template::Items *GetObjectTemplate();
  char pad0[0x0c];
  unsigned formID;
  char pad1[0x68 - 0x18];
  void LoadVMData(TESFile *) const;
  void LoadSoundTagComponent(TESFile *);
};
class TESBoundObject : public TESForm {};
class TESBoundAnimObject : public TESBoundObject {};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject {
public:
  BGSSoundDescriptorForm *pSoundLoop;
  BGSSoundDescriptorForm *pSoundActivate;
  TESWaterForm *pWaterForm;
  unsigned short uiFlags;
  TESCondition *GetConditions();
  void LoadActivatorData(TESFile *apFile);
};

// src: PC_PDB_2019 0x140328160
void TESObjectACTI::LoadActivatorData(TESFile *apFile) {
  unsigned uiid;
  if (apFile) {
  switch (apFile->GetTESChunk()) {
  case CHUNK_CITC: {
    TESCondition *pcond = GetConditions();
    if (!pcond) {
      TESCondition *pnewCond = new TESCondition();
      pcond = pnewCond;
      uiid = formID;
      ConditionsMap_at_8.SetAt(uiid, pnewCond);
    }
    pcond->LoadCompact(apFile);
    break;
  }
  case CHUNK_MODC: {
    float fval = 0.0f;
    apFile->GetChunkData(&fval, 4);
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case CHUNK_VMAD:
    LoadVMData(apFile);
    break;
  case CHUNK_OBND:
    LoadBoundObjectData(apFile);
    break;
  case CHUNK_EDID: {
    MemoryContext context(0x62);
    MemoryManager::AutoScrapBuffer scrap(apFile->uiChunkSize, 8);
    char *buffer = scrap.pPtr;
    apFile->GetChunkData(buffer, apFile->uiChunkSize);
    SetFormEditorID(buffer);
    break;
  }
  case CHUNK_FULL:
    TESFullName::LoadFullNameChunk(this, apFile);
    break;
  case CHUNK_MOSD:
  case CHUNK_MODD:
  case CHUNK_MODL:
  case CHUNK_MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case CHUNK_OBTE:
  case CHUNK_OBML:
  case CHUNK_OBLT: {
    BGSMod::Template::Items *pItems = GetObjectTemplate();
    if (pItems)
      pItems->Load(apFile);
    break;
  }
  case CHUNK_ATTX:
  case CHUNK_RNAM: {
    BGSLocalizedString text;
    text.LoadChunk(*apFile);
    uiid = formID;
    AltActivateTextMap_at_8_TESObjectACTI.SetAt(uiid, text);
    break;
  }
  case CHUNK_FNAM:
    apFile->GetChunkData(&uiFlags, 2);
    break;
  case CHUNK_SNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundLoop = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_VNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pSoundActivate = (BGSSoundDescriptorForm *)uitempint;
    break;
  }
  case CHUNK_WNAM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pWaterForm = (TESWaterForm *)uitempint;
    break;
  }
  case CHUNK_NTRM: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pTerminal = (void *)uitempint;
    break;
  }
  case CHUNK_FTYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    pForcedType = (void *)uitempint;
    break;
  }
  case CHUNK_MODS: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, 4);
    static_cast<BGSModelMaterialSwap *>(this)->pMaterialSwap = (void *)uitempint;
    break;
  }
  case CHUNK_PTRN:
    LoadPreviewTransform(apFile);
    break;
  case CHUNK_STCP:
    LoadSoundTagComponent(apFile);
    break;
  case CHUNK_PRPS:
    BGSPropertySheet::Load(this, apFile);
    break;
  case CHUNK_DAMC:
  case CHUNK_DSTD:
  case CHUNK_DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case CHUNK_KSIZ:
    BGSKeywordForm::Load(apFile);
    break;
  case CHUNK_RADR: {
    TESObjectACTIDefs::RadioReceiverData *pnewData = new TESObjectACTIDefs::RadioReceiverData();
    apFile->GetChunkDataStructStream(*pnewData);
    uiid = formID;
    RadioReceiverDataMap_at_8.SetAt(uiid, pnewData);
    break;
  }
  }
  }
}
}   // namespace ns_TESObjectACTI_LoadActivatorData

// @f4 0x14032a270
namespace ns_TESFile_GetChunkDataStructStream_TESObjectACTIDefs_RadioReceiverData {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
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
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_uint(SaveSource* a_source, void* a_data, uint32_t a_size);
void TESObjectACTIDefs_RadioReceiverData_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_TESObjectACTIDefs_RadioReceiverData(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_uint(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        TESObjectACTIDefs_RadioReceiverData_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_TESObjectACTIDefs_RadioReceiverData

// @f4 0x14032b300
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_ctor {
// The constructor of ConcreteObjectFormFactory<TESObjectACTI, 27, 0, 3>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 27 (0x1b); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESObjectACTI;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) LocalIFormFactory {
public:
    LocalIFormFactory(const char* a_name) : name(a_name) {}
    virtual ~LocalIFormFactory();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, LocalIFormFactory* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public LocalIFormFactory {
public:
    ConcreteFormFactory(const char* a_name) : LocalIFormFactory(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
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

template ConcreteObjectFormFactory<TESObjectACTI, 27, 0, 3>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_ctor

// @f4 0x1429c4d90
namespace ns_init_sWaterName {
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
}   // namespace ns_init_sWaterName

// @f4 0x142b64890
namespace ns_atexit_sActivatorFactory {
// Destroys the global ConcreteFormFactory<TESObjectACTI, 27>: clears the factory slot of form type 27 (0x1b), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESObjectACTI;  // src: RTTI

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

// The global factory for TESObjectACTI (form type 27).
extern ConcreteFormFactory<TESObjectACTI, 27> sActivatorFactory;

// Destroys the global factory at shutdown.
void atexit_sActivatorFactory()
{
    sActivatorFactory.ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sActivatorFactory

// @f4 0x142b648c0
namespace ns_atexit_sWaterName {
// src: PC_PDB_2019 0x1429c4d90: sWaterName. One definition, two functions: its dynamic initializer 0x1429c4d90 and its atexit
// destructor 0x142b648c0.
SettingT<GameSettingCollection> sWaterName("sWaterName", "Water");
}   // namespace ns_atexit_sWaterName
