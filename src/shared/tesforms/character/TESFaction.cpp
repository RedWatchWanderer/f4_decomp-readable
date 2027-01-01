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
#include "shared/AlwaysMatchFunctor.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/IFormFactory.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterTable.h"
#include "shared/ValueChainNode.h"
#include "SEX.h"
#include "shared/BGSLocalizedString.h"
#include "types/FACTION_DATA.h"
#include "types/TESFullName.h"
#include "types/TESReactionForm.h"
#include "types/PackageLocation.h"
#include "shared/TESCondition.h"
#include "types/BGSListForm.h"
#include "types/BGSOutfit.h"
#include "types/FACTION_CRIME_DATA.h"
#include "types/FACTION_VENDOR_DATA.h"
#include "types/GROUP_REACTION.h"
#include "types/PACK_LOC_FILE.h"
#include "types/RANK_DATA.h"
#include "AITimeStamp.h"
#include "types/TESTexture.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"

// @f4 0x1405a42e0  bsmain/BSModelDB.h:365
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

// @f4 0x1405a4300  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESFaction_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::TESFaction_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1405a4340  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESFaction_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1405a4350  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESFaction_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESFaction_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_3917b636_operator_call

// @f4 0x1405a43a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFaction_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESFaction_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESFaction_lambda_4b841932_operator_call

// @f4 0x1405a4410  bsmain/Setting.h:704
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

int TESFaction_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x1405a4470  bsmain/Setting.h:728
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
    bool* bres;        // +0x00
    Handler* __this;  // +0x08
};

int TESFaction_lambda_8070c6ed_operator_call(Owner* self, void* unused, Arg* arg)
{
    if (arg) {
        *self->bres &= self->__this->Process(arg);
    }
    return 1;
}

// @f4 0x1405a44b0  shared/tesforms/character/TESFaction.cpp:979
struct ScrapStreamer
{
    char pad00[0x10];
    const uint8_t* pLoc;      // 0x10
};

struct FACTION_RANK
{
    uint64_t pFaction;             // 0x00
    uint8_t cRank;               // 0x08
    void LoadFrom(ScrapStreamer* stream);
};

void FACTION_RANK::LoadFrom(ScrapStreamer* stream)
{
    union { uint32_t whole; uint8_t b[4]; } u;
    u.whole = 0;
    u.b[0] = *stream->pLoc++;
    u.b[1] = *stream->pLoc++;
    u.b[2] = *stream->pLoc++;
    u.b[3] = *stream->pLoc++;
    cRank = *stream->pLoc++;
    pFaction = u.whole;
}

// @f4 0x1405a45b0  shared/tesforms/character/TESFaction.cpp:68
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

// @f4 0x1405a4630  shared/tesforms/character/TESFaction.cpp:74
namespace ns_TESFaction_InitializeData {


struct FACTION_CRIME_DATA {
    uint64_t pFactionJailMarker;
    uint64_t pFactionWaitMarker;
    uint64_t pFactionStolenContainer;
    uint64_t pFactionPlayerInventoryContainer;
    uint64_t pCrimeGroup;
    uint64_t pJailOutfit;
    bool bArrest;
    bool bAttackOnSight;
    uint16_t Crimevalues_iMurderCrimeGold;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
};

struct FACTION_VENDOR_DATA {
    uint16_t VendorValues_iStartHour;
    uint16_t VendorValues_iEndHour;
    uint32_t VendorValues_iLocationRadius;
    uint8_t VendorValues_bBuysStolen;
    uint8_t VendorValues_bNotBuySell;
    uint8_t VendorValues_bBuysNonStolen;
    uint8_t unk0b;
    uint32_t unk0c;
    uint64_t pVendorLocation;
    uint64_t pVendorConditions;
    uint64_t pVendorSellBuyList;
    uint64_t pMerchantContainer;
    uint32_t uiLastDayReset;
    uint32_t unk34;
};

struct AITimeStamp {
    void Set(const float& val) {
        memcpy(&fTimeStamp, &val, sizeof(fTimeStamp));
    }
    float fTimeStamp;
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
    float initTime = -FLT_MAX;
    iMajorCrime = 0;
    iMinorCrime = 0;
    memset(&data, 0, 4);
    memset(&CrimeData, 0, sizeof(CrimeData));
    CrimeData.bArrest = true;
    CrimeData.bAttackOnSight = true;
    memset(&VendorData, 0, sizeof(VendorData));
    VendorData.VendorValues_bBuysStolen = 1;
    VendorData.VendorValues_iEndHour = 0x18;
    VendorData.VendorValues_bBuysNonStolen = 1;
    pCrimeGoldMap = 0;
    fPCEnemyFlagTimeStamp = 3.402823466e+38F;
    VendorData.uiLastDayReset = 0xffffffff;
    fResistArrestTimeStamp.Set(initTime);
}
}   // namespace ns_TESFaction_InitializeData

// @f4 0x1405a4700  shared/tesforms/character/TESFaction.cpp:97
namespace ns_TESFaction_ClearData {
struct TESFaction;
class PackageLocation;
struct Type2_50;

struct TESFaction
{
	char pad00[0x50];
	Type2_50* pCrimeGoldMap;
	char pad58[0x60];
	PackageLocation* VendorData_pVendorLocation;
	unsigned __int64 VendorData_pVendorConditions;
};

class PackageLocation
{

public:
	virtual ~PackageLocation();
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

void TESFaction_ClearData(TESFaction* apThis)
{
	TESFaction_ClearRankDataList();
	PackageLocation* pb82 = apThis->VendorData_pVendorLocation;
	if (pb82)
	{
	delete pb82;
	}
	unsigned __int64 uc02 = apThis->VendorData_pVendorConditions;
	if (uc02)
	{
	TESCondition_dtor(uc02);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)uc02, false);
	}
	Type2_50* p502 = apThis->pCrimeGoldMap;
	if (p502)
	{
	BSTScatterTableBase_dtor_TESNPC_uint(&p502->k8);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p502, false);
	}
}
}   // namespace ns_TESFaction_ClearData

// @f4 0x1405a47c0  shared/tesforms/character/TESFaction.cpp:292
namespace ns_TESFaction_Load {
// src: RTTI (TESFaction). Loads a faction record from the plugin file:
// reads every chunk (ranks, reactions, crime and vendor data).

struct TESFile
{
    uint64_t unk000[86];
    uint16_t m_currentform_sFormVersion;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t m_actualChunkSize;          // +0x2b8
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
    char* pPtr;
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

struct RANK_DATA
{
    uint64_t MaleRankTitle;          // +0x00
    uint64_t FemaleRankTitle;        // +0x08
    uint64_t insignia;           // +0x10
    uint64_t TextureInsignia_TextureName;
};


class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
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

    uint64_t unk08[3];
};

class TESFullName
{
public:
    virtual void Unk00();
    uint64_t strFullName;
};

class FactionReactions
{
public:
    virtual void Unk00();
    ListNode reactions;          // +0x38
    uint64_t unk48[2];
};

class TESFaction : public TESForm, public TESFullName, public FactionReactions
{
public:
    bool Load(TESFile* file);

    int32_t  data;               // +0x58
    uint32_t unk5c;
    uint64_t CrimeData_pFactionJailMarker;         // +0x60
    uint64_t CrimeData_pFactionWaitMarker;         // +0x68
    uint64_t CrimeData_pFactionStolenContainer;        // +0x70
    uint64_t CrimeData_pFactionPlayerInventoryContainer;    // +0x78
    uint64_t CrimeData_pCrimeGroup;         // +0x80
    uint64_t CrimeData_pJailOutfit;         // +0x88
    uint8_t  CrimeData_Crimevalues[0x14];  // +0x90
    uint32_t unka4;
    uint8_t  VendorData_VendorValues[0x0c]; // +0xa8
    uint32_t unkb4;
    void*    VendorData_pVendorLocation;     // +0xb8
    void*    VendorData_pVendorConditions;   // +0xc0
    uint64_t VendorData_pVendorSellBuyList;         // +0xc8
    uint64_t VendorData_pMerchantContainer;        // +0xd0
    uint64_t unkd8;
    ListNode m_rankDataList;              // +0xe0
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
void*   PackageLocation_ctor_PACK_LOC_FILE(void* location, PACK_LOC_FILE* data);
void    TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void    BGSLocalizedString_LoadChunk(void* text, TESFile* file);
void    TESFile_GetChunkData_char(TESFile* file, char* buffer);
void    TESTexture_SetTextureName(void* insignia, const char* text);
void    BGSLocalizedString_ctor(void* text);
void    TESTexture_ctor(void* insignia);
void    TESFile_GetChunkDataStructStream_GROUP_REACTION(TESFile* file, void* reaction);
void    TESForm_LoadSoundTagComponent(TESFaction* form, TESFile* file);

bool TESFaction::Load(TESFile* apFile)
{
    RANK_DATA* rank = 0;
    TESForm_LoadForm(this, apFile);
    do {
        switch (TESFile_GetTESChunk(apFile)) {
        case 'CNEV':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                VendorData_pMerchantContainer = dataOld;
            }
            break;
        case 'AVRC':
            TESFile_GetChunkData_uint(apFile, CrimeData_Crimevalues, 0x14);
            break;
        case 'ATAD':
            if (apFile->m_currentform_sFormVersion < 9) {
                char dataOld;
                TESForm_LoadData(this, apFile, &dataOld, 1);
                data = dataOld;
            } else {
                TESForm_LoadData(this, apFile, &data, 4);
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
                VendorData_pVendorConditions = conditions;
                TESCondition_LoadCompact(conditions, apFile);
            }
            break;
        case 'DAMV':
            TESForm_LoadVMData(this, apFile);
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->m_actualChunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(apFile);
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 'DVLP':
            {
                PACK_LOC_FILE PLData;
                memset(&PLData, 0, 0x10);
                TESFile_GetChunkData_uint(apFile, &PLData, 0x10);
                void* p = AllocateDefaultAlignedBytes(0x20);
                if (p)
                    p = PackageLocation_ctor_PACK_LOC_FILE(p, &PLData);
                else
                    p = 0;
                VendorData_pVendorLocation = p;
            }
            break;
        case 'DNEV':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                VendorData_pVendorSellBuyList = dataOld;
            }
            break;
        case 'LIAJ':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pFactionJailMarker = dataOld;
            }
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 'LOTS':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pFactionStolenContainer = dataOld;
            }
            break;
        case 'MANF':
            if (rank)
                BGSLocalizedString_LoadChunk(&rank->FemaleRankTitle, apFile);
            break;
        case 'MANI':
            if (rank) {
                ScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->m_actualChunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_char(apFile, text);
                TESTexture_SetTextureName(&rank->insignia, text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
            }
            break;
        case 'MANM':
            if (rank)
                BGSLocalizedString_LoadChunk(&rank->MaleRankTitle, apFile);
            break;
        case 'MANR':
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            rank = (RANK_DATA*)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
            if (rank) {
                BGSLocalizedString_ctor(&rank->MaleRankTitle);
                BGSLocalizedString_ctor(&rank->FemaleRankTitle);
                TESTexture_ctor(&rank->insignia);
                {
                    ListNode* tail = &m_rankDataList;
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
                TESFile_GetChunkDataStructStream_GROUP_REACTION(apFile, reaction);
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
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pFactionPlayerInventoryContainer = dataOld;
            }
            break;
        case 'NRTP':
            LoadPattern(apFile);
            break;
        case 'PCTS':
            TESForm_LoadSoundTagComponent(this, apFile);
            break;
        case 'RGRC':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pCrimeGroup = dataOld;
            }
            break;
        case 'TIAW':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pFactionWaitMarker = dataOld;
            }
            break;
        case 'TUOJ':
            {
                uint32_t dataOld = 0;
                TESFile_GetChunkData_uint(apFile, &dataOld, 4);
                CrimeData_pJailOutfit = dataOld;
            }
            break;
        case 'VNEV':
            TESFile_GetChunkData_uint(apFile, VendorData_VendorValues, 0x0c);
            break;
        }
    } while (TESFile_NextChunk(apFile));
    return true;
}
}   // namespace ns_TESFaction_Load

// @f4 0x1405a4f10  shared/tesforms/character/TESFaction.cpp:450
namespace ns_TESFaction_InitItemImpl {
// src: executable RTTI descriptors for TESForm, TESObjectREFR, BGSListForm, BGSOutfit.
class TESForm{public:virtual ~TESForm();unsigned p8,pc,iFormFlags,iFormID;void* GetFile(int);void SetInitialized(bool);bool IsDeleted()const{return (iFormFlags>>3)&1;}};
TESForm* TESForm_GetFormByNumericID(unsigned);void TESForm_AddCompileIndex(unsigned&,void*);
extern unsigned short iCrimeGoldMurder_uValue_str,iCrimeGoldAttack_uValue_str,iCrimeGoldTrespass_uValue_str,iCrimeGoldPickpocket_uValue_str,iCrimeGoldEscape_uValue_str;extern float fCrimeGoldSteal_uValue_str;
struct TESFaction;struct Location{void PackageLocation_InitItem(TESFaction*);};struct Condition{void TESCondition_InitItem(TESFaction*);};
struct TESFaction:TESForm{char fields18[0x40];unsigned data;TESObjectREFR* CrimeData_pFactionJailMarker;TESObjectREFR* CrimeData_pFactionWaitMarker;TESObjectREFR* CrimeData_pFactionStolenContainer;TESObjectREFR* CrimeData_pFactionPlayerInventoryContainer;BGSListForm* CrimeData_pCrimeGroup;BGSOutfit* CrimeData_pJailOutfit;char CrimeData_Crimevalues_bArrest,CrimeData_Crimevalues_bAttackOnSight;unsigned short CrimeData_Crimevalues_iMurderCrimeGold,CrimeData_Crimevalues_iAssaultCrimeGold,CrimeData_Crimevalues_iTrespassCrimeGold,CrimeData_Crimevalues_iPickpocketCrimeGold;float CrimeData_Crimevalues_fStealCrimeGoldMult;unsigned short CrimeData_Crimevalues_iEscapeCrimeGold,pada2;char fieldsa4[0x14];Location* VendorData_pVendorLocation;Condition* VendorData_pVendorConditions;BGSListForm* VendorData_pVendorSellBuyList;TESObjectREFR* VendorData_pMerchantContainer;bool DefaultCrime()const{return (data>>12)&1;}void TESFaction_InitItemImpl();};
void TESFaction::TESFaction_InitItemImpl(){if(IsDeleted())return;unsigned uitempint;
uitempint=(unsigned)(size_t)CrimeData_pFactionJailMarker;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pFactionJailMarker=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));}
uitempint=(unsigned)(size_t)CrimeData_pFactionWaitMarker;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pFactionWaitMarker=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));}
uitempint=(unsigned)(size_t)CrimeData_pFactionStolenContainer;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pFactionStolenContainer=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));}
uitempint=(unsigned)(size_t)CrimeData_pFactionPlayerInventoryContainer;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pFactionPlayerInventoryContainer=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));}
uitempint=(unsigned)(size_t)CrimeData_pCrimeGroup;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pCrimeGroup=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(uitempint));}
if(CrimeData_pJailOutfit){uitempint=(unsigned)(size_t)CrimeData_pJailOutfit;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));CrimeData_pJailOutfit=dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(uitempint));}
}
if(DefaultCrime()){CrimeData_Crimevalues_iMurderCrimeGold=iCrimeGoldMurder_uValue_str;CrimeData_Crimevalues_iAssaultCrimeGold=iCrimeGoldAttack_uValue_str;CrimeData_Crimevalues_fStealCrimeGoldMult=fCrimeGoldSteal_uValue_str;CrimeData_Crimevalues_iTrespassCrimeGold=iCrimeGoldTrespass_uValue_str;CrimeData_Crimevalues_iPickpocketCrimeGold=iCrimeGoldPickpocket_uValue_str;CrimeData_Crimevalues_iEscapeCrimeGold=iCrimeGoldEscape_uValue_str;}
if(VendorData_pVendorLocation)VendorData_pVendorLocation->PackageLocation_InitItem(this);if(VendorData_pVendorConditions)VendorData_pVendorConditions->TESCondition_InitItem(this);
if(VendorData_pVendorSellBuyList){uitempint=(unsigned)(size_t)VendorData_pVendorSellBuyList;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));VendorData_pVendorSellBuyList=dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(uitempint));}}
if(VendorData_pMerchantContainer){uitempint=(unsigned)(size_t)VendorData_pMerchantContainer;if(uitempint){TESForm_AddCompileIndex(uitempint,GetFile(-1));VendorData_pMerchantContainer=dynamic_cast<TESObjectREFR*>(TESForm_GetFormByNumericID(uitempint));}}
SetInitialized(true);}
}   // namespace ns_TESFaction_InitItemImpl

// @f4 0x1405a5260  shared/tesforms/character/TESFaction.cpp:583
namespace ns_TESFaction_TryResetVendorContainer {
extern "C" void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" uint32_t iDaysToRespawnVendor_uValue_str;
extern "C" uint32_t Calendar_GetDaysPassed(void* self);
extern "C" bool TESObjectREFR_GetRefRespawns(void* self);

struct TESFaction {
    void* vtable;
    uint8_t unk08[0xc8];
    void* VendorData_pMerchantContainer;
    uint32_t VendorData_uiLastDayReset;
};

extern "C" bool TESFaction_TryResetVendorContainer(TESFaction* self)
{
    uint32_t uicurrent = Calendar_GetDaysPassed(BSTSingletonSDMBase_pinstanceS_Calendar);
    uint32_t ecx = self->VendorData_uiLastDayReset;
    if (ecx != 0xFFFFFFFFU) {
        uint32_t edx = uicurrent - ecx;
        if (edx < iDaysToRespawnVendor_uValue_str) {
            return false;
        }
    }
    self->VendorData_uiLastDayReset = uicurrent;
    reinterpret_cast<TESObjectREFR*>(self)->AddChange(0x40000000U);
    void* rcx = self->VendorData_pMerchantContainer;
    if (rcx != nullptr) {
        void** vtbl2 = *reinterpret_cast<void***>(rcx);
        bool al = TESObjectREFR_GetRefRespawns(rcx);
        reinterpret_cast<void(*)(void*, bool)>(vtbl2[0xb1])(self->VendorData_pMerchantContainer, !al);
    }
    return true;
}
}   // namespace ns_TESFaction_TryResetVendorContainer

// @f4 0x1405a5370  shared/tesforms/character/TESFaction.cpp:226
namespace ns_TESFaction_GetRankName {


class TESFaction
{
public:
    char const* GetRankName(SEX aiSex, RANK_DATA* apRankData) const;
};

extern "C" uint32_t BGSLocalizedString_QLength(const BGSLocalizedString* str);
extern "C" const char* BGSLocalizedString_QString(const BGSLocalizedString* str);

// src: PC_PDB_2019 0x1405a5370
char const* TESFaction::GetRankName(SEX aiSex, RANK_DATA* apRankData) const
{
    const char* pName = "DUMMY";
    if (apRankData)
    {
        switch (aiSex)
        {
        case SEX_FEMALE:
            if (BGSLocalizedString_QLength(&apRankData->FemaleRankTitle) != 0)
                return BGSLocalizedString_QString(&apRankData->FemaleRankTitle);
        case SEX_MALE:
            if (BGSLocalizedString_QLength(&apRankData->MaleRankTitle) != 0)
                return BGSLocalizedString_QString(&apRankData->MaleRankTitle);
        }
        return pName;
    }
    return "DUMMY";
}
}   // namespace ns_TESFaction_GetRankName

// @f4 0x1405a53f0  shared/tesforms/character/TESFaction.cpp:256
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
        reinterpret_cast<SimpleListNode<NamedEntry>*>(this + 0xE0);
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

// @f4 0x1405a5470  shared/tesforms/character/TESFaction.cpp:272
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

// @f4 0x1405a55c0  shared/tesforms/character/TESFaction.cpp:934
namespace ns_TESFaction_SetPCAnEnemy {
class TESFaction;

class TESFaction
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
	unsigned int data;
	char pad5c[0xa0];
	float fPCEnemyFlagTimeStamp;
public:
    void SetPCAnEnemy(bool auiArg1, bool auiArg2);
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern unsigned __int64 pPlayer;
float Calendar_GetDaysPassedExact(unsigned __int64);
void ProcessLists_RemoveCrimeFactionCrime(unsigned __int64, TESFaction*);
void Actor_ClearCachedFactionFightReaction_bool(unsigned __int64, unsigned char);

void TESFaction::SetPCAnEnemy(bool abVal, bool abClearCrime)
{
	if ((unsigned char)abVal)
	{
	data = data | 8;
	}
	else
	{
	data = data & 0xfffffff7;
	}
	V13(2);
	if ((unsigned char)((unsigned char)abVal))
	{
	float daysPassedExact = Calendar_GetDaysPassedExact(BSTSingletonSDMBase_pinstanceS_Calendar);
	fPCEnemyFlagTimeStamp = daysPassedExact * 24.0f;
	V13(0x80000000);
	}
	else
	{
	if ((unsigned char)((unsigned char)abClearCrime))
	{
	ProcessLists_RemoveCrimeFactionCrime(BSTSingletonSDMBase_pinstanceS_ProcessLists, this);
	}
	}
	Actor_ClearCachedFactionFightReaction_bool(pPlayer, 1);
}
}   // namespace ns_TESFaction_SetPCAnEnemy

// @f4 0x1405a5690  shared/tesforms/character/TESFaction.cpp:897
namespace ns_TESFaction_GetIgnoringCrimeType {
namespace PackageNS
{
enum CRIME_TYPE { CRIME_TYPE_STEAL, CRIME_TYPE_PICKPOCKET, CRIME_TYPE_TRESPASS, CRIME_TYPE_ATTACK, CRIME_TYPE_MURDER };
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
bool TESFaction::GetIgnoringCrimeType(PackageNS::CRIME_TYPE aeType) const
{
    using namespace PackageNS;
    bool ignored = false;
    switch (aeType) {
    case CRIME_TYPE_STEAL: ignored = (GetFactionFlags() & (1u << 9)) != 0; break;
    case CRIME_TYPE_PICKPOCKET: ignored = (GetFactionFlags() & (1u << 13)) != 0; break;
    case CRIME_TYPE_TRESPASS: ignored = (GetFactionFlags() & (1u << 10)) != 0; break;
    case CRIME_TYPE_ATTACK: ignored = (GetFactionFlags() & (1u << 8)) != 0; break;
    case CRIME_TYPE_MURDER: ignored = (GetFactionFlags() & (1u << 7)) != 0; break;
    }
    return ignored;
}
}   // namespace ns_TESFaction_GetIgnoringCrimeType

// @f4 0x1405a56e0  shared/tesforms/character/TESFaction.cpp:927
namespace ns_TESFaction_IsFactionInCrimeGroup {

// The owner holding the sub-object pointer.  src: reasoned name
struct TESFaction {
    char pad00[0x80];
    BGSListForm* object;    // +0x80
    bool IsFactionInCrimeGroup();
};

extern "C" int32_t BGSListForm_GetItemIndex(BGSListForm* object);

// Tells whether the owner's object accepts the current request.  src: PDB 1.10.155 (name)
bool TESFaction::IsFactionInCrimeGroup()
{
    BGSListForm* object = this->object;
    if (object != NULL && BGSListForm_GetItemIndex(object) >= 0)
        return true;

    return false;
}
}   // namespace ns_TESFaction_IsFactionInCrimeGroup

// @f4 0x1405a5710  shared/tesforms/character/TESFaction.cpp:837
namespace ns_TESFaction_AddMinorCrime {
class TESFaction;

class TESFaction
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xec];
	unsigned int iMinorCrime;
public:
    void AddMinorCrime(int auiArg1);
};

void TESFaction::AddMinorCrime(int aiCount)
{
	iMinorCrime = iMinorCrime + (unsigned int)aiCount;
	AddChange(0x80000000);
}
}   // namespace ns_TESFaction_AddMinorCrime

// @f4 0x1405a5730  shared/tesforms/character/TESFaction.cpp:857
namespace ns_TESFaction_SetMinorCrime {
class TESFaction;

class TESFaction
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xec];
	unsigned int iMinorCrime;
public:
    void SetMinorCrime(int auiArg1);
};

void TESFaction::SetMinorCrime(int aiCount)
{
	iMinorCrime = (unsigned int)aiCount;
	AddChange(0x80000000);
}
}   // namespace ns_TESFaction_SetMinorCrime

// @f4 0x1405a5750  shared/tesforms/character/TESFaction.cpp:847
namespace ns_TESFaction_AddMajorCrime {
class TESFaction;

class TESFaction
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange(unsigned int);
	char pad08[0xe8];
	unsigned int iMajorCrime;
public:
    void AddMajorCrime(int auiArg1);
};

void TESFaction::AddMajorCrime(int aiCount)
{
	iMajorCrime = iMajorCrime + (unsigned int)aiCount;
	AddChange(0x80000000);
}
}   // namespace ns_TESFaction_AddMajorCrime

// @f4 0x1405a5770  shared/tesforms/character/TESFaction.cpp:867
namespace ns_TESFaction_SetMajorCrime {
class TESFaction;

class TESFaction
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
	unsigned int iMajorCrime;
public:
    void SetMajorCrime(int auiArg1);
};

void TESFaction::SetMajorCrime(int aiCount)
{
	iMajorCrime = (unsigned int)aiCount;
	V13(0x80000000);
}
}   // namespace ns_TESFaction_SetMajorCrime

// @f4 0x1405a5940  shared/tesforms/character/TESFaction.cpp:522
namespace ns_TESFaction_SetFactionReaction {
extern "C" {
    void TESReactionForm_SetReaction(void* param);
}

struct TESFaction {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
    void SetFactionReaction();
};

void TESFaction::SetFactionReaction() {
    TESReactionForm_SetReaction((uint8_t*)this + 0x30);

    void* vtable = this->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TESFaction*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESFaction_SetFactionReaction

// @f4 0x1405a5970  shared/tesforms/character/TESFaction.cpp:513
namespace ns_TESFaction_GetFactionReaction {
struct TESFaction;

struct TESFaction
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    void GetFactionReaction();
};

void TESReactionForm_GetReaction(void*);

void TESFaction::GetFactionReaction()
{
    TESReactionForm_GetReaction(&m30);
}
}   // namespace ns_TESFaction_GetFactionReaction

// @f4 0x1405a5980  shared/tesforms/character/TESFaction.cpp:532
namespace ns_TESFaction_ModFactionReaction {
extern "C" {
    void TESReactionForm_ModReaction(void* param);
}

struct TESFaction {
    void* vtable;
    uint64_t SourceFiles;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t strFullName;
    uint64_t unk_field_0x30;
    void ModFactionReaction();
};

void TESFaction::ModFactionReaction() {
    TESReactionForm_ModReaction((uint8_t*)this + 0x30);

    void* vtable = this->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TESFaction*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESFaction_ModFactionReaction

// @f4 0x1405a59b0  shared/tesforms/character/TESFaction.cpp:540
namespace ns_TESFaction_SetFactionFightReaction {
extern "C" {
    void TESReactionForm_SetFightReaction(void* param);
}

struct TESFaction {
    void* vtable;
    uint64_t unk_field_0x08;
    uint64_t unk_field_0x10;
    uint64_t unk_field_0x18;
    uint64_t unk_field_0x20;
    uint64_t unk_field_0x28;
    uint64_t unk_field_0x30;
    void SetFactionFightReaction();
};

void TESFaction::SetFactionFightReaction() {
    TESReactionForm_SetFightReaction((uint8_t*)this + 0x30);

    void* vtable = this->vtable;
    int32_t arg_edx = 4;

    typedef void (*VirtualFuncPtr)(TESFaction*, int32_t);
    const void** vtable_ptr = static_cast<const void**>(vtable);
    VirtualFuncPtr func = reinterpret_cast<VirtualFuncPtr>(vtable_ptr[0x68 / sizeof(void*)]);
    func(this, arg_edx);
}
}   // namespace ns_TESFaction_SetFactionFightReaction

// @f4 0x1405a59f0  shared/tesforms/character/TESFaction.cpp:632
namespace ns_TESFaction_SaveGame {
class TESFaction;

// A save-game buffer: its bytes at +0x08, capacity at +0x10, used size at +0x14 and change flags at +0x1B.
struct BGSSaveFormBuffer {
    void* unk00;        // 00
    uint8_t* Buffer;      // 08
    uint32_t iBufferSize;  // 10
    uint32_t iBufferPosition;      // 14
};

void TESForm_SaveGame(TESFaction* faction, BGSSaveFormBuffer* buffer);  // saves the form part
void TESReactionForm_SaveGame(void* reactions, BGSSaveFormBuffer* buffer);      // saves the reactions
void AITimeStamp_SaveGame(void* crimeData, BGSSaveFormBuffer* buffer);      // saves the crime gold
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);        // grows the buffer

// The buffer's change flags (+0x1B).
inline uint32_t FactionChangeFlags(const BGSSaveFormBuffer* buffer)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(buffer) + 0x1B);
}

// Whether a change flag bit is set.
inline bool FactionChanged(const BGSSaveFormBuffer* buffer, uint32_t bit)
{
    return (FactionChangeFlags(buffer) >> bit) & 1;
}

// Appends a value to a save buffer.
template <class T>
inline void FactionSaveWrite(BGSSaveFormBuffer* buffer, T value)
{
    const uint32_t size = buffer->iBufferPosition + sizeof(T);
    if (size > buffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->Buffer + buffer->iBufferPosition) = value;
    buffer->iBufferPosition = size;
}

// src: RTTI .?AVTESFaction@@, virtual function slot 17 (the form's save-game slot); the real name is not known yet.
// Saves the faction's changed state: the form and its reactions, then, by change flag, its flags (bit 1), its crime
// values and gold (bit 31) and its other value (bit 30).
void TESFaction_SaveGame(TESFaction* faction, BGSSaveFormBuffer* apSaveGameBuffer)
{
    char* self = reinterpret_cast<char*>(faction);
    TESForm_SaveGame(faction, apSaveGameBuffer);
    TESReactionForm_SaveGame(self + 0x30, apSaveGameBuffer);
    if (FactionChanged(apSaveGameBuffer, 1)) {
        FactionSaveWrite(apSaveGameBuffer, *reinterpret_cast<uint32_t*>(self + 0x58));
    }
    if (FactionChangeFlags(apSaveGameBuffer) & 0x80000000) {
        FactionSaveWrite(apSaveGameBuffer, *reinterpret_cast<uint32_t*>(self + 0xF0));
        FactionSaveWrite(apSaveGameBuffer, *reinterpret_cast<uint32_t*>(self + 0xF4));
        AITimeStamp_SaveGame(self + 0xF8, apSaveGameBuffer);
        FactionSaveWrite(apSaveGameBuffer, *reinterpret_cast<float*>(self + 0xFC));
    }
    if (FactionChanged(apSaveGameBuffer, 30)) {
        FactionSaveWrite(apSaveGameBuffer, *reinterpret_cast<uint32_t*>(self + 0xD8));
    }
}
}   // namespace ns_TESFaction_SaveGame

// @f4 0x1405a5b40  shared/tesforms/character/TESFaction.cpp:656
namespace ns_TESFaction_LoadGame {
struct TESFaction;
struct BGSLoadFormBuffer;

struct Member30_Object
{
	char data[0x28];
};

struct FACTION_DATA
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


struct Memberfc_Object
{
	char data[0x8];
};

struct TESFaction
{
	char pad00[0x30];
	Member30_Object k30;
	FACTION_DATA k58;
	Memberd8_Object kd8;
	Memberf0_Object iMajorCrime;
	Memberf4_Object iMinorCrime;
	AITimeStamp fResistArrestTimeStamp;
	Memberfc_Object kfc;
};

struct BGSLoadFormBuffer
{
	char pad00[0x40];
	unsigned int iChangeFlags;
};

void TESForm_LoadGame();
void TESReactionForm_LoadGame(void*, BGSLoadFormBuffer*);
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer*, void*, unsigned int, unsigned int);
void AITimeStamp_LoadGame(void*, BGSLoadFormBuffer*);

void TESFaction_LoadGame(TESFaction* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
	TESForm_LoadGame();
	TESReactionForm_LoadGame(&apThis->k30, apLoadGameBuffer);
	if (((unsigned char)(apLoadGameBuffer->iChangeFlags >> 1) & 1))
	{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k58, 4, 4);
	}
	if ((apLoadGameBuffer->iChangeFlags & 0x80000000))
	{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->iMajorCrime, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->iMinorCrime, 4, 4);
	AITimeStamp_LoadGame(&apThis->fResistArrestTimeStamp, apLoadGameBuffer);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->kfc, 4, 4);
	}
	if (((unsigned char)(apLoadGameBuffer->iChangeFlags >> 0x1e) & 1))
	{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->kd8, 4, 4);
	}
}
}   // namespace ns_TESFaction_LoadGame

// @f4 0x1405a5c20  shared/tesforms/character/TESFaction.cpp:681
namespace ns_TESFaction_Revert {
// src: PC_PDB_2019 0x1405a5c20

class BGSLoadFormBuffer;


// TESForm::Revert: the base implementation this override chains to.
void TESForm_Revert(TESForm* pThis, BGSLoadFormBuffer* apLoadGameBuffer);

// The -FLT_MAX constant the original reads from the image's constant pool.

// The load buffer a form is reverted from. Only the flag word this function
// reads is modelled.
class BGSLoadFormBuffer
{
public:
    uint64_t unk00; // +0x00
    uint64_t Buffer_pBuffer; // +0x08
    uint64_t Buffer_pScrapHeap; // +0x10
    uint64_t unk18; // +0x18
    uint64_t unk20; // +0x20
    uint64_t unk28; // +0x28
    uint64_t unk30; // +0x30
    uint64_t pForm; // +0x38
    uint32_t iChangeFlags_iFlags; // +0x40
    uint32_t iOldChangeFlags_iFlags; // +0x44, bit 30 and bit 31 are read
};





// An AI timestamp: a float wrapped in a value type.
class AITimeStamp
{
public:
    AITimeStamp() : fTimeStamp(0.0f) {}
    AITimeStamp(float afTime) : fTimeStamp(afTime) {}

    float fTimeStamp; // +0x00
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm
{
public:
    void* pCrimeGoldMap;            // +0x50
    uint64_t data;                  // +0x58
    FACTION_CRIME_DATA CrimeData;   // +0x60
    FACTION_VENDOR_DATA VendorData; // +0xA8
    uint64_t m_rankDataList_m_item;   // +0xE0
    uint64_t m_rankDataList_m_pkNext;    // +0xE8
    int32_t iMajorCrime;            // +0xF0
    int32_t iMinorCrime;            // +0xF4
    AITimeStamp fResistArrestTimeStamp; // +0xF8
    float fPCEnemyFlagTimeStamp;    // +0xFC

    virtual void Revert(BGSLoadFormBuffer* apLoadGameBuffer);
};

void TESFaction::Revert(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm_Revert(this, apLoadGameBuffer);

    if (apLoadGameBuffer->iOldChangeFlags_iFlags & 0x80000000u)
    {
        AITimeStamp fResist(-FLT_MAX);
        fPCEnemyFlagTimeStamp = FLT_MAX;
        iMajorCrime = 0;
        iMinorCrime = 0;
        fResistArrestTimeStamp = fResist;
    }

    bool bResetVendorData = (apLoadGameBuffer->iOldChangeFlags_iFlags >> 30) & 1;
    if (bResetVendorData)
    {
        VendorData.uiLastDayReset = -1;
    }
}
}   // namespace ns_TESFaction_Revert

// @f4 0x1405a5c90  shared/tesforms/character/TESFaction.cpp:703
namespace ns_TESFaction_SetCrimeGoldValue {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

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

// @f4 0x1405a5eb0  shared/tesforms/character/TESFaction.cpp:734
namespace ns_TESFaction_ModCrimeGoldValue {
class TESNPC;
class MemoryManager;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// One entry of the count map (24 bytes): its key, count and chain link.
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int {
    const void* Key;       // 00
    uint32_t Value;        // 08
    char unk0C[0x04];      // 0C
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;      // 10
};

extern void* BSTScatterTableKernel_deadbeef_TESNPC;  // the shared empty-chain sentinel

// A map of keys to counts (0x30 bytes).
struct BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable {
    char unk00[0x0C];          // 00
    uint32_t uiSize;         // 0C
    uint32_t uiFree;        // 10
    uint32_t uiLastFree;        // 14
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;      // 18
    char unk20[0x08];          // 20
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTable;       // 28

    BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable() : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(reinterpret_cast<BSTScatterTableEntry_TESNPC_ptr_unsigned_int*>(&BSTScatterTableKernel_deadbeef_TESNPC)), pTable(NULL) {}
};

// The owner of the count map (made on first use, at +0x50).
struct TESFaction {
    char unk00[0x50];          // 00
    BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable* pCrimeGoldMap;          // 50
    void ModCrimeGoldValue(TESNPC* key, int32_t change);
};

void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);   // hashes a key
void TESFaction_SetCrimeGoldValue(TESFaction* owner, const void* key, uint32_t count);  // sets a key's count

// The entry filed under a key, or NULL.
__forceinline BSTScatterTableEntry_TESNPC_ptr_unsigned_int* A5EB0Find(BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable* map, const void* key)
{
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entries = map->pTable;
    if (entries) {
        BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry = &entries[hash & (map->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != map->pTerminator);
        }
    }
    return found;
}

// src: PDB 1.10.155 (name) (changes a key's count).
// Makes the count map on first use, then sets the key's count to its current count plus the change (never below 0).
void TESFaction::ModCrimeGoldValue(TESNPC* apNPC, int32_t aiValue)
{
    if (!apNPC) {
        return;
    }
    if (!pCrimeGoldMap) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable), 0, false);
        pCrimeGoldMap = memory ? new (memory) BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable : NULL;
    }
    BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable* map = pCrimeGoldMap;
    uint32_t icurrentvalue = 0;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry = A5EB0Find(map, apNPC);
    if (entry) {
        icurrentvalue = entry->Value;
    }
    if (aiValue < 0 && icurrentvalue < static_cast<uint32_t>(-aiValue)) {
        icurrentvalue = 0;
    } else {
        icurrentvalue += aiValue;
    }
    TESFaction_SetCrimeGoldValue(this, apNPC, icurrentvalue);
}
}   // namespace ns_TESFaction_ModCrimeGoldValue

// @f4 0x1405a5fe0  shared/tesforms/character/TESFaction.cpp:755
namespace ns_TESFaction_GetCrimeGoldValue {
// src: RTTI (class key)
class TESNPC;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the actor-base-to-crime-gold hash table.  src: reasoned (key, value, next: 24 bytes)
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int {
    const TESNPC* Key;
    uint32_t Value;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;
};

// A hash table from actor base to crime gold.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable {
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!pTable) {
            return 0;
        }
        BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry = &pTable[hash & (uiSize - 1)];
        if (!entry || !entry->pNext) {
            return 0;
        }
        while (entry && entry->Key != key) {
            entry = entry->pNext;
            if (entry && entry == pTerminator) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;
    uint64_t pad20;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTable;
};

// A faction.  src: RTTI
class TESFaction {
public:
    uint32_t GetCrimeGoldValue(const TESNPC* npc) const;

    uint8_t pad000[0x50];
    BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable* pCrimeGoldMap;  // src: reasoned (the table pointer at +0x50)
};

// The crime gold this faction holds against an actor base, or 0.  src: modding community (Buffout 4 PDB)
uint32_t TESFaction::GetCrimeGoldValue(const TESNPC* apNPC) const
{
    uint32_t result = 0;
    if (apNPC) {
        BSTHashMap_TESNPC_ptr_unsigned_int_BSTDefaultScatterTable* map = pCrimeGoldMap;
        if (map) {
            BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry = map->Find(apNPC);
            if (entry) {
                result = entry->Value;
            }
        }
    }
    return result;
}
}   // namespace ns_TESFaction_GetCrimeGoldValue

// @f4 0x1405a6080  shared/tesforms/character/TESFaction.cpp:566
namespace ns_TESFaction_SetUpResistArrestTimeStamp {
extern float AITimer_fTimer;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;

void ProcessLists_AlertGuardsToPlayerResistingArrest(void* manager, void* object);

struct TESFaction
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
    uint32_t fResistArrestTimeStamp;
    void SetUpResistArrestTimeStamp();
};

void TESFaction::SetUpResistArrestTimeStamp()
{
    float value = AITimer_fTimer;
    uint32_t bits = *(uint32_t*)&value;
    fResistArrestTimeStamp = bits;
    ProcessLists_AlertGuardsToPlayerResistingArrest(BSTSingletonSDMBase_pinstanceS_ProcessLists, this);
    unk68(0x80000000);
}
}   // namespace ns_TESFaction_SetUpResistArrestTimeStamp

// @f4 0x1405a60d0  shared/tesforms/character/TESFaction.cpp:577
namespace ns_TESFaction_RemoveResistArrestTimeStamp {


// Reasoned: resets the value at 0xf8 to the default.
struct TESFaction
{
    void TESFaction_RemoveResistArrestTimeStamp();

    uint8_t             unk00[0xf8];
    AITimeStamp fResistArrestTimeStamp; // 0xf8
};

void TESFaction::TESFaction_RemoveResistArrestTimeStamp()
{
    AITimeStamp v = { -FLT_MAX };
    fResistArrestTimeStamp = v;
}
}   // namespace ns_TESFaction_RemoveResistArrestTimeStamp

// @f4 0x1405a6160  shared/tesforms/character/TESFaction.cpp:831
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

// @f4 0x1405a61c0  shared/tesforms/character/TESFaction.cpp:280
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

// @f4 0x1405a61f0  shared/tesforms/character/TESFaction.cpp:108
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

struct BGSLocalizedString
{
    void BSFixedStringCS_dtor(); // destructor

    uint64_t StringData;
};

struct TESTexture
{
    void TESTexture_dtor(); // destructor

    uint64_t data;
};

// One queued request.
struct RANK_DATA
{
    BGSLocalizedString MaleRankTitle;   // 0x00
    BGSLocalizedString FemaleRankTitle;   // 0x08
    TESTexture    TextureInsignia; // 0x10
};

// A link of the pending list.
struct BSSimpleList_RANK_DATA_ptr
{
    void BSSimpleList_RANK_DATA_RemoveAll(uint64_t unk2, uint64_t unk3); // destructor

    RANK_DATA* m_item; // 0x00
    BSSimpleList_RANK_DATA_ptr*    m_pkNext;    // 0x08
};

struct TESFaction
{
    void TESFaction_ClearRankDataList();

    uint8_t            unk00[0xE0];
    RANK_DATA* m_rankDataList_m_item; // 0xE0
    BSSimpleList_RANK_DATA_ptr*    m_rankDataList_m_pkNext; // 0xE8
};

// Deletes the current request and every pending one.
void TESFaction::TESFaction_ClearRankDataList()
{
    while (m_rankDataList_m_pkNext || m_rankDataList_m_item)
    {
        RANK_DATA* rankData = m_rankDataList_m_item;
        if (rankData)
        {
            rankData->TextureInsignia.TESTexture_dtor();
            rankData->FemaleRankTitle.BSFixedStringCS_dtor();
            rankData->MaleRankTitle.BSFixedStringCS_dtor();
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), rankData, false);
        }
        BSSimpleList_RANK_DATA_ptr* node = m_rankDataList_m_pkNext;
        if (node)
        {
            m_rankDataList_m_pkNext = node->m_pkNext;
            m_rankDataList_m_item = node->m_item;
            node->m_pkNext = NULL;
            node->BSSimpleList_RANK_DATA_RemoveAll(0, 0);
            MemoryManager_Deallocate(&MemoryManager::GetSingleton(), node, false);
        }
        else
        {
            m_rankDataList_m_item = NULL;
        }
    }
}
}   // namespace ns_TESFaction_ClearRankDataList

// @f4 0x1405a6300  shared/tesforms/character/TESFaction.cpp:119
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
    BSSimpleList<RANK_DATA*>* pLastList = 0;
    BSSimpleList<RANK_DATA*>* pList = &m_rankDataList;
    while (pList) {
        if (!pList->m_pkNext && !pList->m_item)
            return;
        if (pList->m_item == apRemove)
            break;
        pLastList = pList;
        pList = pList->m_pkNext;
    }
    if (!pList)
        return;
    if (pLastList) {
        BSSimpleList_RANK_DATA_Remove(pLastList, &apRemove, 0, 0);
        return;
    }
    BSSimpleList<RANK_DATA*>* pNext = pList->m_pkNext;
    if (pNext) {
        pList->m_pkNext = pNext->m_pkNext;
        pList->m_item = pNext->m_item;
        pNext->m_pkNext = 0;
        FreeNode(pNext);
    } else {
        pList->m_item = 0;
    }
}
}   // namespace ns_TESFaction_RemoveRankData

// @f4 0x1405a6430  shared/tesforms/character/TESFaction.cpp:182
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
    int iIndex = 0;
    BSSimpleList<RANK_DATA*>* pLastList = 0;
    for (BSSimpleList<RANK_DATA*>* pList = head; pList; pList = pList->m_pkNext)
    {
        if (!pList->m_pkNext && !pList->m_item)
            break;
        if (iIndex == aiRank)
        {
            AddHeadItem(pList, apData);
            return;
        }
        ++iIndex;
        pLastList = pList;
    }
    if (!pLastList)
    {
        AddHeadItem(head, apData);
        return;
    }
    BSSimpleList_RANK_DATA_AddTail(pLastList, &apData, 0, 0);
}
}   // namespace ns_TESFaction_AddRankDataAtIndex

// @f4 0x1405a65c0  shared/tesforms/character/TESFaction.cpp:811
namespace ns_FactionReactionsFunctor {
namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: modding community (FormType 0x0E = FACT)
enum FormType
{
    FORM_TYPE_FACTION = 0x0E
};


// src: PC_PDB_2019 (FIGHT_REACTION)
enum FIGHT_REACTION
{
    FIGHT_REACTION_NEUTRAL = 0,
    FIGHT_REACTION_ENEMY = 1,
    FIGHT_REACTION_ALLY = 2,
    FIGHT_REACTION_FRIEND = 3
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
        return BSContainer::Continue;
    }
}
}   // namespace ns_FactionReactionsFunctor

// @f4 0x1405a66a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESFaction_lambda_85e97dfd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFaction_lambda_85e97dfd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_85e97dfd_operator_call

// @f4 0x1405a6720  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESFaction_lambda_5650a377_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESFaction_lambda_5650a377_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_TESFaction_lambda_5650a377_operator_call

// @f4 0x1405a67b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFaction_lambda_6ab562b1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESFaction_lambda_6ab562b1_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESFaction_lambda_6ab562b1_operator_call

// @f4 0x1405a67d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFaction_lambda_6ab562b1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESFaction_lambda_6ab562b1_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESFaction_lambda_6ab562b1_helper_func_cdecl

// @f4 0x1405a6820  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFaction_lambda_b10d39e0_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESFaction_lambda_b10d39e0_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_TESFaction_lambda_b10d39e0_operator_call

// @f4 0x1405a6870  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESFaction_lambda_b10d39e0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFaction_lambda_b10d39e0_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESFaction_lambda_b10d39e0_helper_func_cdecl

// @f4 0x1405a68d0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESNPC_TESFaction: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESNPC_TESFaction(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x1405a68f0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_TESNPC_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_TESNPC_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_TESNPC_BSIntToType

// @f4 0x1405a6910  bscore/BSTScatterTable.h:606
// src: PDB 1.10.155 name BSTScatterTableKernel::ConditionalRemoveAt.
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

// description (ours): BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* pentry = &entries[hash & (table->capacity - 1)];
        if (pentry->next) {
            ScatterTableEntry64* pprev = 0;
            do {
                if (pentry->key == *key) {
                    ScatterTableEntry64* pfree = pentry->next;
                    removed = true;
                    if (pfree == table->sentinel) {
                        if (pprev) {
                            pprev->next = table->sentinel;
                        }
                        pentry->next = 0;
                    } else {
                        pentry->next = 0;
                        memcpy_s(pentry, sizeof(ScatterTableEntry64), pfree, sizeof(ScatterTableEntry64));
                        pfree->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    pprev = pentry;
                    pentry = pentry->next;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1405a69e0  shared/formcomponents/TESReactionForm.h:84
namespace ns_TESReactionForm_ForEachReaction_ReactionsFunctor {
struct ListItem;

// The visitor handed each item of the list; returns 1 to go on.
struct ReactionsFunctor
{
	int ReactionsFunctor_operator_call(ListItem* a_item);
};

// A node of a singly linked list whose head node is held inline.
struct BSSimpleList_GROUP_REACTION_ptr
{
	ListItem* m_item;
	BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

// An object holding a list of items after its first field.
struct TESReactionForm
{
	void* m_unk00;
	BSSimpleList_GROUP_REACTION_ptr m_reactionList;

	void TESReactionForm_ForEachReaction_ReactionsFunctor(ReactionsFunctor* a_visitor);
};

// Visits every item of the list in order until the visitor asks to stop.
void TESReactionForm::TESReactionForm_ForEachReaction_ReactionsFunctor(ReactionsFunctor* arFunc)
{
	BSSimpleList_GROUP_REACTION_ptr* plist = &m_reactionList;
	if (plist->m_pkNext == 0 && plist->m_item == 0)
		return;
	do
	{
		if (arFunc->ReactionsFunctor_operator_call(plist->m_item) != BSContainer::Continue)
			return;
		plist = plist->m_pkNext;
	} while (plist);
}
}   // namespace ns_TESReactionForm_ForEachReaction_ReactionsFunctor

// @f4 0x1405a6a30  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESFaction {
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int {
    uint64_t Key;
    uint32_t Value;
    uint32_t pad;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;
};
bool BSTScatterTableKernel_GetAt_TESFaction(BSTScatterTableKernel* t, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* found = 0;
    if (apTable) {
        BSTScatterTableEntry_TESNPC_ptr_unsigned_int* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint64_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFaction

// @f4 0x1405a6ba0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSOutfit_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

bool TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit(uint64_t apData, uint64_t auiID, uint64_t apOwner)
{
    bool bresult;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(apData);
    *reinterpret_cast<uint32_t*>(auiID) = value101;
    if (!(value101 == 0)) {
        if (!(apOwner == 0)) {
            const uint64_t callResult351 = TESForm_GetFile(apOwner, (static_cast<uint32_t>(auiID) | 0xffffffffu));
            TESForm_AddCompileIndex(auiID, callResult351);
            const uint32_t value511 = *reinterpret_cast<const uint32_t*>(auiID);
            const uint64_t callResult531 = TESForm_GetFormByNumericID(value511);
            const uint64_t callResult851 = RTDynamicCast(callResult531, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSOutfit_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(apData) = callResult851;
            bresult = callResult851 != 0;
        } else {
            bresult = static_cast<bool>(1);
        }
    } else {
        bresult = static_cast<bool>(1);
    }
    return bresult;
}
}   // namespace ns_TESForm_InitItemTT_BGSOutfit_TESForm_DefaultFormIDResolver_BGSOutfit

// @f4 0x1405a6c20  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESNPC_uint {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESNPC_uint(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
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

// @f4 0x1405a6ce0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_TESNPC_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_TESNPC_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_TESNPC_ptr_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_TESNPC_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_TESNPC_uint(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor

// @f4 0x1405a6e50  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_TESNPC_uint(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESNPC_uint(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableKernel

// @f4 0x1405a7020  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_TESFaction_14_ctor {
class TESFaction;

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
struct RANK_DATA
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
RANK_DATA* RANK_DATA_ctor(RANK_DATA* self)
{
    BGSLocalizedString_ctor(self);
    BGSLocalizedString_ctor(self->field08);
    TESTexture_ctor(self->field10);
    return self;
}
}   // namespace ns_RANK_DATA_ctor

// @f4 0x1405a70d0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_RANK_DATA_dtor {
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
    list->m_item = 0;
}
}   // namespace ns_BSSimpleList_RANK_DATA_dtor

// @f4 0x1405a71b0  bscore/BSTScatterTable.h:1024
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
        for (uint32_t count = object->size; count-- != 0;) {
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

// @f4 0x1405a72b0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_TESFaction_14_dtor {
class TESFaction;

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


void TESTexture_dtor(void* apThis);
void BSFixedStringCS_dtor(void* apThis);

void RANK_DATA_dtor(RANK_DATA* apThis)
{
	TESTexture_dtor(&apThis->TextureInsignia);
	BSFixedStringCS_dtor(&apThis->FemaleRankTitle);
	BSFixedStringCS_dtor(apThis);
}
}   // namespace ns_RANK_DATA_dtor

// @f4 0x1405a7360  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSOutfit_operator_call {

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSOutfit.
BGSOutfit* TESForm_DefaultFormIDResolver_BGSOutfit_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSOutfit*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSOutfit_operator_call

// @f4 0x1405a73a0  shared/tesforms/character/TESFaction.cpp:773
namespace ns_ReactionsFunctor_operator_call {
struct StateKey;
struct TrackedForm;
struct FormStates;

struct FormDispatch
{
    const void* inheritedSlots[13];
    void (*AddChange)(TrackedForm* form, uint32_t changeFlags);
};

struct TrackedForm
{
    const FormDispatch* dispatch;
    const void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uintptr_t componentState;
    uintptr_t ownerState;
    FormStates* states;
};

struct GROUP_REACTION
{
    TrackedForm* pForm;
    uint32_t iReaction;
    uint32_t iFightReaction;
};

struct FormStateListener
{
    StateKey* rFaction;
};

uint32_t TESReactionForm_GetFactionCombatRelation(FormStates* states, const StateKey* key);
void TESReactionForm_SetFightReaction(FormStates* states, const StateKey* key, uint32_t state);

uint32_t ReactionsFunctor_operator_call(const FormStateListener* listener, const GROUP_REACTION* apReaction)
{
    if (apReaction)
    {
        TrackedForm* pnewFaction = apReaction->pForm;
        if (pnewFaction && pnewFaction->cFormType == 0x0e && apReaction->iFightReaction - 2 <= 1)
        {
            FormStates* states = reinterpret_cast<FormStates*>(&pnewFaction->states);
            const uint32_t eReact = TESReactionForm_GetFactionCombatRelation(states, listener->rFaction);
            if (eReact != 2 && eReact != 3)
            {
                TESReactionForm_SetFightReaction(states, listener->rFaction, 3);
                pnewFaction->dispatch->AddChange(pnewFaction, 4);
            }
        }
    }
    return BSContainer::Continue;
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
    void* m_item;             // +0x00 (unused here; shape-compatible)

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
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int { char pad00[0x10]; BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext; };   // the members used here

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

void* BSTScatterTableEntry_scalar_deleting_dtor_TESNPC_BSTScatterTableDefaultKVStorage(BSTScatterTableEntry_TESNPC_ptr_unsigned_int* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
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

// @f4 0x1405a7710  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_RANK_DATA_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_RANK_DATA_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_RANK_DATA_AddHead

// @f4 0x1405a77b0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_RANK_DATA_AddTail {
struct BSSimpleList_RANK_DATA_ptr;

typedef BSSimpleList_RANK_DATA_ptr* (*NodeFactory)(void* item, void* context);

// A singly linked list whose first node is the list object itself.
struct BSSimpleList_RANK_DATA_ptr
{
    void* m_item;
    BSSimpleList_RANK_DATA_ptr* m_pkNext;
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

inline BSSimpleList_RANK_DATA_ptr* ConstructNode(void* memory, void* item)
{
    BSSimpleList_RANK_DATA_ptr* node = static_cast<BSSimpleList_RANK_DATA_ptr*>(memory);
    node->m_pkNext = 0;
    node->m_item = item;
    return node;
}

// Appends the item to the end of the list; an empty first node is filled instead of linking a new one.
void BSSimpleList_RANK_DATA_AddTail(BSSimpleList_RANK_DATA_ptr* list, void** item, NodeFactory apAllocateFn, void* apArg)
{
    if (!*item)
    {
        return;
    }
    BSSimpleList_RANK_DATA_ptr* pkCur = list;
    while (pkCur->m_pkNext)
    {
        pkCur = pkCur->m_pkNext;
    }
    if (pkCur->m_item)
    {
        if (apAllocateFn)
        {
            pkCur->m_pkNext = apAllocateFn(*item, apArg);
        }
        else
        {
            void* memory = AllocateNode(sizeof(BSSimpleList_RANK_DATA_ptr));
            pkCur->m_pkNext = memory ? ConstructNode(memory, *item) : 0;
        }
    }
    else
    {
        pkCur->m_item = *item;
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_AddTail

// @f4 0x1405a7880  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESNPC_BSTScatterTableDefaultKVStorage

// @f4 0x1405a78f0  shared/formcomponents/TESForm.h:210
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

// @f4 0x1405a7940  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESNPC_uint

// @f4 0x1405a79a0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_TESFaction_2 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline BSTScatterTableEntry_TESNPC_ptr_unsigned_int* SlotFor(const BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* entries, uint32_t hash)
{
    return &entries[hash & (table->uiSize - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
BSTScatterTableEntry_TESNPC_ptr_unsigned_int* BSTScatterTableKernel_GetAt_TESFaction_2(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* apTable, uint32_t aHashValue, const uint64_t* aKey)
{
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* presult = NULL;
    if (apTable) {
        BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pentry = SlotFor(table, apTable, aHashValue);
        if (pentry && pentry->pNext) {
            do {
                if (pentry->Key == *aKey) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != table->pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESFaction_2

// @f4 0x1405a7a00  bscore/BSTScatterTable.h:1133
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

// @f4 0x1405a7aa0  shared/formcomponents/TESForm.h:219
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

// @f4 0x1405a7ab0  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_TESFaction_14_GetFormName {
struct ConcreteFormFactory_TESFaction_14 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteFormFactory_TESFaction_14_GetFormName(ConcreteFormFactory_TESFaction_14* self) {
    return self->pName;
}
}   // namespace ns_ConcreteFormFactory_TESFaction_14_GetFormName

// @f4 0x1405a7ac0  bscore/BSSimpleList.inl:80
// Returns the object itself.
void* BSSimpleList_RANK_DATA_GetItem(void* self) { return self; }

// @f4 0x1405a7ad0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_uint {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct BSTScatterTableEntry_TESNPC_ptr_unsigned_int {
    uint64_t Key;          // 00
    uint64_t value;        // 08
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pNext;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct BSTScatterTableKernel {
    uint32_t pad00;            // 00
    uint32_t uiSize;         // 04  power of two
    uint32_t uiFree;        // 08
    uint32_t uiLastFree;        // 0C  where the search for a free slot resumes
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pTerminator;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
BSTScatterTableEntry_TESNPC_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(BSTScatterTableKernel* table, BSTScatterTableEntry_TESNPC_ptr_unsigned_int* apTable)
{
    BSTScatterTableEntry_TESNPC_ptr_unsigned_int* presult = NULL;
    const uint32_t freeCount = table->uiFree;
    if (freeCount) {
        const uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_TESNPC_ptr_unsigned_int* pentry = &apTable[table->uiLastFree];
            if (!pentry->pNext) {
                presult = pentry;
            }
        } while (!presult);
        table->uiFree = freeCount - 1;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESNPC_uint

// @f4 0x1405a7b40  shared/formcomponents/TESForm.h:235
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

// @f4 0x1405a7b50  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName {
struct ConcreteObjectFormFactory_TESFaction_14_53_5 {
    uint64_t unk00;
    void* pName;
};

void* ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName(ConcreteObjectFormFactory_TESFaction_14_53_5* self) {
    return self->pName;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFaction_14_53_5_GetObjectName

// @f4 0x1405a7b60  shared/formcomponents/TESForm.h:234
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

// @f4 0x1405a7b70  shared/tesforms/character/TESFaction.h:565
struct Obj { char m_pad[1]; };
Obj* TESFaction_GetRankDataList(Obj* self) { return (Obj*)(self + 0xe0); }

// @f4 0x1405a7b80  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_TESNPC_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_TESNPC_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESNPC_Hash

// @f4 0x1405a7c30  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESNPC_uint {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_TESNPC_uint()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESNPC_uint

// @f4 0x1405a7c40  shared/tesforms/character/TESFaction.h:321
namespace ns_TESFaction_QCrimeGoldUseDefaults {
struct TESFaction
{
    uint32_t TESFaction_QCrimeGoldUseDefaults() const;

    uint8_t unk00[0x58];
    uint32_t unkBits : 12; // 0x58
    uint32_t flag : 1;    // bit 12
};

// Returns flag bit 12.
uint32_t TESFaction::TESFaction_QCrimeGoldUseDefaults() const
{
    return flag;
}
}   // namespace ns_TESFaction_QCrimeGoldUseDefaults

// @f4 0x1405a7c50  shared/tesforms/character/TESFaction.h:403
namespace ns_TESFaction_QCrimeGroup {
class BGSListForm;
struct TESFaction {
    uint8_t pad0[0x80];
    BGSListForm* CrimeData_pCrimeGroup;
    BGSListForm* QCrimeGroup();
};

BGSListForm* TESFaction::QCrimeGroup()
{
    return CrimeData_pCrimeGroup;
}
}   // namespace ns_TESFaction_QCrimeGroup

// @f4 0x1405a7c60  shared/tesforms/character/TESFaction.h:286
namespace ns_TESFaction_QIgnoreAssault {
struct TESFaction
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 strFullName;
    unsigned __int64 unk30;
    unsigned __int64 m_reactionList_m_item;
    unsigned __int64 m_reactionList_m_pkNext;
    unsigned __int64 unk48;
    unsigned __int64 pCrimeGoldMap;
    unsigned int data;
    unsigned char QIgnoreAssault() const;
};
unsigned char TESFaction::QIgnoreAssault() const
{
    unsigned char bits = static_cast<unsigned char>(data >> 8);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreAssault

// @f4 0x1405a7c70  shared/tesforms/character/TESFaction.h:279
namespace ns_TESFaction_QIgnoreMurder {
struct TESFaction
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 strFullName;
    unsigned __int64 unk30;
    unsigned __int64 m_reactionList_m_item;
    unsigned __int64 m_reactionList_m_pkNext;
    unsigned __int64 unk48;
    unsigned __int64 pCrimeGoldMap;
    unsigned int data;
    unsigned char QIgnoreMurder() const;
};
unsigned char TESFaction::QIgnoreMurder() const
{
    unsigned char bits = static_cast<unsigned char>(data >> 7);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreMurder

// @f4 0x1405a7c80  shared/tesforms/character/TESFaction.h:307
namespace ns_TESFaction_QIgnorePickpocket {
struct TESFaction
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 strFullName;
    unsigned __int64 unk30;
    unsigned __int64 m_reactionList_m_item;
    unsigned __int64 m_reactionList_m_pkNext;
    unsigned __int64 unk48;
    unsigned __int64 pCrimeGoldMap;
    unsigned int data;
    unsigned char QIgnorePickpocket() const;
};
unsigned char TESFaction::QIgnorePickpocket() const
{
    unsigned char bits = static_cast<unsigned char>(data >> 13);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnorePickpocket

// @f4 0x1405a7c90  shared/tesforms/character/TESFaction.h:293
struct FlagsHolder {
    void* unk00;
    void* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* strFullName;
    void* unk30;
    void* m_reactionList_m_item;
    void* m_reactionList_m_pkNext;
    void* unk48;
    void* pCrimeGoldMap;
    uint32_t data;
};

bool TESFaction_QIgnoreStealing(const FlagsHolder* self)
{
    if ((self->data >> 9) & 1) return true;
    return false;
}

// @f4 0x1405a7ca0  shared/tesforms/character/TESFaction.h:300
namespace ns_TESFaction_QIgnoreTrespass {
struct TESFaction
{
    unsigned __int64 unk00;
    unsigned __int64 SourceFiles;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 strFullName;
    unsigned __int64 unk30;
    unsigned __int64 m_reactionList_m_item;
    unsigned __int64 m_reactionList_m_pkNext;
    unsigned __int64 unk48;
    unsigned __int64 pCrimeGoldMap;
    unsigned int data;
    unsigned char QIgnoreTrespass() const;
};
unsigned char TESFaction::QIgnoreTrespass() const
{
    unsigned char bits = static_cast<unsigned char>(data >> 10);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESFaction_QIgnoreTrespass

// @f4 0x1405a7cb0  bscore/BSTScatterTable.h:1615
// Returns the object itself.
void* BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QKey(void* self) { return self; }

// @f4 0x1405a7cc0  bscore/BSTScatterTable.h:77
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESNPC(void* self) { return self; }

// @f4 0x1405a7cd0  bscore/bsthashmap.h:309
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_TESNPC(const int* bounds)
{
    return bounds[3] - bounds[4];
}

// @f4 0x1405a7ce0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_TESNPC {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_TESNPC(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_TESNPC

// @f4 0x1405a7cf0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESNPC {
extern void* BSTScatterTableKernel_deadbeef_TESNPC;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714fe0.
void* BSTScatterTableKernel_QTerminatorAddr_TESNPC()
{
    return &BSTScatterTableKernel_deadbeef_TESNPC;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESNPC

// @f4 0x1405a7d00  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESNPC_unsigned_int_QValue

// @f4 0x1405a7d10  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_TESNPC {
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableEntry_QValue_TESNPC(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESNPC

// @f4 0x1405a7d20  bscore/BSTScatterTable.h:916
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
        Entry* pNext;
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
    Entry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(Entry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->pNext = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        Entry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESNPC_uint

// @f4 0x1405a7e30  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_RANK_DATA_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_RANK_DATA_ptr
{
    void* m_item;
    BSSimpleList_RANK_DATA_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_RANK_DATA_ptr* node, void* context);

void BSSimpleList_RANK_DATA_RemoveAll(BSSimpleList_RANK_DATA_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_RANK_DATA_Remove(BSSimpleList_RANK_DATA_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_RANK_DATA_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_RANK_DATA_ptr* prev = list;
    BSSimpleList_RANK_DATA_ptr* pkFirst = list;
    do {
        if (pkFirst->m_item == value)
            break;
        prev = pkFirst;
        pkFirst = pkFirst->m_pkNext;
    } while (pkFirst);
    if (!pkFirst)
        return;
    if (pkFirst == list) {
        if (second) {
            list->m_pkNext = second->m_pkNext;
            list->m_item = second->m_item;
            second->m_pkNext = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_RANK_DATA_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->m_item = 0;
        }
    } else {
        prev->m_pkNext = pkFirst->m_pkNext;
        pkFirst->m_pkNext = 0;
        if (apDeallocateFn)
            apDeallocateFn(pkFirst, apArg);
        else
        {
            BSSimpleList_RANK_DATA_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_Remove

// @f4 0x1405a7f60  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESNPC_uint {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESNPC_uint(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESNPC_uint

// @f4 0x1405a7fb0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESNPC_BSTScatterTableDefaultKVStorage

// @f4 0x1405a7fd0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_RANK_DATA_RemoveAll {
struct BSSimpleList_RANK_DATA_ptr { RANK_DATA* m_item; BSSimpleList_RANK_DATA_ptr* m_pkNext; };   // the members used here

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

void BSSimpleList_RANK_DATA_RemoveAll(BSSimpleList_RANK_DATA_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self->m_pkNext != nullptr) {
        void* pkSave;
        do {
            BSSimpleList_RANK_DATA_ptr* node = self->m_pkNext;
            pkSave = node->m_pkNext;
            node->m_pkNext = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self->m_pkNext, apArg);
            } else {
                void* p = self->m_pkNext;
                if (p != nullptr) {
                    BSSimpleList_RANK_DATA_RemoveAll(reinterpret_cast<BSSimpleList_RANK_DATA_ptr*>(static_cast<void**>(p)), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self->m_pkNext = reinterpret_cast<BSSimpleList_RANK_DATA_ptr*>(pkSave);
        } while (pkSave != nullptr);
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_RANK_DATA_RemoveAll

// @f4 0x1405a80a0  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_RANK_DATA_RemoveHead {
struct BSSimpleList_RANK_DATA_ptr
{
    void* m_item;
    BSSimpleList_RANK_DATA_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_RANK_DATA_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_RANK_DATA_ptr* node, void* context);

void BSSimpleList_RANK_DATA_RemoveAll(BSSimpleList_RANK_DATA_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_RANK_DATA_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_RANK_DATA_ptr* pkNext = list->m_pkNext;
    if (pkNext != NULL)
    {
        list->m_pkNext = pkNext->m_pkNext;
        list->m_item = pkNext->m_item;
        pkNext->m_pkNext = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(pkNext, apArg);
        }
        else
        {
            BSSimpleList_RANK_DATA_RemoveAll(pkNext, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, 0);
        }
    }
    else
    {
        list->m_item = NULL;
    }
}
}   // namespace ns_BSSimpleList_RANK_DATA_RemoveHead

// @f4 0x1405a8130  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_uint {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_uint64(uint32_t* crcOut, uint64_t key, uint32_t init);

// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(void* table, void* pTable, uint32_t crc,
                           const void* key, AlwaysMatchFunctor* functor);

// BSTScatterTableBase template instantiation for TESNPC const*, unsigned int
// pTable at offset 0x20 (from disassembly: mov rdx, [rdi + 0x20]) // src: PDB 1.10.155
struct BSTScatterTableBase {
    char pad0[0x20];
    void* pTable;
};

// BSTScatterTableBase<...>::RemoveImpl  // src: PDB 1.10.155
bool BSTScatterTableBase_RemoveImpl_TESNPC_uint(BSTScatterTableBase* self, const void* aKey)
{
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_uint64(&aiCRC, *(const uint64_t*)aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_TESNPC_ptr_unsigned_int_ConditionalRemoveAt_AlwaysMatchFunctor(self, self->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESNPC_uint

// @f4 0x1405a8190  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_uint(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_TESNPC_uint(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_BSTScatterTableHeapAllocator

// @f4 0x1405a82e0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESNPC_uint(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESNPC_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_TESNPC_uint(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESNPC_uint_BSTScatterTableHeapAllocator

// @f4 0x1429d5a30  bscore/bscoremath.h:47
extern float DEG_1_TESFaction;
extern float DEG_15_TESFaction;

void init_DEG_15_TESFaction()
{
	DEG_15_TESFaction = 15.0f * DEG_1_TESFaction;
}

// @f4 0x1429d5a50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESFaction {
extern float DEG_TO_RAD_TESFaction;
extern float DEG_1_TESFaction;

void init_DEG_1_TESFaction()
{
    DEG_1_TESFaction = DEG_TO_RAD_TESFaction;
}
}   // namespace ns_init_DEG_1_TESFaction

// @f4 0x1429d5a70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESFaction[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESFaction()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESFaction, 0);
}

// @f4 0x1429d5a80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFaction {
extern float fHk2BSScaleSC_TESFaction;
extern float fBS2HkScaleSC_TESFaction;

float init_bhkConvert_fBS2HkScaleSC_TESFaction()
{
    fBS2HkScaleSC_TESFaction = 1.0f / fHk2BSScaleSC_TESFaction;
    return 1.0f / fHk2BSScaleSC_TESFaction;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFaction

// @f4 0x1429d5aa0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction {
extern float DEG_15_TESFaction;
extern float fMaxAngleToConsiderForwardC_TESFaction;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction()
{
    fMaxAngleToConsiderForwardC_TESFaction = DEG_15_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFaction

// @f4 0x1429d5ac0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESFaction {
extern float DEG_1_TESFaction;
extern float fSmallAngleS_TESFaction;

void init_Movement_Constants_fSmallAngleS_TESFaction()
{
    fSmallAngleS_TESFaction = DEG_1_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESFaction

// @f4 0x1429d5ae0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFaction {
extern float DEG_1_TESFaction;
extern float fSmallAngleSpeedS_TESFaction;

void init_Movement_Constants_fSmallAngleSpeedS_TESFaction()
{
    fSmallAngleSpeedS_TESFaction = DEG_1_TESFaction;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFaction

// @f4 0x1429d5b60  shared/tesforms/character/TESFaction.cpp:44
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

// @f4 0x1429d5b90  bshavok/bhkconvert.h:61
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

// @f4 0x1429d5bc0  bshavok/bhkconvert.h:55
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
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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
