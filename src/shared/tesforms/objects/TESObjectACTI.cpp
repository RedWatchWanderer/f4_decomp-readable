// Functions of shared/tesforms/objects/TESObjectACTI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "TESForm.h"
#include <new>
#include "BSTArray_inst.h"
#include "IKeywordFormBase.h"

// @f4 0x1403278f0
namespace ns_TESObjectACTI_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectACTI_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectACTI_lambda_3917b636_operator_call

// @f4 0x140327940
namespace ns_TESObjectACTI_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectACTI_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESObjectACTI_lambda_4b841932_operator_call

// @f4 0x1403279b0
namespace ns_TESObjectACTI_lambda_b4f61d57_operator_call {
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

int TESObjectACTI_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_TESObjectACTI_lambda_b4f61d57_operator_call

// @f4 0x140327a10
namespace ns_TESObjectACTI_lambda_8070c6ed_operator_call {
// TESObjectACTI_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t TESObjectACTI_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESObjectACTI_lambda_8070c6ed_operator_call(void* a_key, Item* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace ns_TESObjectACTI_lambda_8070c6ed_operator_call

// @f4 0x140327a50
namespace ns_TESObjectACTIDefs_RadioReceiverData_LoadFrom {
struct Stream
{
    char pad00[0x10];
    const uint8_t* cursor;      // 0x10
    uint16_t version;           // 0x18
};

struct Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;

    void Load(Stream* stream)
    {
        r = *stream->cursor++;
        g = *stream->cursor++;
        b = *stream->cursor++;
        a = *stream->cursor++;
    }
};

struct Tail
{
    uint8_t value;
    uint8_t extra;

    void Load(Stream* stream)
    {
        value = *stream->cursor++;
        if (stream->version >= 0x79)
            extra = *stream->cursor++;
    }
};

struct Record
{
    uint64_t id;
    Color colorA;
    Color colorB;
    Tail tail;

    void TESObjectACTIDefs_RadioReceiverData_LoadFrom(Stream* stream);
};

void Record::TESObjectACTIDefs_RadioReceiverData_LoadFrom(Stream* stream)
{
    uint32_t value = 0;
    if (stream->version >= 0x5c)
    {
        uint8_t* p = (uint8_t*)&value;
        p[0] = *stream->cursor++;
        p[1] = *stream->cursor++;
        p[2] = *stream->cursor++;
        p[3] = *stream->cursor++;
    }
    id = value;
    colorA.Load(stream);
    colorB.Load(stream);
    tail.Load(stream);
}
}   // namespace ns_TESObjectACTIDefs_RadioReceiverData_LoadFrom

// @f4 0x140327cd0
namespace ns_TESObjectACTI_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct TESObjectACTI;
struct Object2;

struct TESObjectACTI
{
    ~TESObjectACTI();
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    unsigned char m70; // +0x70
    uint8_t pad71[0x7];
    void* m78; // +0x78
    uint8_t pad80[0x38];
    void* mb8; // +0xb8
    uint8_t padc0[0x8];
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    uint8_t pade0[0x10];
    void* mf0; // +0xf0
    uint8_t padf8[0x8];
    void* m100; // +0x100
    uint8_t pad108[0x8];
    void* m110; // +0x110
    uint8_t pad118[0x8];
    Object2* m120; // +0x120
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char BaseFormComponent_vftable[];
extern unsigned char BGSOpenCloseForm_vftable[];
extern unsigned char TESObjectACTI_vftable_TESBoundAnimObject[];
extern unsigned char TESObjectACTI_vftable_TESFullName[];
extern unsigned char TESObjectACTI_vftable_BGSModelMaterialSwap[];
extern unsigned char TESObjectACTI_vftable_BGSDestructibleObjectForm[];
extern unsigned char TESObjectACTI_vftable_BGSOpenCloseForm[];
extern unsigned char TESObjectACTI_vftable_BaseFormComponent[];
extern unsigned char TESObjectACTI_vftable_IKeywordFormBase[];
extern unsigned char TESObjectACTI_vftable_BGSPropertySheet[];
extern unsigned char TESObjectACTI_vftable_BGSForcedLocRefType[];
extern unsigned char TESObjectACTI_vftable_BGSNativeTerminalForm[];
void* BGSModelMaterialSwap_dtor(void*);
void* BGSPropertySheet_dtor(void*);
void* BGSDestructibleObjectForm_dtor(void*);
void* BGSKeywordForm_dtor(void*);
void TESBoundAnimObject_dtor(void*);
void* BSFixedStringCS_dtor(void*);

// src: PC_PDB_2019 0x140327cd0
TESObjectACTI::~TESObjectACTI()
{
    this->m0 = TESObjectACTI_vftable_TESBoundAnimObject;
    this->m68 = TESObjectACTI_vftable_TESFullName;
    this->m78 = TESObjectACTI_vftable_BGSModelMaterialSwap;
    this->mb8 = TESObjectACTI_vftable_BGSDestructibleObjectForm;
    this->mc8 = TESObjectACTI_vftable_BGSOpenCloseForm;
    this->md0 = TESObjectACTI_vftable_BaseFormComponent;
    this->md8 = TESObjectACTI_vftable_IKeywordFormBase;
    this->mf0 = TESObjectACTI_vftable_BGSPropertySheet;
    this->m100 = TESObjectACTI_vftable_BGSForcedLocRefType;
    this->m110 = TESObjectACTI_vftable_BGSNativeTerminalForm;
    if (this->m120 != 0)
    {
        Object2* value = this->m120;
        if (_InterlockedDecrement((long*)&this->m120->m30) == 0)
        {
            value->vf0(1);
        }
    }
    this->m110 = BaseFormComponent_vftable;
    this->m100 = BaseFormComponent_vftable;
    BGSPropertySheet_dtor(&this->mf0);
    BGSKeywordForm_dtor(&this->md0);
    this->mc8 = BGSOpenCloseForm_vftable;
    BGSDestructibleObjectForm_dtor(&this->mb8);
    BGSModelMaterialSwap_dtor(&this->m78);
    BSFixedStringCS_dtor(&this->m70);
    this->m68 = BaseFormComponent_vftable;
    TESBoundAnimObject_dtor(this);
}
}   // namespace ns_TESObjectACTI_dtor

// @f4 0x140327e10
namespace ns_TESObjectACTI_InitializeData {
// Sets an activator form's data to its defaults: no sounds, no water form, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;
class TESWaterForm;

// src: RTTI (TESObjectACTI)
class TESObjectACTI
{
public:
    void InitializeData();

    unsigned char unknown000[0x128];
    BGSSoundDescriptorForm* soundLoop;
    BGSSoundDescriptorForm* soundActivate;
    TESWaterForm* waterForm;
    uint16_t flags;
};

void TESObjectACTI::InitializeData()
{
    soundLoop = 0;
    soundActivate = 0;
    waterForm = 0;
    flags = 0;
}
}   // namespace ns_TESObjectACTI_InitializeData

// @f4 0x140327e40
namespace ns_TESObjectACTI_ClearData {
struct TalkingActivatorRecord {
  void *formMethods;
  void *sourceFiles;
  unsigned flags, formID;
};
struct ActivatorEntry {
  unsigned key;
  void *value;
  ActivatorEntry *next;
};
struct FormEntryMap {
  unsigned tableState, capacity, freeCount, lastFree;
  ActivatorEntry *sentinel;
  void *allocator;
  ActivatorEntry *entries;
};
extern FormEntryMap AltActivateTextMap_at_8_TESObjectACTI, RadioReceiverDataMap_at_8, ConditionsMap_at_8;
extern void BSCRC32_GenerateCRC_2(unsigned *, unsigned, unsigned);
extern void BSFixedStringCS_dtor(void **);
extern void TESCondition_dtor(void *);
extern unsigned MemoryManager_Instance_uiinitFence;
struct FormHeap {
  void MemoryManager_UpdateInitState(unsigned *);
  void MemoryManager_Deallocate(void *, bool);
};
extern FormHeap MemoryManager_Instance_cbuffer;
// src: RTTI BGSTalkingActivator, virtual slot 8
void TESObjectACTI_ClearData(TalkingActivatorRecord *form) {
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    FormEntryMap &map = AltActivateTextMap_at_8_TESObjectACTI;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;

            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;
              BSFixedStringCS_dtor(&entry->value);
            } else {
              entry->next = 0;
              BSFixedStringCS_dtor(&entry->value);
              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;

            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    FormEntryMap &map = RadioReceiverDataMap_at_8;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(removed, false);
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
  {
    unsigned key = form->formID;
    unsigned hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    FormEntryMap &map = ConditionsMap_at_8;
    if (map.entries) {
      ActivatorEntry *entry = &map.entries[hash & (map.capacity - 1)];
      if (entry->next) {
        ActivatorEntry *previous = 0;
        do {
          if (entry->key == key) {
            ActivatorEntry *next = entry->next;
            void *removed = entry->value;
            if (next == map.sentinel) {
              if (previous)
                previous->next = map.sentinel;
              entry->next = 0;

            } else {
              entry->next = 0;

              memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
              next->next = 0;
            }
            ++map.freeCount;
            if (removed) {
              TESCondition_dtor(removed);
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
              MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(removed, false);
            }
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != map.sentinel);
      }
    }
  }
}
}   // namespace ns_TESObjectACTI_ClearData

// @f4 0x1403280d0
namespace ns_TESObjectACTI_Load {
// A plugin chunk type.  src: PC_PDB_2019 (CHUNK_ID)
enum CHUNK_ID {
    CHUNK_NONE = 0
};

// The plugin file being read.  src: f4decomp_symbols.json (TESFile methods)
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool NextChunk();
};

// A form read from a plugin.  src: PC_PDB_2019 TESForm, f4decomp_symbols.json (methods)
class TESForm {
public:
    void LoadForm(TESFile* apFile);
    void SetInitialized(bool abInit);

    virtual void Unk000();

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// The bases of an activator up to its navmesh base.  src: PC_PDB_2019 TESObjectACTI (BGSNavmeshableObject at +288)
class Unknown_Bases : public TESForm {
public:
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
};

// src: f4decomp_symbols.json (BGSNavmeshableObject::LoadEmbeddedNavmesh)
class BGSNavmeshableObject {
public:
    void LoadEmbeddedNavmesh(TESFile* apFile);

    virtual void Unk000();

    void* pEmbeddedNavmesh;
};

class BGSSoundDescriptorForm;
class TESWaterForm;

// An activator.  src: PC_PDB_2019 TESObjectACTI
class TESObjectACTI : public Unknown_Bases, public BGSNavmeshableObject {
public:
    virtual bool Load(TESFile* apFile);
    void LoadActivatorData(TESFile* apFile);

    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    uint16_t uiFlags;
};

// Reads the activator: the common form chunks, then its own data and its embedded navmesh per chunk.
// src: PC_PDB_2019 0x1403280d0
bool TESObjectACTI::Load(TESFile* apFile)
{
    LoadForm(apFile);
    SetInitialized(false);
    for (CHUNK_ID eChunk = apFile->GetTESChunk(); eChunk; eChunk = apFile->GetTESChunk()) {
        LoadActivatorData(apFile);
        LoadEmbeddedNavmesh(apFile);
        if (!apFile->NextChunk()) {
            break;
        }
    }
    return true;
}
}   // namespace ns_TESObjectACTI_Load

// @f4 0x140328840
namespace ns_TESObjectACTI_InitItemImpl {
// Finishes initializing an activator form the first time: unless form flag bit 3 is already set, initializes its
// components and then calls the form step that sets that flag.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESForm
{
public:
    bool TestFlag(uint32_t bit) const { return ((formFlags >> bit) & 1) != 0; }
    void SetInitialized(bool value);

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

// src: RTTI (TESObjectACTI)
class TESObjectACTI : public TESForm
{
public:
    void InitItemImpl();
    void InitActivatorData();
};

void TESObjectACTI::InitItemImpl()
{
    if (!TestFlag(3))
    {
        InitActivatorData();
        SetInitialized(true);
    }
}
}   // namespace ns_TESObjectACTI_InitItemImpl

// @f4 0x140328880
namespace ns_TESObjectACTI_InitActivatorData {
class TESFile;
class TESCondition;

class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
};

class TESWaterForm : public TESForm
{
};

class BGSSoundOutput : public TESForm
{
};

class BGSSoundDescriptorForm;

namespace BGSAudio
{
    BGSSoundDescriptorForm* GetSoundDescriptor(unsigned int auiFormID);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiStart);
}

class TESCondition
{
public:
    void InitItem(TESForm* apForm);
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();
    TESCondition* GetConditions();

    char cBaseData[0x110];
    BGSSoundDescriptorForm* pSoundLoop;
    BGSSoundDescriptorForm* pSoundActivate;
    TESWaterForm* pWaterForm;
    unsigned short uiFlags;
};

struct ActivatorSoundData
{
    union
    {
        unsigned int uiOutputModelID;
        BGSSoundOutput* pOutputModel;
    };
};

struct ActivatorSoundEntry
{
    unsigned int uiKey;
    ActivatorSoundData* pValue;
    ActivatorSoundEntry* pNext;
};

extern unsigned int RadioReceiverDataMap_uiSize;
extern ActivatorSoundEntry* RadioReceiverDataMap_pTerminator;
extern ActivatorSoundEntry* RadioReceiverDataMap_pTable;

inline bool GetActivatorSoundData(unsigned int auiKey, ActivatorSoundData*& arValue)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    ActivatorSoundEntry* pFound = 0;
    if (RadioReceiverDataMap_pTable)
    {
        ActivatorSoundEntry* pEntry = &RadioReceiverDataMap_pTable[uiHash & (RadioReceiverDataMap_uiSize - 1)];
        if (pEntry && pEntry->pNext != 0)
        {
            ActivatorSoundEntry* pSentinel = RadioReceiverDataMap_pTerminator;
            do
            {
                if (pEntry->uiKey == auiKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pSentinel);
        }
    }
    bool bFound = pFound != 0;
    if (bFound)
        arValue = pFound->pValue;
    return bFound;
}

// src: PC_PDB_2019 0x140328880
void TESObjectACTI::InitActivatorData()
{
    unsigned int uiID = (unsigned int)(unsigned __int64)pSoundLoop;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundLoop = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pSoundActivate;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pSoundActivate = BGSAudio::GetSoundDescriptor(uiID);
    }
    uiID = (unsigned int)(unsigned __int64)pWaterForm;
    if (uiID)
    {
        TESForm::AddCompileIndex(uiID, GetFile(-1));
        pWaterForm = dynamic_cast<TESWaterForm*>(TESForm::GetFormByNumericID(uiID));
    }

    ActivatorSoundData* pData;
    if (GetActivatorSoundData(uiFormID, pData) && pData)
    {
        uiID = pData->uiOutputModelID;
        if (uiID)
        {
            TESForm::AddCompileIndex(uiID, GetFile(-1));
            pData->pOutputModel = dynamic_cast<BGSSoundOutput*>(TESForm::GetFormByNumericID(uiID));
        }
    }

    TESCondition* pConditions = GetConditions();
    if (pConditions)
        pConditions->InitItem(this);
}
}   // namespace ns_TESObjectACTI_InitActivatorData

// @f4 0x140328a80
namespace ns_TESObjectACTI_IsSwitch {
extern void* kActivatorIsSwitch_pForm;

struct Interface
{
    virtual void unknown000();
    virtual bool unknown008(void* context, bool flag);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0xbd];
    Interface unknown0d8;
};

bool TESObjectACTI_IsSwitch(Object* object)
{
    if (kActivatorIsSwitch_pForm != NULL && object != NULL)
    {
        uint8_t value = object->unknown01a;
        if (value == 0x1b || value == 0x2a)
        {
            if (object->unknown0d8.unknown008(kActivatorIsSwitch_pForm, false))
                return true;
        }
    }
    return false;
}
}   // namespace ns_TESObjectACTI_IsSwitch

// @f4 0x140328ad0
namespace ns_TESObjectACTI_GetConditions {
struct IdEntry {
    uint32_t key;
    uint32_t field04;
    void* value;
    IdEntry* next;
};

extern IdEntry* ConditionsMap_pTable;
extern uint32_t ConditionsMap_uiSize;
extern IdEntry* ConditionsMap_pTerminator;

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);

void* TESObjectACTI_GetConditions(uint8_t* self)
{
    uint32_t key = *(uint32_t*)(self + 0x14);
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    void* value = 0;
    IdEntry* found = 0;
    if (ConditionsMap_pTable) {
        IdEntry* e = ConditionsMap_pTable + (size_t(hash) & (ConditionsMap_uiSize - 1));
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != ConditionsMap_pTerminator);
        }
    }
    {
        IdEntry* target = 0;
        if (found) {
            target = found;
        }
        if (target) {
            value = target->value;
        }
    }
    return value;
}
}   // namespace ns_TESObjectACTI_GetConditions

// @f4 0x140328b50
namespace ns_TESObjectACTI_GetConditions_2 {
struct Entry { uint32_t id; void* value; Entry* next; };
struct Subject { uint64_t u0; uint32_t u8, uC, u10; uint32_t key; };
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern Entry* ConditionsMap_pTable;
extern uint32_t ConditionsMap_uiSize;
extern Entry* ConditionsMap_pTerminator;

// src: PC_PDB_2019 0x140328b50
void* TESObjectACTI_GetConditions_2(Subject* self)
{
    uint32_t key = self->key;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    void* value = 0;
    Entry* result = 0;
    if (ConditionsMap_pTable) {
        Entry* e = ConditionsMap_pTable + ((size_t)hash & (ConditionsMap_uiSize - 1));
        if (e && e->next != result) {
            do {
                if (e->id == key) { result = e; break; }
                e = e->next;
            } while (e && e != ConditionsMap_pTerminator);
        }
    }
    Entry* found = result;
    if (found) value = found->value;
    return value;
}
}   // namespace ns_TESObjectACTI_GetConditions_2

// @f4 0x140328c60
namespace ns_TESObjectACTI_GetFullNameLength {
struct TESObjectACTI;

extern "C" uint32_t BGSLocalizedString_QLength(const void* name);

struct TESObjectACTI {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual const char* GetFullName() const;
    uint32_t TESObjectACTI_GetFullNameLength() const;
};

uint32_t TESObjectACTI::TESObjectACTI_GetFullNameLength() const {
    uint32_t len = BGSLocalizedString_QLength(reinterpret_cast<const char*>(this) + 8);
    if (len == 0) {
        const char* name = GetFullName();
        if (name && *name != static_cast<char>(len)) {
            len = static_cast<uint32_t>(strlen(name));
        }
    }
    return len;
}
}   // namespace ns_TESObjectACTI_GetFullNameLength

// @f4 0x140328cc0
namespace ns_TESObjectACTI_GetFullName {
namespace detail {
template <class CharT, bool CaseSensitive>
class BSFixedString {
public:
    void* data;
};
}

const char* GetTextAfterLocalizationId(const detail::BSFixedString<char, true>& text);

class NameSource {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetName();
};

struct NamedBase {
    uint8_t unk00[0x20];
    NameSource source;
};

extern const char* sWaterName_uValue_str;

struct NamedEntry {
    const char* TESObjectACTI_GetFullName();

    uint64_t unk00;
    detail::BSFixedString<char, true> name;
    uint8_t unk10[0xc0];
    NamedBase* base;
};

// The entry's own localized name, else its base's name.
const char* NamedEntry::TESObjectACTI_GetFullName() {
    if (GetTextAfterLocalizationId(name) && *GetTextAfterLocalizationId(name)) {
        return GetTextAfterLocalizationId(name);
    }
    if (base) {
        const char* baseName = base->source.GetName();
        if (baseName && *baseName) {
            return baseName;
        }
        return sWaterName_uValue_str;
    }
    return 0;
}
}   // namespace ns_TESObjectACTI_GetFullName

// @f4 0x140328d50
namespace ns_TESObjectACTI_Activate {
class TESObjectREFR;
class TESBoundObject;
class Actor;
class BGSSoundDescriptorForm;
class BGSDialogueBranch;
class AIProcess;
class ProcessLists;

enum DIALOGUE_TYPE
{
    DIALOGUE_TYPE_MISC = 7  // guess: the misc dialogue group (value from this call)
};

enum DIALOGUE_SUBTYPE
{
    DIALOGUE_SUBTYPE_ACTIVATE = 122  // guess: the activate greeting (value from this call)
};

// Only the members this function needs. The virtual functions before Activate (slot 64)
// are not called here and were not identified: their names are slot numbers only.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    void* pSourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short usInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

enum FORM_TYPE
{
    FORM_TYPE_ACTOR = 0x41  // ACHR
};

// The base classes below are declared so that the fields this function reads are at their real offsets.
// The pack's PC_PDB_2019 layouts cover TESObjectACTI, TESObjectREFR and TESBoundObject only. The TESForm
// fields, the Actor bases and the Actor fields at +2D0 to +300 are reasoned (names as the modding community
// uses them); their offsets are checked against this function's accesses and the static_asserts. Member names
// inside the small components are guesses where marked.

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;  // guess
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSTArray<BSTEventSink<Event>*> Sinks;               // +00 guess
    BSTArray<BSTEventSink<Event>*> PendingRegisters;    // +18 guess
    BSTArray<BSTEventSink<Event>*> PendingUnregisters;  // +30 guess
    BSSpinLock Lock;                                    // +48 guess
    bool bNotifying;                                    // +50 guess
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BSHandleRefObject : public NiRefObject
{
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    bool IsCrimeToActivate();
    TESForm* GetOwner() const;
    bool GetReceiverActive();
    bool SetReceiverActive(bool abActive);

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;  // +08 guess
    unsigned char ucFlags;        // +10 guess
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiFlags01;  // +08 guess
    unsigned int uiFlags02;  // +0C guess
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    void TrespassAlarm(TESObjectREFR* apRef, TESForm* apOwner, int aiCrimeType);

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class AIProcess
{
public:
    bool ProcessGreet(Actor* apSpeaker, DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubType, TESObjectREFR* apTarget,
                      BGSDialogueBranch* apBranch, bool abForceSub, bool abStop, bool abQueue, bool abSayCallback);
};

class ProcessLists
{
public:
    int RequestHighestDetectionLevelAgainstActor(Actor* apActor, unsigned int& auiLOSCount);
};

class TESObject : public TESForm
{
};

class BGSTransform;
class BGSMaterialSwap;
class DestructibleObjectData;
class BGSKeyword;
class BGSLocationRefType;
class BGSTerminal;

namespace BGSMod
{
    namespace Template
    {
        class Template;

        class Items : public BaseFormComponent
        {
        public:
            BSTArray<Template*> Templates;  // +08 guess
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;  // +08 guess
};

class BGSSoundTagComponent : public BaseFormComponent
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        short sMinX;  // guess
        short sMinY;  // guess
        short sMinZ;  // guess
        short sMaxX;  // guess
        short sMaxY;  // guess
        short sMaxZ;  // guess
    };

    BOUND_DATA BoundData;                       // +20
    BGSMod::Template::Items ObjectTemplate;     // +30
    BGSPreviewTransform PreviewTransform;       // +50
    BGSSoundTagComponent SoundTagComponent;     // +60
};

class TESBoundAnimObject : public TESBoundObject
{
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString strFullName;  // +08 guess
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString strModel;           // +08 guess
    unsigned int* pTextures;          // +10 guess
    unsigned int* pMaterials;         // +18 guess
    unsigned int* pAddons;            // +20 guess
    unsigned char ucNumTextures;      // +28 guess
    unsigned char ucNumMaterials;     // +29 guess
    unsigned char ucNumAddons;        // +2A guess
};

class BGSModelMaterialSwap : public TESModel
{
public:
    BGSMaterialSwap* pSwapForm;       // +30 guess
    float fColorRemappingIndex;       // +38 guess
};

class TESMagicTargetForm
{
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;  // +08 guess
};

class BGSOpenCloseForm : public BaseFormComponent
{
public:
    static void HandleActivate(TESObjectREFR* apRef, TESObjectREFR* apActionRef);
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    BGSKeyword** pKeywords;      // +10 guess
    unsigned int uiNumKeywords;  // +18 guess
};

class BGSPropertySheet : public BaseFormComponent
{
public:
    void* pProperties;  // +08 guess
};

class BGSForcedLocRefType : public BaseFormComponent
{
public:
    BGSLocationRefType* pForcedType;  // +08 guess
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    BGSTerminal* pTerminal;  // +08 guess
};

class BGSNavmeshableObject
{
};

class TESWaterForm : public TESForm
{
};

class TESObjectACTI : public TESBoundAnimObject,
                      public TESFullName,
                      public BGSModelMaterialSwap,
                      public TESMagicTargetForm,
                      public BGSDestructibleObjectForm,
                      public BGSOpenCloseForm,
                      public BGSKeywordForm,
                      public BGSPropertySheet,
                      public BGSForcedLocRefType,
                      public BGSNativeTerminalForm,
                      public BGSNavmeshableObject
{
public:
    virtual bool Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount);

    BGSSoundDescriptorForm* pSoundLoop;       // +128
    BGSSoundDescriptorForm* pSoundActivate;   // +130
    TESWaterForm* pWaterForm;                 // +138
    unsigned short uiFlags;                   // +140
};

void PlaySoundAtActi(const BGSSoundDescriptorForm& arSound, const TESObjectREFR& arRef);

BGSSoundDescriptorForm* BGSAudio_QRadioOnSound();  // BGSAudio::QRadioOnSound
BGSSoundDescriptorForm* BGSAudio_QRadioOffSound();  // BGSAudio::QDefaultTerminalLoop

extern Actor* TESObjectREFR_pPlayerRefr;  // guess: the player actor
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;  // ProcessLists::pinstanceS

// src: PC_PDB_2019 0x140328d50
bool TESObjectACTI::Activate(TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef, TESBoundObject* apObjecttoGet, int aicount)
{
    Actor* pActor = 0;
    if (apActionRef)
    {
        pActor = apActionRef->cFormType == FORM_TYPE_ACTOR ? static_cast<Actor*>(apActionRef) : 0;
    }
    if (pActor && pActor == TESObjectREFR_pPlayerRefr)
    {
        pActor->pCurrentProcess->ProcessGreet(pActor, DIALOGUE_TYPE_MISC, DIALOGUE_SUBTYPE_ACTIVATE, apItemActivated, 0,
                                             false, false, false, false);
    }

    unsigned int uiLOSCount = 1;
    if (pActor && apItemActivated->IsCrimeToActivate()
        && BSTSingletonSDMBase_pinstanceS_ProcessLists->RequestHighestDetectionLevelAgainstActor(pActor, uiLOSCount) > 0)
    {
        pActor->TrespassAlarm(apItemActivated, apItemActivated->GetOwner(), -1);
    }

    if (pSoundActivate)
    {
        PlaySoundAtActi(*pSoundActivate, *apItemActivated);
    }

    if (pWaterForm)
    {
        pWaterForm->Activate(apItemActivated, apActionRef, apObjecttoGet, aicount);
    }

    BGSOpenCloseForm::HandleActivate(apItemActivated, apActionRef);

    bool bIsRadio = (uiFlags >> 4) & 1;
    if (bIsRadio)
    {
        bool bActive = !apItemActivated->GetReceiverActive();
        BGSSoundDescriptorForm* pSound = bActive ? BGSAudio_QRadioOnSound() : BGSAudio_QRadioOffSound();
        if (pSound)
        {
            PlaySoundAtActi(*pSound, *apItemActivated);
        }
        apItemActivated->SetReceiverActive(bActive);
    }

    return true;
}
}   // namespace ns_TESObjectACTI_Activate

// @f4 0x140328ec0
namespace ns_TESObjectACTI_GetActivateOverrideText {
struct Entry {
    uint32_t key;
    uint8_t pad4[0x4];
    uint64_t value;
    Entry* next;
};

extern "C" Entry* AltActivateTextMap_pTable_TESObjectACTI;
extern "C" uint32_t AltActivateTextMap_uiSize_TESObjectACTI;
extern "C" Entry* AltActivateTextMap_pTerminator_TESObjectACTI;

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, int seed);
extern "C" void BSFixedStringCS_operator_assign(void* dst, void* src);

class Owner {
public:
    bool Lookup(void* dst);

    uint8_t pad0[0x14];
    uint32_t id;
};

bool Owner::Lookup(void* dst)
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry* found = 0;
    Entry* table = AltActivateTextMap_pTable_TESObjectACTI;
    if (table) {
        Entry* e = table + (uint64_t)((AltActivateTextMap_uiSize_TESObjectACTI - 1) & hash);
        if (e && e->next) {
            Entry* sentinel = AltActivateTextMap_pTerminator_TESObjectACTI;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSFixedStringCS_operator_assign(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace ns_TESObjectACTI_GetActivateOverrideText

// @f4 0x140328f60
namespace ns_TESObjectACTI_GetActivateText {
class TESBoundObject;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class TESObjectREFR;
class ExtraDataList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;

namespace BGSInventoryListEvent {
struct Event;
}

namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// src: modding community
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;

    enum { kActorReference = 0x41 };
};

// src: modding community
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw()
    {
        const unsigned int count =
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

// src: RTTI
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// src: modding community
template <class Event>
class BSTEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};

    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community
struct OBJ_REFR {
    __declspec(align(16)) NiPoint3 angle;
    __declspec(align(16)) NiPoint3 location;
    TESBoundObject* objectReference;
};

// src: PC_PDB_2019 0x140328f60
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

// src: PC_PDB_2019 0x140328f60
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    int GetInventoryCount(bool includeQuestItems, bool includeEquipped) const throw();
    const char* GetDisplayFullName() throw();

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

// src: PC_PDB_2019 0x14008db30
template <int IndexBits, int AgeShift>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

// src: modding community
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    explicit NiPointer(const BSPointerHandle<T>& handle) throw();
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    operator T*() const { return ptr; }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer) throw();
};

template <class T>
inline NiPointer<T>::NiPointer(const BSPointerHandle<T>& handle) throw() : ptr(0)
{
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}

// src: PC_PDB_2019 0x14008db30
class ExtraDataList {
public:
    BSPointerHandle<TESObjectREFR> GetAshPileRef() throw();
    void GetDroppedWeapon(NiPointer<TESObjectREFR>& weapon, const TESBoundObject* baseObject) throw();
    void GetDroppedShieldTorchStaff(NiPointer<TESObjectREFR>& object) throw();
};

// src: PC_PDB_2019 0x14006e490
template <class Char, int Capacity>
class DynamicMemoryManagementPol {};

template <class Char, int Capacity, template <class, int> class Policy>
class BSStringT : public Policy<Char, Capacity> {
public:
    int SPrintF(const Char* format, ...) throw();

private:
    Char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// src: PC_PDB_2019 0x141b427e0
class BSFixedStringCS {
public:
    ~BSFixedStringCS() throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& rhs) throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x1401b2cf0
class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString();
    const char* QString() const throw();
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int key, unsigned int seed) throw();
}

// src: reasoned names for the form ID to activation text lookup
struct ActivateTextEntry {
    unsigned int key;
    BGSLocalizedString value;
    const ActivateTextEntry* next;
};

struct ActivateTextTable {
    void* allocatorContext;
    unsigned int initialCapacity;
    unsigned int capacity;
    unsigned int freeEntries;
    unsigned int lastFreeEntry;
    const ActivateTextEntry* sentinel;
    void* allocatorState;
    const ActivateTextEntry* entries;

    const ActivateTextEntry* Find(unsigned int key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        const ActivateTextEntry* found = 0;
        if (entries) {
            const ActivateTextEntry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

extern const ActivateTextTable AltActivateTextMap;
extern const char str_s_s_2[];
extern const char str_s_s_s_3[];

// src: strings sSearch, sEmpty and sActivate
extern SettingT<GameSettingCollection> sSearch;
extern SettingT<GameSettingCollection> sEmpty;
extern SettingT<GameSettingCollection> sActivate;

// src: PC_PDB_2019 0x140328f60
class TESObjectACTI : public TESForm {
public:
    virtual bool GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString);

private:
    bool GetActivateOverrideText(BGSLocalizedString& text) const
    {
        const ActivateTextEntry* entry = AltActivateTextMap.Find(formID);
        const bool found = entry != 0;
        if (found)
            text = entry->value;
        return found;
    }
};

// src: PC_PDB_2019 0x140328f60
bool TESObjectACTI::GetActivateText(TESObjectREFR* apItemActivated, BSString& arstrResultString)
{
    BGSLocalizedString altText;
    const bool hasAltText = GetActivateOverrideText(altText);

    NiPointer<TESObjectREFR> spref(apItemActivated->spExtraList->GetAshPileRef());

    if (spref) {
        const bool empty = spref->GetInventoryCount(false, false) == 0;
        bool hasDroppedEquipment = false;
        if (empty) {
            NiPointer<TESObjectREFR> spdroppedWeapon;
            NiPointer<TESObjectREFR> spdroppedShieldTorchStaff;
            TESObjectREFR* actor = spref->formType == TESForm::kActorReference ? static_cast<TESObjectREFR*>(spref) : 0;
            if (actor) {
                actor->spExtraList->GetDroppedWeapon(spdroppedWeapon, 0);
                actor->spExtraList->GetDroppedShieldTorchStaff(spdroppedShieldTorchStaff);
                hasDroppedEquipment = spdroppedWeapon || spdroppedShieldTorchStaff;
            }
        }

        if (!empty || hasDroppedEquipment) {
            arstrResultString.SPrintF(str_s_s_2, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str);
        } else {
            arstrResultString.SPrintF(str_s_s_s_3, apItemActivated->GetDisplayFullName(),
                                     sSearch.uValue.str, sEmpty.uValue.str);
        }
    } else {
        const char* verb = hasAltText ? altText.QString() : sActivate.uValue.str;
        arstrResultString.SPrintF(str_s_s_2, apItemActivated->GetDisplayFullName(), verb);
    }
    return true;
}
}   // namespace ns_TESObjectACTI_GetActivateText

// @f4 0x1403291d0
namespace ns_TESObjectACTI_CalculateDoFavor {
struct Arg1;

struct Arg1
{
	char pad00[0x300];
	unsigned __int64 u300;
};

extern unsigned __int64 pPlayer_2;
void AIProcess_ProcessGreet_DIALOGUE_TYPE(unsigned __int64, Arg1*, unsigned int, unsigned int, unsigned __int64, unsigned __int64, unsigned char, unsigned char, unsigned char, unsigned char);
unsigned char TESObjectACTI_GetCanInteract(Arg1*, unsigned __int64);
void AIProcess_SetDoingCommand(unsigned __int64, unsigned int);

unsigned int TESObjectACTI_CalculateDoFavor(void*, Arg1* apArg1, unsigned char auiArg2, unsigned __int64 auiArg3, float afArg4)
{
	if ((unsigned char)auiArg2)
	{
	if (afArg4 > 2.0f)
	{
	AIProcess_ProcessGreet_DIALOGUE_TYPE(apArg1->u300, apArg1, 4, 0x16, pPlayer_2, 0, 0, 0, 1, 0);
	return 3;
	}
	}
	unsigned char r1 = TESObjectACTI_GetCanInteract(apArg1, auiArg3);
	if (!(unsigned char)r1)
	{
	AIProcess_ProcessGreet_DIALOGUE_TYPE(apArg1->u300, apArg1, 4, 0x14, pPlayer_2, 0, (unsigned char)r1, (unsigned char)r1, 1, (unsigned char)r1);
	AIProcess_SetDoingCommand(apArg1->u300, 0);
	return 2;
	}
	return 0;
}
}   // namespace ns_TESObjectACTI_CalculateDoFavor

// @f4 0x1403292b0
namespace ns_TESObjectACTI_SaveGame {
#pragma pack(push, 1)
struct Buffer {
    char pad[0x1b];
    uint32_t flags;      // 0x1b (unaligned)
    bool HasFlag() const { return (flags >> 2) & 1; }
};
#pragma pack(pop)

class Sub {
public:
    virtual void Sub00();
    virtual void Sub08();
    virtual void Sub10();
    virtual void Sub18();
    virtual void Sub20();
    virtual void Sub28();
    virtual void Sub30();
    virtual void Sub38();
    virtual void* GetValue();   // 0x40
};

class TESFlora;
void TESForm_SaveGame(TESFlora* self, Buffer* buffer);
void BGSSaveGameBuffer_SaveString(Buffer* buffer, void* value, int flag);

// src: RTTI (TESFlora, virtual slot 17)
class TESFlora {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual void Unknown40();
    virtual void Unknown48();
    virtual void Unknown50();
    virtual void Unknown58();
    virtual void Unknown60();
    virtual void Unknown68();
    virtual void Unknown70();
    virtual void Unknown78();
    virtual void Unknown80();
    char pad[0x68 - 8];
    Sub sub;   // 0x68
    void TESObjectACTI_SaveGame(Buffer* buffer);
};

void TESFlora::TESObjectACTI_SaveGame(Buffer* buffer)
{
    TESForm_SaveGame(this, buffer);
    if (buffer->HasFlag())
        BGSSaveGameBuffer_SaveString(buffer, sub.GetValue(), 0);
}
}   // namespace ns_TESObjectACTI_SaveGame

// @f4 0x140329300
namespace ns_TESObjectACTI_LoadGame {
struct Arg1;
struct Localm118;
struct Object;

struct Arg1
{
	char pad00[0x40];
	unsigned int u40;
};

struct Localm118
{
	char pad00[0x110];
};

struct Member70_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x70];
	Member70_Object k70;
};

extern __declspec(thread) unsigned int etMemContextS;
void TESForm_LoadGame();
void BGSLoadGameBuffer_LoadStringA_char(Arg1*, void*);
void BGSLocalizedString_SetString(void*, void*);

void TESObjectACTI_LoadGame(Object* apThis, Arg1* apArg1)
{
	Localm118 kLocalm118;
	TESForm_LoadGame();
	if (((unsigned char)(apArg1->u40 >> 2) & 1))
	{
	BGSLoadGameBuffer_LoadStringA_char(apArg1, &kLocalm118);
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x62;
	BGSLocalizedString_SetString(&apThis->k70, &kLocalm118);
	etMemContextS = v0;
	}
}
}   // namespace ns_TESObjectACTI_LoadGame

// @f4 0x140329390
namespace ns_TESObjectACTI_IsWater {
struct Obj {
    char m_pad_0x0[0x138];
    void* m_value;
};

bool TESObjectACTI_IsWater(Obj* self) { return self->m_value != 0; }
}   // namespace ns_TESObjectACTI_IsWater

// @f4 0x1403293b0
namespace ns_TESObjectACTI_QReceiverData {
struct Object;
struct Value2;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value2* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

__forceinline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

__forceinline bool Get(HashTable0& aTable, const unsigned int& arKey, Value2*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};


struct Value2
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern HashTable0 RadioReceiverDataMap;

void TESObjectACTI_QReceiverData(Object* apThis, Value2* apArg1)
{
	unsigned int v0 = apThis->u14;
	Value2* hv0;
	bool r0 = Get(RadioReceiverDataMap, v0, hv0);
	if (r0)
		*apArg1 = *hv0;
}
}   // namespace ns_TESObjectACTI_QReceiverData

// @f4 0x140329460
namespace ns_TESObjectACTI_QRadioFrequency {
struct Entry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    struct Value* value;    // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Value
{
    char pad00[8];
    float amount;                     // 0x08
};

struct Owner
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float TESObjectACTI_QRadioFrequency();
};

extern Entry* RadioReceiverDataMap_pTable;
extern uint32_t RadioReceiverDataMap_uiSize;
extern Entry* RadioReceiverDataMap_pTerminator;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static Entry* Find(Entry* sentinel, uint32_t mask, Entry* table, uint32_t hash, uint32_t key)
{
    Entry* result = 0;
    if (table)
    {
        Entry* e = &table[hash & (mask - 1)];
        if (e && e->next)
        {
            do
            {
                if (e->key == key)
                {
                    result = e;
                    break;
                }
                e = e->next;
            } while (e && e != sentinel);
        }
    }
    return result;
}

float Owner::TESObjectACTI_QRadioFrequency()
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry* entry = Find(RadioReceiverDataMap_pTerminator, RadioReceiverDataMap_uiSize, RadioReceiverDataMap_pTable, hash, key);
    bool found = entry != 0;
    float result = 0.0f;
    if (found)
        result = entry->value->amount;
    if (found)
        return result;
    return 0.0f;
}
}   // namespace ns_TESObjectACTI_QRadioFrequency

// @f4 0x1403294f0
namespace ns_TESObjectACTI_QRadioVolume {
struct Value
{
    char pad00[0xc];
    float amount;                     // 0x0c
};

struct Entry
{
    uint32_t key;                     // 0x00
    char pad04[4];
    Value* value;           // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

struct Owner
{
    char pad00[0x14];
    uint32_t id;                      // 0x14

    float TESObjectACTI_QRadioVolume();
};

extern Table RadioReceiverDataMap_at_8;
extern float real_3f800000;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint32_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}


float Owner::TESObjectACTI_QRadioVolume()
{
    uint32_t key = id;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    Entry* found = Find(&RadioReceiverDataMap_at_8, RadioReceiverDataMap_at_8.entries, hash, &key);
    Value* value = 0;
    bool ok = found != 0;
    if (ok)
        value = found->value;
    if (ok)
        return value->amount;
    return real_3f800000;
}
}   // namespace ns_TESObjectACTI_QRadioVolume

// @f4 0x140329590
namespace ns_TESObjectACTI_QRadioStartsActive {
// A 32-bit-key bucket of the global map.  src: reasoned name
struct MapEntry
{
    uint32_t  m_uiKey;     // +0x00
    uint32_t  m_uiPad04;
    void*     m_pValue;    // +0x08
    MapEntry* m_pNext;     // +0x10
};

// The global map's bucket array, bucket count and end sentinel.  src: reasoned name
extern "C" MapEntry* RadioReceiverDataMap_pTable;
extern "C" uint32_t  RadioReceiverDataMap_uiSize;
extern "C" MapEntry* RadioReceiverDataMap_pTerminator;

extern "C" void BSCRC32_GenerateCRC_2(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// An object that names a row of the global map by its id at +0x14.
// src: reasoned name
struct GameObject
{
    uint8_t  m_auGap00[0x14];
    uint32_t m_uiKey;      // +0x14
};

// The value a map row points at: its enabled flag sits at +0x10.
// src: reasoned name
struct MapValue
{
    uint8_t m_auGap00[0x10];
    bool    m_bEnabled;    // +0x10
};

// Walks one bucket chain and reports the matching bucket.  src: reasoned name
static __forceinline bool FindEntry(uint32_t uiHash, uint32_t uiKey, MapEntry** ppFound)
{
    MapEntry* pEntry = RadioReceiverDataMap_pTable;
    MapEntry* pMatch = 0;
    if (pEntry != 0)
    {
        pEntry += (RadioReceiverDataMap_uiSize - 1) & uiHash;
        if (pEntry != 0 && pEntry->m_pNext != 0)
        {
            do
            {
                if (pEntry->m_uiKey == uiKey)
                {
                    pMatch = pEntry;
                    break;
                }
                pEntry = pEntry->m_pNext;
            } while (pEntry != 0 && pEntry != RadioReceiverDataMap_pTerminator);
        }
    }

    bool bFound = pMatch != 0;
    if (bFound)
        *ppFound = pMatch;
    return bFound;
}

// Returns the enabled flag of the row this object names, true when absent.
// src: reasoned name
bool TESObjectACTI_QRadioStartsActive(GameObject* self)
{
    uint32_t uiKey = self->m_uiKey;

    uint32_t uiHash;
    BSCRC32_GenerateCRC_2(&uiHash, uiKey, 0);

    MapEntry* pFound = 0;
    if (FindEntry(uiHash, uiKey, &pFound))
        return ((MapValue*)pFound->m_pValue)->m_bEnabled;

    return true;
}
}   // namespace ns_TESObjectACTI_QRadioStartsActive

// @f4 0x140329620
namespace ns_TESObjectACTI_GetRadioDoesntPlayStatic {
struct Object;
struct Value1;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	char pad00[0x11];
	unsigned char u11;
};

extern HashTable0 RadioReceiverDataMap;

unsigned char TESObjectACTI_GetRadioDoesntPlayStatic(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(RadioReceiverDataMap, v0, hv0);
	if (r0)
	{
	return (unsigned char)hv0->u11;
	}
	return 0;
}
}   // namespace ns_TESObjectACTI_GetRadioDoesntPlayStatic

// @f4 0x1403296b0
namespace ns_TESObjectACTI_QRadioOutputOverride {
struct Object;
struct Value1;

void BSCRC32_GenerateCRC_2(unsigned int*, unsigned int, unsigned int);

struct HashEntry0
{
	unsigned int key;
	Value1* value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned int& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_2(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned int& arKey, Value1*& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

struct Object
{
	char pad00[0x14];
	unsigned int u14;
};

struct Value1
{
	unsigned __int64 u0;
};

extern HashTable0 RadioReceiverDataMap;

unsigned __int64 TESObjectACTI_QRadioOutputOverride(Object* apThis)
{
	unsigned int v0 = apThis->u14;
	Value1* hv0;
	bool r0 = Get(RadioReceiverDataMap, v0, hv0);
	if (r0)
	{
	return hv0->u0;
	}
	return 0;
}
}   // namespace ns_TESObjectACTI_QRadioOutputOverride

// @f4 0x140329740
namespace ns_TESObjectACTI_ClearStaticData {
class BSFixedStringCS {
public:
    BSStringPool::Entry* pData;
    ~BSFixedStringCS();
};
class BGSLocalizedString {
public:
    BSFixedStringCS StringData;
};
class BGSKeyword;
class TESCondition;
namespace TESObjectACTIDefs { struct RadioReceiverData; }

extern void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(const unsigned&, const BGSLocalizedString&);
extern void BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword(const unsigned&, BGSKeyword* const&);

template<class K, class V> struct BSTScatterTableDefaultKVStorage { K key; V value; };
template<class K> struct BSTScatterTableDefaultHashPolicy {};
template<class K, class V, template<class,class> class Storage> struct BSTScatterTableEntry : Storage<K,V> {
    BSTScatterTableEntry* pNext;
};
template<class E> struct BSTScatterTableHeapAllocator { typedef E Entry; };
template<class K, class V, template<class,class> class Storage, class Hash, class A, int Minimum>
struct BSTScatterTableTraits { typedef typename A::Entry Entry; typedef V Value; };

class TESCondition {
public:
    ~TESCondition();
    static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
};
namespace TESObjectACTIDefs {
    struct RadioReceiverData {
        static void operator delete(void* data) { MemoryManager::Instance().Deallocate(data, false); }
    };
}
namespace BSContainer {
    template<class Key, class Value> class HashMapDeleter {
    public:
        void operator()(const Key&, Value const& value) const { delete value; }
    };
}
template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    typedef typename Traits::Value Value;
    unsigned tableState, uiSize, uiFree, uiLastFree;
    Entry* pTerminator;
    void* allocator;
    Entry* pTable;

    template<class F> void KillTable(F& aFunctor, bool abFreeMemory) {
        if (pTable) {
            Entry* entry = pTable;
            for (unsigned remaining = uiSize; remaining--; ++entry) {
                if (entry->pNext) {
                    aFunctor(entry->key, entry->value);
                    entry->pNext = 0;
                    entry->value.~Value();
                }
            }
            if (abFreeMemory) {
                Entry* storage = pTable;
                MemoryManager::Instance().Deallocate(storage, false);
                uiSize = 0;
                pTable = 0;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }
public:
    template<class F> __forceinline void Clear(F functor) { KillTable(functor, true); }
};
template<class V> struct ActivatorMap {
    typedef BSTScatterTableEntry<unsigned,V,BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned,V,BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned>,BSTScatterTableHeapAllocator<Entry>,8> > Type;
};
extern ActivatorMap<BGSLocalizedString>::Type AltActivateTextMap_at_8_TESObjectACTI;
extern ActivatorMap<BGSKeyword*>::Type KeywordMap_at_8;
extern ActivatorMap<TESObjectACTIDefs::RadioReceiverData*>::Type RadioReceiverDataMap_at_8;
extern ActivatorMap<TESCondition*>::Type ConditionsMap_at_8;

class TESObjectACTI {
public:
    static void ClearStaticData();
};

// src: PC_PDB_2019 0x140329740
void TESObjectACTI::ClearStaticData() {
    AltActivateTextMap_at_8_TESObjectACTI.Clear(BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString);
    KeywordMap_at_8.Clear(BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword);
    RadioReceiverDataMap_at_8.Clear(BSContainer::HashMapDeleter<unsigned, TESObjectACTIDefs::RadioReceiverData*>());
    ConditionsMap_at_8.Clear(BSContainer::HashMapDeleter<unsigned, TESCondition*>());
}
}   // namespace ns_TESObjectACTI_ClearStaticData

// @f4 0x140329960
namespace ns_TESObjectACTI_lambda_4eb2ea2a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectACTI_lambda_4eb2ea2a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESObjectACTI_lambda_4eb2ea2a_operator_call

// @f4 0x140329990
namespace ns_TESObjectACTI_lambda_5cb74844_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectACTI_lambda_5cb74844_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESObjectACTI_lambda_5cb74844_operator_call

// @f4 0x1403299b0
namespace ns_GetComponentsTESObjectACTI {
struct FormSubobjectOwner {
    uint8_t unk000[0x68];
    uint8_t fltrData[0x10];
    uint8_t smmcData[0x40];
    uint8_t unk0b8[0x18];
    uint8_t unk0d0[0x20];
    uint8_t unk0f0[0x10];
    uint8_t unk100[0x10];
    uint8_t unk110[0x10];
};

uint8_t* GetComponentsTESObjectACTI(FormSubobjectOwner* owner, uint32_t tag)
{
    uint8_t* result = 0;
    if (tag == 0x4e4c4643) {
        if (owner != 0)
            result = owner->fltrData;
    } else if (tag == 0x534d4d43) {
        if (owner != 0)
            result = owner->smmcData;
    } else if (tag == 0x464f4443) {
        if (owner != 0)
            result = owner->unk0b8;
    } else if (tag == 0x44574b43) {
        if (owner != 0)
            result = owner->unk0d0;
    } else if (tag == 0x53525043) {
        if (owner != 0)
            result = owner->unk0f0;
    } else if (tag == 0x524c4643) {
        if (owner != 0)
            result = owner->unk100;
    } else if (tag == 0x52544e43) {
        if (owner != 0)
            result = owner->unk110;
    }
    return result;
}
}   // namespace ns_GetComponentsTESObjectACTI

// @f4 0x140329a50
namespace ns_PlaySoundAtActi {
extern BSFixedString FixedStrings_strAttachSound;

class NiAVObject
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
    char pad08[0x98];
    NiPoint3 world;                     // 0xa0
};

class BGSSoundDescriptorForm;

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual void v07d();
    virtual void v07e();
    virtual void v07f();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v08a();
    virtual void v08b();
    virtual NiAVObject* Get3D() const;
    char pad08[0xc8];
    NiPoint3 position;                  // 0xd0
};

namespace BGSAudio
{
    void PlayOneShot(const BGSSoundDescriptorForm* sound, uint32_t id, const NiPoint3* position, NiAVObject* object);
}

// src: PC_PDB_2019 0x140329a50
void PlaySoundAtActi(const BGSSoundDescriptorForm& arSoundForm, const TESObjectREFR& arActiRef)
{
    NiAVObject* node = arActiRef.Get3D();
    NiAVObject* found = node ? node->GetObjectByName(FixedStrings_strAttachSound) : 0;
    node = found ? found : node;
    const NiPoint3* position = node ? &node->world : &arActiRef.position;
    BGSAudio::PlayOneShot(&arSoundForm, 0, position, node);
}
}   // namespace ns_PlaySoundAtActi

// @f4 0x140329ae0
namespace ns_TESObjectACTI_lambda_f65b16e3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectACTI_lambda_f65b16e3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectACTI_lambda_f65b16e3_operator_call

// @f4 0x140329b60
namespace ns_TESObjectACTI_lambda_e6ed76d1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectACTI_lambda_e6ed76d1_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectACTI_lambda_e6ed76d1_operator_call

// @f4 0x140329bf0
namespace ns_TESObjectACTI_lambda_c72a8852_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectACTI_lambda_c72a8852_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESObjectACTI_lambda_c72a8852_operator_call

// @f4 0x140329c10
namespace ns_TESObjectACTI_lambda_c72a8852_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectACTI_lambda_c72a8852_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESObjectACTI_lambda_c72a8852_helper_func_cdecl

// @f4 0x140329c60
namespace ns_TESObjectACTI_lambda_108f7b0b_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectACTI_lambda_108f7b0b_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESObjectACTI_lambda_108f7b0b_operator_call

// @f4 0x140329cb0
namespace ns_TESObjectACTI_lambda_108f7b0b_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectACTI_lambda_108f7b0b_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESObjectACTI_lambda_108f7b0b_helper_func_cdecl

// @f4 0x140329d50
namespace ns_TESObjectACTI_lambda_afa4033b_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_TESObjectACTI_lambda_afa4033b_operator_call

// @f4 0x140329d90
namespace ns_TESObjectACTI_lambda_bb5420f3_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectACTI_lambda_bb5420f3_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESObjectACTI_lambda_bb5420f3_operator_call

// @f4 0x140329dd0
namespace ns_TESObjectACTI_lambda_11375f0b_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TESObjectACTI_lambda_11375f0b_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_TESObjectACTI_lambda_11375f0b_operator_call

// @f4 0x140329e80
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs

// @f4 0x140329f50
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESCondition {
struct Entry
{
    uint32_t key;
    void* value;
    Entry* next;
};

struct LookupTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
};

uint32_t BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(LookupTable* table, Entry* entries, uint32_t hash,
    const uint32_t& key, void** const& removedValue)
{
    bool removed = false;
    if (entries)
    {
        Entry* entry = &entries[size_t(table->capacity - 1) & size_t(hash)];
        if (entry->next)
        {
            const uint32_t wanted = key;
            Entry* previous = 0;
            do
            {
                if (entry->key == wanted)
                {
                    removed = true;
                    *removedValue = entry->value;
                    Entry* next = entry->next;
                    Entry* chainEnd = table->chainEnd;
                    if (next == chainEnd)
                    {
                        if (previous)
                            previous->next = chainEnd;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++table->freeCount;
                }
                else
                {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESCondition

// @f4 0x14032a020
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor {
// Entry value with an out-of-line destructor.  src: reasoned (layout from use)
struct ScatterTableValue { void* data; };
extern void BSFixedStringCS_dtor(ScatterTableValue* value);

struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableValue value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                    } else {
                        entry->next = 0;
                        BSFixedStringCS_dtor(&entry->value);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor

// @f4 0x14032a120
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI {
struct Form;
struct FormEntry
{
    uint32_t id;
    Form* form;
    FormEntry* next;
};

struct FormTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const FormEntry* chainEnd;

    const FormEntry* Find(const FormEntry* entries, uint32_t hash, const uint32_t& id) const
    {
        const FormEntry* found = 0;
        if (entries)
        {
            const size_t bucket = static_cast<size_t>(hash) & (capacity - 1);
            const FormEntry* entry = entries + bucket;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->id == id)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool BSTScatterTableKernel_GetAt_TESObjectACTI(const FormTable* table, const FormEntry* entries, uint32_t hash,
                   const uint32_t& id, Form*& form)
{
    const FormEntry* found = table->Find(entries, hash, id);
    const bool success = found != 0;
    if (success)
        form = found->form;
    return success;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI

// @f4 0x14032a190
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESObjectACTI_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_2

// @f4 0x14032a200
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_3 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void BSFixedStringCS_operator_assign(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool BSTScatterTableKernel_GetAt_TESObjectACTI_3(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        BSFixedStringCS_operator_assign(destination, &found->value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_3

// @f4 0x14032a340
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWaterForm_DEFINED")
namespace ns_TESForm_InitItemTT_TESWaterForm {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWaterForm_DEFINED
#define F4_FORM_REFERENCE_TESWaterForm_DEFINED
class TESWaterForm : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESWaterForm(FormReference<TESWaterForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESWaterForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESWaterForm
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWaterForm_DEFINED")

// @f4 0x14032a3c0
namespace ns_BSTScatterTableBase_KillTable_uint_TESObjectACTIDefs_RadioReceiverData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* chainEnd;
    void* allocator;
    TableEntry* entries;
};

typedef void (*ClearEntry)(TableEntry* entry, void** value);

inline void FreeEntries(TableEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_KillTable_TESObjectACTIDefs(HashTable* table, ClearEntry clearEntry, bool freeEntries)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                clearEntry(entry, &entry->value);
                entry->next = 0;
            }
        }
        if (freeEntries)
        {
            FreeEntries(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeIndex = table->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_TESObjectACTIDefs_RadioReceiverData

// @f4 0x14032a480
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_BGSKeyword {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_uint_BGSKeyword(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSKeyword
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032a540
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_TESCondition {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_uint_TESCondition(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_TESCondition
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032a600
namespace ns_BSTScatterTableBase_KillTable_uint_BGSLocalizedString {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct HashMapValue {
    uint64_t data;
};

void BSFixedStringCS_dtor(HashMapValue* value);

struct HashMapEntry {
    uint64_t key;
    HashMapValue value;
    HashMapEntry* next;
};

struct HashMap {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry* sentinel;
    HashMapEntry* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry* entry, HashMapValue* value);

void BSTScatterTableBase_KillTable_uint_BGSLocalizedString(HashMap* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                BSFixedStringCS_dtor(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry* block = map->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_BGSLocalizedString

// @f4 0x14032a6e0
namespace ns_BSTScatterTableBase_KillTable_TESObjectACTIDefs_RadioReceiverData_BSContainer {
// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace TESObjectACTIDefs {
// src: PC_PDB_2019
struct RadioReceiverData {
    static void operator delete(void* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
};

namespace BSContainer {
// Deletes the value of every entry.  src: PC_PDB_2019
template <class Key, class Value>
class HashMapDeleter {
public:
    void operator()(const Key&, const Value& value) const { delete value; }
};
}

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t ChunkSize>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
};

// src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

private:
    template <class Functor>
    void KillTable(Functor& functor, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    typename Traits::allocator_type allocator;
    entry_type* entries;
};

// Hands every used entry to the functor, destroys it and optionally frees the entry block.
// src: PC_PDB_2019 0x14032a6e0
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& functor, bool freeEntries)
{
    if (entries) {
        entry_type* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                functor(entry->key, entry->value);
                entry->next = 0;
                entry->~entry_type();
            }
            ++entry;
        }
        if (freeEntries) {
            allocator.Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}

typedef BSTScatterTableEntry<unsigned int, TESObjectACTIDefs::RadioReceiverData*, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<unsigned int, TESObjectACTIDefs::RadioReceiverData*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

template void BSTScatterTableBase<TableTraits>::KillTable(
    BSContainer::HashMapDeleter<unsigned int, TESObjectACTIDefs::RadioReceiverData*>& functor, bool freeEntries);
}   // namespace ns_BSTScatterTableBase_KillTable_TESObjectACTIDefs_RadioReceiverData_BSContainer

// @f4 0x14032a7c0
namespace ns_BSTScatterTableBase_KillTable_TESCondition_BSContainer {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void TESCondition_dtor(void* object);
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_TESCondition_BSContainer(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        TESCondition_dtor(data);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESCondition_BSContainer

// @f4 0x14032a8c0
namespace ns_BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor

// @f4 0x14032aa30
namespace ns_BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESCondition(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESCondition(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor

// @f4 0x14032aba0
namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor {
struct FixedStr { void* pData; };
extern "C" {
void BSFixedStringCS_ctor_2(FixedStr* dst, const FixedStr* src);
void BSFixedStringCS_operator_assign(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const FixedStr* value);

struct ScatterEntry {
    uint32_t key;
    FixedStr value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const FixedStr& newValue) {
        key = newKey;
        BSFixedStringCS_ctor_2(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const FixedStr* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable::BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const FixedStr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSFixedStringCS_operator_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor

// @f4 0x14032ad10
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_TESObjectACTIDefs(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_TESObjectACTIDefs(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableKernel

// @f4 0x14032ada0
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableKernel {
struct FormEntry;
struct FormKeyPolicy;
struct FormInsertPolicy;

struct FormTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FormEntry* chainEnd;
    void* allocator;
    FormEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t formId, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(FormTable* table, FormEntry* entries, uint32_t hash,
                   const uint32_t* formId, const FormKeyPolicy* keyPolicy,
                   const FormInsertPolicy* insertPolicy);
void BSTScatterTableBase_Rehash_TESCondition(FormTable* table);

void BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableKernel(FormTable* table, const uint32_t* formId,
                   const FormKeyPolicy* keyPolicy, const FormInsertPolicy* insertPolicy)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_2(&computedHash, *formId, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(table, table->entries, hash, formId, keyPolicy, insertPolicy))
        BSTScatterTableBase_Rehash_TESCondition(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableKernel

// @f4 0x14032ae30
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_BGSLocalizedString(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableKernel(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_uint_BGSLocalizedString(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableKernel

// @f4 0x14032b160
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_ctor {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedStringCS_ctor_2(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_ctor(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedStringCS_ctor_2((unsigned char*)self + 8, other);
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_ctor

// @f4 0x14032b1d0
namespace ns_BSTScatterTableEntry_ctor_uint_BGSLocalizedString {
struct Arg2;
struct Object;

struct Arg2
{
	unsigned int u0;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	unsigned __int64 u10;
};

void BSFixedStringCS_ctor_2(void*, unsigned __int64);

Object* BSTScatterTableEntry_ctor_uint_BGSLocalizedString(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u0 = apArg2->u0;
	BSFixedStringCS_ctor_2(&apThis->k8, auiArg3);
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_uint_BGSLocalizedString

// @f4 0x14032b2d0
namespace ns_ConcreteFormFactory_TESObjectACTI_27_ctor {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(27, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_ctor

// @f4 0x14032b470
namespace ns_BSTScatterTableBase_dtor_TESObjectACTIDefs {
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

void BSTScatterTableKernel_NoOpFunctor_TESObjectACTIDefs(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESObjectACTIDefs(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESObjectACTIDefs(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESObjectACTIDefs

// @f4 0x14032b530
namespace ns_BSTScatterTableBase_dtor_uint_BGSKeyword {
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

void BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_uint_BGSKeyword(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSKeyword

// @f4 0x14032b5f0
namespace ns_BSTScatterTableBase_dtor_TESCondition {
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

void BSTScatterTableKernel_NoOpFunctor_TESCondition(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESCondition(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESCondition(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESCondition

// @f4 0x14032b6b0
namespace ns_BSTScatterTableBase_dtor_uint_BGSLocalizedString {
struct PoolEntry2;
struct PoolTable2;

void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(void*, void*);
void BSFixedStringCS_dtor(void*);
void MemoryManager_Deallocate(uint64_t*, void*, int);
void MemoryManager_UpdateInitState(uint64_t*, int*);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void BSTScatterTableBase_dtor_uint_BGSLocalizedString(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString(entry, &entry->unk08);
                    entry->unk10 = 0;
                    BSFixedStringCS_dtor(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_BGSLocalizedString

// @f4 0x14032b870
namespace ns_ConcreteFormFactory_TESObjectACTI_27_dtor {
class TESForm;
class TESObjectACTI;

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
ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(27);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_dtor

// @f4 0x14032b8a0
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_dtor {
uint64_t IFormFactory_UnregisterFormFactory(uint8_t);
uint64_t IFormFactory_dtor(uint64_t);

extern unsigned char ConcreteFormFactory_TESObjectACTI_27_vftable[];

uint64_t ConcreteObjectFormFactory_TESObjectACTI_27_0_3_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESObjectACTI_27_vftable);
    IFormFactory_UnregisterFormFactory(0x1b);
    return IFormFactory_dtor(arg1);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_dtor

// @f4 0x14032b920
namespace ns_TESForm_DefaultFormIDResolver_TESWaterForm_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char TESWaterForm_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t TESForm_DefaultFormIDResolver_TESWaterForm_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value1);
    const uint64_t callResult2 = RTDynamicCast(callResult1, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESWaterForm_RTTI_Type_Descriptor), 0);
    return callResult2;
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESWaterForm_operator_call

// @f4 0x14032b950
namespace ns_BSContainer_HashMapDeleter_operator_call_TESObjectACTIDefs {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*, void*);

int BSContainer_HashMapDeleter_operator_call_TESObjectACTIDefs(void* apArg1, void* apArg2, void* apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence, apArg3);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_TESObjectACTIDefs

// @f4 0x14032b9a0
namespace ns_BSContainer_HashMapDeleter_unsigned_int_TESCondition_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void TESCondition_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_unsigned_int_TESCondition_operator_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        TESCondition_dtor(apArg3, apArg2, apArg3);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg3, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_unsigned_int_TESCondition_operator_call

// @f4 0x14032ba14
namespace ns_TESObjectACTI_vector_deleting_dtor {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xf8];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba14
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor

// @f4 0x14032ba20
namespace ns_TESObjectACTI_vector_deleting_dtor_2 {
// src: RTTI TESObjectACTI component names, modding community form layouts
namespace BGSMod { namespace Template { class Item; } }
class BGSKeyword;
class BGSLocationRefType;
class BGSMaterialSwap;

struct ActivatorComponents : TESForm
{
    // Bound object
    short boundMin[3];
    short boundMax[3];
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> templateItems;
    BaseFormComponent previewTransform;
    TESForm* transform;
    BaseFormComponent soundTag;
    BSFixedString soundTagName;

    // Name and model
    BaseFormComponent fullNameComponent;
    BSFixedString fullName;
    BaseFormComponent modelComponent;
    BSFixedString model;
    void* textures;
    void* materials;
    void* addons;
    unsigned int textureCount;
    unsigned short materialCount;
    unsigned short addonCount;
    BGSMaterialSwap* materialSwap;
    float colorRemappingIndex;

    BaseFormComponent destructible;
    void* destructibleData;
    BaseFormComponent openClose;
    BaseFormComponent keywordForm;
    IKeywordFormBase keywordInterface;
    BGSKeyword** keywords;
    unsigned int keywordCount;
    BaseFormComponent propertySheet;
    void* properties;
    BaseFormComponent forcedLocRefType;
    BGSLocationRefType* locationRefType;
};

class BGSNativeTerminalForm : public BaseFormComponent
{
public:
    TESForm* terminal;
};

// src: RTTI TESObjectACTI, secondary deleting destructor
class TESObjectACTI : public ActivatorComponents, public BGSNativeTerminalForm
{
public:
    TESObjectACTI();
    virtual ~TESObjectACTI();
};

static_assert(sizeof(ActivatorComponents) == 0x110, "Native terminal base offset");

TESObjectACTI::TESObjectACTI()
{}
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_2

// @f4 0x14032ba44
namespace ns_TESObjectACTI_vector_deleting_dtor_3 {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xb0];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba44
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_3

// @f4 0x14032ba50
namespace ns_TESObjectACTI_vector_deleting_dtor_4 {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xc0];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba50
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_4

// @f4 0x14032ba5c
namespace ns_TESObjectACTI_vector_deleting_dtor_5 {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xc8];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba5c
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_5

// @f4 0x14032ba68
namespace ns_TESObjectACTI_vector_deleting_dtor_6 {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xd0];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba68
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_6

// @f4 0x14032ba74
namespace ns_TESObjectACTI_vector_deleting_dtor_7 {
struct TESObjectACTIPrimaryBase {
    virtual ~TESObjectACTIPrimaryBase();
    char pad[0xe8];
};

struct TESObjectACTISecondaryBase {
    virtual ~TESObjectACTISecondaryBase();
};

class TESObjectACTI : public TESObjectACTIPrimaryBase, public TESObjectACTISecondaryBase {
public:
    // src: RTTI 0x14032ba74
    virtual ~TESObjectACTI();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectACTI>();
}   // namespace ns_TESObjectACTI_vector_deleting_dtor_7

// @f4 0x14032ba80
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTIDefs {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ObjectLink
{
    void* vtable;
    void* owner;
    void* target;
};

ObjectLink* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTIDefs(ObjectLink* link, unsigned int flags)
{
    link->target = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, link, false);
    }
    return link;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTIDefs

// @f4 0x14032bad0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTI {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, BGSKeyword*>: one slot of the hash table.
struct UintBGSKeywordEntry {
    uint32_t key;
    void* value;
    UintBGSKeywordEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBGSKeywordEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTI(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBGSKeywordEntry* UintBGSKeywordEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTI(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESObjectACTI

// @f4 0x14032bb20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESCondition {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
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

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESCondition(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESConditionEntry* UintTESConditionEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESCondition(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESCondition

// @f4 0x14032bb70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString_BSTScatterTableDefaultKVStorage {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString_BSTScatterTableDefaultKVStorage(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedStringCS_dtor((char*)apArg1 + 8, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocalizedString_BSTScatterTableDefaultKVStorage

// @f4 0x14032bbe0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectACTI_27_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectACTI;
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

ConcreteFormFactory<TESObjectACTI, 27>* ConcreteFormFactory_TESObjectACTI_27_scalar_deleting_dtor(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bc50
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectACTI;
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

ConcreteFormFactory<TESObjectACTI, 27>* ConcreteObjectFormFactory_TESObjectACTI_27_0_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectACTI, 27>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectACTI, 27>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14032bcc0
namespace ns_TESCondition_scalar_deleting_dtor {
struct ManagedObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESCondition_dtor(ManagedObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ManagedObject* TESCondition_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    TESCondition_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESCondition_scalar_deleting_dtor

// @f4 0x14032bd20
namespace ns_TESObjectACTI_scalar_deleting_dtor {
class TESObjectACTI;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void TESObjectACTI_dtor(TESObjectACTI*);
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void MemoryManager_Deallocate(MemoryManager*, void*, bool);

TESObjectACTI* TESObjectACTI_scalar_deleting_dtor(TESObjectACTI* activator, uint32_t deleteFlags)
{
    TESObjectACTI_dtor(activator);
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, activator, false);
    }
    return activator;
}
}   // namespace ns_TESObjectACTI_scalar_deleting_dtor

// @f4 0x14032bd80
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectACTIDefs {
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

// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>>
struct UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESObjectACTIDefs(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESObjectACTIDefs_RadioReceiverDataEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESObjectACTIDefs(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESObjectACTIDefs_RadioReceiverDataEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESObjectACTIDefs

// @f4 0x14032bdd0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESCondition {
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

// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, TESCondition*>>
struct UintTESConditionEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESCondition(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintTESConditionEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESCondition(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintTESConditionEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESCondition

// @f4 0x14032be20
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString_BSTScatterTableDefaultKVStorage {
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

// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BGSLocalizedString>>
struct UintBGSLocalizedStringEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString_BSTScatterTableDefaultKVStorage(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBGSLocalizedStringEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString_BSTScatterTableDefaultKVStorage(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBGSLocalizedStringEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocalizedString_BSTScatterTableDefaultKVStorage

// @f4 0x14032bf10
namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString {
uint64_t BSFixedStringCS_ctor_2(uint64_t, uint64_t);

void BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>(arg1) = value151;
        BSFixedStringCS_ctor_2((arg1 + 8), arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_uint_BGSLocalizedString

// @f4 0x14032bf50
namespace ns_ConcreteFormFactory_TESObjectACTI_27_Create {
class MemoryManager;
class TESObjectACTI;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectACTI* TESObjectACTI_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectACTI* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectACTI* ConcreteFormFactory<TESObjectACTI, static_cast<ENUM_FORM_ID>(27)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x148;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectACTI_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_Create

// @f4 0x14032bfa0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectACTIDefs {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESObjectACTIDefs(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESObjectACTIDefs

// @f4 0x14032bfe0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSKeyword {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSKeyword(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSKeyword

// @f4 0x14032c020
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESCondition {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESCondition(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESCondition

// @f4 0x14032c060
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocalizedString {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocalizedString(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_BGSLocalizedString

// @f4 0x14032c130
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_4 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_TESObjectACTI_4(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_TESObjectACTI_4(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_4

// @f4 0x14032c190
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_5 {
struct StringEntry
{
    uint32_t key;
    const wchar_t* text;
    StringEntry* next;
};

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    StringEntry* endOfChain;
};

StringEntry* BSTScatterTableKernel_GetAt_TESObjectACTI_5(const WideStringTable* table, StringEntry* entries,
    uint32_t hash, const uint32_t& key)
{
    StringEntry* found = 0;
    if (entries)
    {
        StringEntry* entry = entries + (size_t(table->capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->endOfChain);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_5

// @f4 0x14032c1f0
namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_6 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_TESObjectACTI_6(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_TESObjectACTI_6(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESObjectACTI_6

// @f4 0x14032c250
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectACTIDefs {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_TESObjectACTIDefs(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectACTIDefs

// @f4 0x14032c2e0
namespace ns_BSTScatterTableBase_GetAtImpl_TESCondition {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_TESCondition(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESCondition

// @f4 0x14032c370
namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSLocalizedString {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSFixedStringCS_operator_assign(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_uint_BGSLocalizedString(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        BSFixedStringCS_operator_assign(destination, &found->value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_uint_BGSLocalizedString

// @f4 0x14032c410
namespace ns_ConcreteFormFactory_TESObjectACTI_27_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectACTIFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1b);
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_GetFormID

// @f4 0x14032c420
namespace ns_ConcreteFormFactory_TESObjectACTI_27_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectACTI_27_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectACTI_27_GetFormName

// @f4 0x14032c430
namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs {
// BSTScatterTableEntry<uint, TESObjectACTIDefs::RadioReceiverData*>: one slot of the hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntry {
    uint32_t key;
    void* value;
    UintTESObjectACTIDefs_RadioReceiverDataEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESObjectACTIDefs::RadioReceiverData*: the counts of a hash table.
struct UintTESObjectACTIDefs_RadioReceiverDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESObjectACTIDefs_RadioReceiverDataEntry* BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESObjectACTIDefs_RadioReceiverDataEntry* UintTESObjectACTIDefs_RadioReceiverDataEntryKernel::BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(UintTESObjectACTIDefs_RadioReceiverDataEntry* entries)
{
    UintTESObjectACTIDefs_RadioReceiverDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs

// @f4 0x14032c490
namespace ns_BSTScatterTableKernel_GetNewEntry_TESCondition {
// BSTScatterTableEntry<uint, TESCondition*>: one slot of the hash table.
struct UintTESConditionEntry {
    uint32_t key;
    void* value;
    UintTESConditionEntry* next;
};

// BSTScatterTableKernel for keys uint and values TESCondition*: the counts of a hash table.
struct UintTESConditionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintTESConditionEntry* BSTScatterTableKernel_GetNewEntry_TESCondition(UintTESConditionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintTESConditionEntry* UintTESConditionEntryKernel::BSTScatterTableKernel_GetNewEntry_TESCondition(UintTESConditionEntry* entries)
{
    UintTESConditionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESCondition

// @f4 0x14032c4f0
namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString {
// BSTScatterTableEntry<uint, BGSLocalizedString>: one slot of the hash table.
struct UintBGSLocalizedStringEntry {
    uint32_t key;
    void* value;
    UintBGSLocalizedStringEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSLocalizedString: the counts of a hash table.
struct UintBGSLocalizedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSLocalizedStringEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(UintBGSLocalizedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSLocalizedStringEntry* UintBGSLocalizedStringEntryKernel::BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(UintBGSLocalizedStringEntry* entries)
{
    UintBGSLocalizedStringEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString

// @f4 0x14032c550
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectACTI factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectACTIFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectCategory

// @f4 0x14032c560
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectName

// @f4 0x14032c570
namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI and CommonLibF4, activator factory GetObjectType, slot 5.
// The activator factory specializes the object-type template argument to zero.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectACTI_27_0_3_GetObjectType

// @f4 0x14032c580
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI

// @f4 0x14032c5a0
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_2 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI_2(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_2

// @f4 0x14032c5c0
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_3 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI_3(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_3

// @f4 0x14032c5e0
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_4 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI_4(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_4

// @f4 0x14032c600
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_5 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI_5(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_5

// @f4 0x14032c620
namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_6 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* BSTScatterTableKernel_HashToEntry_TESObjectACTI_6(char* apThis, Entry18* apBase, unsigned int auiIndex)
{
	return &apBase[auiIndex & (*reinterpret_cast<unsigned int*>(apThis + 4) - 1)];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_TESObjectACTI_6

// @f4 0x14032c640
namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectACTIDefs {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_TESObjectACTIDefs(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_TESObjectACTIDefs

// @f4 0x14032c650
namespace ns_BSTScatterTableKernel_HashToIndex_TESCondition {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_TESCondition(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_TESCondition

// @f4 0x14032c660
namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocalizedString {
class DecrementAndMask {
public:
    uint32_t BSTScatterTableKernel_HashToIndex_BGSLocalizedString(uint32_t mask) const;

    uint32_t value;
    uint32_t count;
};

uint32_t DecrementAndMask::BSTScatterTableKernel_HashToIndex_BGSLocalizedString(uint32_t mask) const
{
    return (count - 1) & mask;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocalizedString

// @f4 0x14032c670
namespace ns_BSTScatterTableKernel_InitializeTable_TESObjectACTIDefs {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_TESObjectACTIDefs(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_TESObjectACTIDefs

// @f4 0x14032c690
namespace ns_BSTScatterTableKernel_InitializeTable_TESCondition {
// BSTScatterTableKernel_InitializeTable_TESCondition: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_TESCondition(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_TESCondition(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_TESCondition

// @f4 0x14032c6b0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSLocalizedString {
// BSTScatterTableKernel_InitializeTable_BGSLocalizedString: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BGSLocalizedString(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BGSLocalizedString(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSLocalizedString

// @f4 0x14032c6d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectACTIDefs {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESObjectACTIDefs()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectACTIDefs

// @f4 0x14032c6e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSKeyword

// @f4 0x14032c6f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESCondition {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESCondition()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESCondition

// @f4 0x14032c700
namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString {
void BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_uint_BGSLocalizedString

// @f4 0x14032c710
namespace ns_FixedStrings_QAttachSound {
// src: reasoned name

extern unsigned char FixedStrings_strAttachSound[];

void* FixedStrings_QAttachSound()
{
    return FixedStrings_strAttachSound;
}
}   // namespace ns_FixedStrings_QAttachSound

// @f4 0x14032c720
namespace ns_TESObjectACTI_QIsRadio {
struct Object;

struct Object
{
	char pad00[0x140];
	unsigned short u140;
};

unsigned int TESObjectACTI_QIsRadio(Object* apThis)
{

	return (apThis->u140 >> 4) & 1;
}
}   // namespace ns_TESObjectACTI_QIsRadio

// @f4 0x14032c730
namespace ns_BSTScatterTableDefaultKVStorage_QKey_TESObjectACTIDefs {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_TESObjectACTIDefs(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_TESObjectACTIDefs

// @f4 0x14032c740
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QKey

// @f4 0x14032c750
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QKey

// @f4 0x14032c760
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QKey {
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QKey

// @f4 0x14032c770
namespace ns_BSTScatterTableEntry_QKey_TESObjectACTIDefs {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESObjectACTIDefs(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_TESObjectACTIDefs

// @f4 0x14032c780
namespace ns_BSTScatterTableEntry_QKey_uint_BGSKeyword {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BGSKeyword(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_uint_BGSKeyword

// @f4 0x14032c790
namespace ns_BSTScatterTableEntry_QKey_TESCondition {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESCondition(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_TESCondition

// @f4 0x14032c7a0
namespace ns_BSTScatterTableEntry_QKey_uint_BGSLocalizedString {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_uint_BGSLocalizedString(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_uint_BGSLocalizedString

// @f4 0x14032c7b0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectACTIDefs {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESObjectACTIDefs[];

void* BSTScatterTableKernel_QTerminatorAddr_TESObjectACTIDefs()
{
    return BSTScatterTableKernel_deadbeef_TESObjectACTIDefs;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESObjectACTIDefs

// @f4 0x14032c7c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSKeyword {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSKeyword[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_BGSKeyword()
{
    return BSTScatterTableKernel_deadbeef_uint_BGSKeyword;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSKeyword

// @f4 0x14032c7d0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESCondition {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESCondition[];

void* BSTScatterTableKernel_QTerminatorAddr_TESCondition()
{
    return BSTScatterTableKernel_deadbeef_TESCondition;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESCondition

// @f4 0x14032c7e0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSLocalizedString {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_uint_BGSLocalizedString[];

void* BSTScatterTableKernel_QTerminatorAddr_uint_BGSLocalizedString()
{
    return BSTScatterTableKernel_deadbeef_uint_BGSLocalizedString;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_uint_BGSLocalizedString

// @f4 0x14032c7f0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectACTIDefs {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_TESObjectACTIDefs(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_TESObjectACTIDefs

// @f4 0x14032c800
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSKeyword_QValue

// @f4 0x14032c810
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_TESCondition_QValue

// @f4 0x14032c820
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_BGSLocalizedString_QValue

// @f4 0x14032c830
namespace ns_BSTScatterTableEntry_QValue_TESObjectACTIDefs {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESObjectACTIDefs(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESObjectACTIDefs

// @f4 0x14032c840
namespace ns_BSTScatterTableEntry_QValue_uint_BGSKeyword {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_BGSKeyword(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BGSKeyword

// @f4 0x14032c850
namespace ns_BSTScatterTableEntry_QValue_TESCondition {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESCondition(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESCondition

// @f4 0x14032c860
namespace ns_BSTScatterTableEntry_QValue_uint_BGSLocalizedString {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_uint_BGSLocalizedString(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_uint_BGSLocalizedString

// @f4 0x14032c870
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESObjectACTIDefs {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESObjectACTIDefs(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESObjectACTIDefs
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032c980
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESCondition {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESCondition_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_TESCondition(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESCondition_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESCondition
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032ca90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_uint_BGSLocalizedString {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BGSLocalizedString_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void BSTScatterTableBase_Rehash_uint_BGSLocalizedString(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BGSLocalizedString_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_uint_BGSLocalizedString
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14032cba0
namespace ns_BSTHashMapBase_Remove_uint_BGSLocalizedString {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_uint_BGSLocalizedString(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_uint_BGSLocalizedString

// @f4 0x14032cbf0
namespace ns_BSTScatterTableKernel_Remove_BGSLocalizedString_BSTScatterTableDefaultKVStorage {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSLocalizedString_BSTScatterTableDefaultKVStorage(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSLocalizedString_BSTScatterTableDefaultKVStorage(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSLocalizedString_BSTScatterTableDefaultKVStorage

// @f4 0x14032cc10
namespace ns_BSTHashMapBase_RemoveAt_TESObjectACTIDefs {
// BSTHashMapBase_RemoveAt_TESObjectACTIDefs: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_TESObjectACTIDefs(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_TESObjectACTIDefs(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESObjectACTIDefs

// @f4 0x14032cc70
namespace ns_BSTHashMapBase_RemoveAt_TESCondition {
// BSTHashMapBase_RemoveAt_TESCondition: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_RemoveAt_TESCondition(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_RemoveAt_TESCondition(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_TESCondition

// @f4 0x14032ccd0
namespace ns_BSTScatterTableKernel_RemoveAt_TESObjectACTIDefs {
void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_TESObjectACTIDefs(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESObjectACTIDefs

// @f4 0x14032cd00
namespace ns_BSTScatterTableKernel_RemoveAt_TESCondition {
void BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_TESCondition(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_TESCondition

// @f4 0x14032cd30
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectACTIDefs {
// BSTScatterTableBase_RemoveAtImpl_TESObjectACTIDefs: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_TESObjectACTIDefs(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_TESObjectACTIDefs(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESObjectACTIDefs(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESObjectACTIDefs

// @f4 0x14032cd90
namespace ns_BSTScatterTableBase_RemoveAtImpl_TESCondition {
// BSTScatterTableBase_RemoveAtImpl_TESCondition: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_2(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_TESCondition(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_TESCondition(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_2(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_TESCondition(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_TESCondition

// @f4 0x14032cdf0
namespace ns_BSTScatterTableBase_RemoveImpl_uint_BGSLocalizedString {
struct Bucket;

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct WideStringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    void* allocator;
    Bucket* buckets;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(Bucket* storage, uint32_t hash, const uint32_t& key, bool* movedEntry);
    bool BSTScatterTableBase_RemoveImpl_uint_BGSLocalizedString(const uint32_t& key);
};

bool WideStringTable::BSTScatterTableBase_RemoveImpl_uint_BGSLocalizedString(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    bool movedEntry;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSLocalizedString_AlwaysMatchFunctor(buckets, hash, key, &movedEntry);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_uint_BGSLocalizedString

// @f4 0x14032ce80
namespace ns_BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESObjectACTIDefs(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator

// @f4 0x14032cfd0
namespace ns_BSTScatterTableKernel_SetAt_TESCondition_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESCondition(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESCondition_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESCondition(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESCondition_BSTScatterTableHeapAllocator

// @f4 0x14032d120
namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_BSTScatterTableHeapAllocator {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocalizedString_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_BGSLocalizedString(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x14032d270
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESObjectACTIDefs(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESObjectACTIDefs_RadioReceiverData_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESObjectACTIDefs(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESObjectACTIDefs_RadioReceiverData_BSTScatterTableHeapAllocator

// @f4 0x14032d300
namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_TESCondition(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_TESCondition_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_TESCondition(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_TESCondition_BSTScatterTableHeapAllocator

// @f4 0x14032d390
namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableHeapAllocator {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_uint_BGSLocalizedString(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSLocalizedString_NoOpPreviousValueFunctor(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_uint_BGSLocalizedString(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_BGSLocalizedString_BSTScatterTableHeapAllocator

// @f4 0x1429c4b50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI

// @f4 0x1429c4b80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectACTI {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectACTI(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectACTI

// @f4 0x1429c4b90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI

// @f4 0x1429c4ba0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI

// @f4 0x1429c4bb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI

// @f4 0x1429c4bc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI

// @f4 0x1429c4bd0
namespace ns_init_AltActivateTextMap_TESObjectACTI {
extern uint8_t atexit_AltActivateTextMap_TESObjectACTI;
void* atexit_atonexit(void*);

void* init_AltActivateTextMap_TESObjectACTI(void) {
    return atexit_atonexit(&atexit_AltActivateTextMap_TESObjectACTI);
}
}   // namespace ns_init_AltActivateTextMap_TESObjectACTI

// @f4 0x1429c4be0
namespace ns_init_ConditionsMap {
extern uint8_t atexit_ConditionsMap;
void* atexit_atonexit(void*);

void* init_ConditionsMap(void) {
    return atexit_atonexit(&atexit_ConditionsMap);
}
}   // namespace ns_init_ConditionsMap

// @f4 0x1429c4bf0
namespace ns_init_DEG_15_TESObjectACTI {
extern float DEG_1_TESObjectACTI;
extern const float real_41700000;
extern float DEG_15_TESObjectACTI;

// Static initialiser: derives one value from another by a constant scale.
void init_DEG_15_TESObjectACTI()
{
    DEG_15_TESObjectACTI = real_41700000 * DEG_1_TESObjectACTI;
}
}   // namespace ns_init_DEG_15_TESObjectACTI

// @f4 0x1429c4c10
namespace ns_init_DEG_1_TESObjectACTI {
extern float DEG_TO_RAD_TESObjectACTI;
extern float DEG_1_TESObjectACTI;

void init_DEG_1_TESObjectACTI()
{
    DEG_1_TESObjectACTI = DEG_TO_RAD_TESObjectACTI;
}
}   // namespace ns_init_DEG_1_TESObjectACTI

// @f4 0x1429c4c30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectACTI {
extern unsigned char EmptyIdentifierSC_TESObjectACTI[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectACTI()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESObjectACTI, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectACTI

// @f4 0x1429c4c40
namespace ns_init_KeywordMap {
extern uint8_t atexit_KeywordMap;
void* atexit_atonexit(void*);

void* init_KeywordMap(void) {
    return atexit_atonexit(&atexit_KeywordMap);
}
}   // namespace ns_init_KeywordMap

// @f4 0x1429c4c50
namespace ns_init_RadioReceiverDataMap {
extern uint8_t atexit_RadioReceiverDataMap;
void* atexit_atonexit(void*);

void* init_RadioReceiverDataMap(void) {
    return atexit_atonexit(&atexit_RadioReceiverDataMap);
}
}   // namespace ns_init_RadioReceiverDataMap

// @f4 0x1429c4c60
namespace ns_init_TESObjectACTIregister {
extern unsigned char TESObjectACTIregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsTESObjectACTI();

void init_TESObjectACTIregister()
{
    RegisterComponentAccessFunction_ctor(TESObjectACTIregister, 0x1b, GetComponentsTESObjectACTI);
}
}   // namespace ns_init_TESObjectACTIregister

// @f4 0x1429c4c80
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectACTI {
extern float fHk2BSScaleSC_TESObjectACTI;
extern float fBS2HkScaleSC_TESObjectACTI;

float init_bhkConvert_fBS2HkScaleSC_TESObjectACTI()
{
    fBS2HkScaleSC_TESObjectACTI = 1.0f / fHk2BSScaleSC_TESObjectACTI;
    return 1.0f / fHk2BSScaleSC_TESObjectACTI;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectACTI

// @f4 0x1429c4ca0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectACTI {
extern float DEG_15_TESObjectACTI;
extern float fMaxAngleToConsiderForwardC_TESObjectACTI;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectACTI()
{
    fMaxAngleToConsiderForwardC_TESObjectACTI = DEG_15_TESObjectACTI;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectACTI

// @f4 0x1429c4cc0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectACTI {
extern float DEG_15_TESObjectACTI;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectACTI;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectACTI()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectACTI = DEG_15_TESObjectACTI;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectACTI

// @f4 0x1429c4ce0
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectACTI {
extern float DEG_1_TESObjectACTI;
extern float fSmallAngleS_TESObjectACTI;

void init_Movement_Constants_fSmallAngleS_TESObjectACTI()
{
    fSmallAngleS_TESObjectACTI = DEG_1_TESObjectACTI;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectACTI

// @f4 0x1429c4d00
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectACTI {
extern float DEG_1_TESObjectACTI;
extern float fSmallAngleSpeedS_TESObjectACTI;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectACTI()
{
    fSmallAngleSpeedS_TESObjectACTI = DEG_1_TESObjectACTI;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectACTI

// @f4 0x1429c4d20
namespace ns_init_kActivatorIsSwitch {
extern unsigned char kActivatorIsSwitch[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_kActivatorIsSwitch();

void init_kActivatorIsSwitch()
{
    BGSDefaultObject_ctor(kActivatorIsSwitch, "ActivatorIsSwitch", 4, "Keyword to signify whether an Activator is a switch.");
    atexit_atonexit(atexit_kActivatorIsSwitch);
}
}   // namespace ns_init_kActivatorIsSwitch

// @f4 0x1429c4d60
namespace ns_init_sActivatorFactory {
extern void* sActivatorFactory;
extern void* ConcreteObjectFormFactory_TESObjectACTI_27_0_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sActivatorFactory();
int atexit_atonexit(void (*apFunc)());

void init_sActivatorFactory()
{
	IFormFactory_RegisterFormFactory(0x1b, &sActivatorFactory);
	sActivatorFactory = ConcreteObjectFormFactory_TESObjectACTI_27_0_3_vftable;
	atexit_atonexit(atexit_sActivatorFactory);
}
}   // namespace ns_init_sActivatorFactory

// @f4 0x1429c4df0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectACTI {
extern "C" float fBS2HkScaleSC_TESObjectACTI;
extern "C" float vBS2HkScaleSC_TESObjectACTI;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectACTI;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectACTI;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectACTI()
{
    float v = fBS2HkScaleSC_TESObjectACTI;
    vBS2HkScaleSC_TESObjectACTI = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectACTI = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectACTI = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectACTI

// @f4 0x1429c4e20
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectACTI {
extern "C" float fHk2BSScaleSC_TESObjectACTI;
extern "C" float vHk2BSScaleSC_TESObjectACTI;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectACTI;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectACTI;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectACTI()
{
    float v = fHk2BSScaleSC_TESObjectACTI;
    vHk2BSScaleSC_TESObjectACTI = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectACTI = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectACTI = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectACTI

// @f4 0x142b647a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectACTI

// @f4 0x142b64800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESObjectACTI

// @f4 0x142b64810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESObjectACTI

// @f4 0x142b64820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESObjectACTI

// @f4 0x142b64830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESObjectACTI

// @f4 0x142b64840
namespace ns_atexit_AltActivateTextMap_TESObjectACTI {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AltActivateTextMap_at_8_TESObjectACTI;
void BSTScatterTableBase_dtor_uint_BGSLocalizedString(void *object);

void atexit_AltActivateTextMap_TESObjectACTI() { BSTScatterTableBase_dtor_uint_BGSLocalizedString(&AltActivateTextMap_at_8_TESObjectACTI); }
}   // namespace ns_atexit_AltActivateTextMap_TESObjectACTI

// @f4 0x142b64850
namespace ns_atexit_ConditionsMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ConditionsMap_at_8;
void BSTScatterTableBase_dtor_TESCondition(void *object);

void atexit_ConditionsMap() { BSTScatterTableBase_dtor_TESCondition(&ConditionsMap_at_8); }
}   // namespace ns_atexit_ConditionsMap

// @f4 0x142b64860
namespace ns_atexit_KeywordMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordMap_at_8;
void BSTScatterTableBase_dtor_uint_BGSKeyword(void *object);

void atexit_KeywordMap() { BSTScatterTableBase_dtor_uint_BGSKeyword(&KeywordMap_at_8); }
}   // namespace ns_atexit_KeywordMap

// @f4 0x142b64870
namespace ns_atexit_RadioReceiverDataMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioReceiverDataMap_at_8;
void BSTScatterTableBase_dtor_TESObjectACTIDefs(void *object);

void atexit_RadioReceiverDataMap() { BSTScatterTableBase_dtor_TESObjectACTIDefs(&RadioReceiverDataMap_at_8); }
}   // namespace ns_atexit_RadioReceiverDataMap

// @f4 0x142b64880
namespace ns_atexit_kActivatorIsSwitch {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char kActivatorIsSwitch;
void BGSDefaultObject_dtor(void *object);

void atexit_kActivatorIsSwitch() { BGSDefaultObject_dtor(&kActivatorIsSwitch); }
}   // namespace ns_atexit_kActivatorIsSwitch
