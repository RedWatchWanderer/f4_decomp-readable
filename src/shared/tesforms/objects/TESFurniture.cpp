// Functions of shared/tesforms/objects/TESFurniture in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140314140
namespace ns_TESFurniture_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESFurniture_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESFurniture_lambda_3763db3e_ctor

// @f4 0x140314160
namespace ns_TESFurniture_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESFurniture_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESFurniture_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESFurniture_lambda_3763db3e_operator_call

// @f4 0x1403141a0
namespace ns_TESFurniture_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESFurniture_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESFurniture_lambda_3917b636_ctor

// @f4 0x1403141b0
namespace ns_TESFurniture_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFurniture_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFurniture_lambda_3917b636_operator_call

// @f4 0x140314200
namespace ns_TESFurniture_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFurniture_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESFurniture_lambda_4b841932_operator_call

// @f4 0x1403143b0
namespace ns_TESFurniture_dtor {
extern void* TESFurniture_vftable_TESBoundAnimObject[];
extern void* TESFurniture_vftable_TESFullName[];
extern void* TESFurniture_vftable_BGSModelMaterialSwap[];
extern void* TESFurniture_vftable_BGSDestructibleObjectForm[];
extern void* TESFurniture_vftable_BGSOpenCloseForm[];
extern void* TESFurniture_vftable_BaseFormComponent[];
extern void* TESFurniture_vftable_IKeywordFormBase[];
extern void* TESFurniture_vftable_BGSPropertySheet[];
extern void* TESFurniture_vftable_BGSForcedLocRefType[];
extern void* TESFurniture_vftable_BGSNativeTerminalForm[];

void TESObjectACTI_ClearData(void* object);
void TESFurniture_ClearContainer(void* object);
void BSTArrayHeapAllocator_Deallocate(void* array);
void BSTArrayBase_dtor(void* arraySize);
void BSTArrayHeapAllocator_dtor(void* array);
void BGSAttachParentArray_dtor(void* object);
void TESObjectACTI_dtor(void* object);

struct LocalBSTArray {
    void* data;
    uint8_t pad08[8];
    uint32_t size;
};
struct Furniture {
    void* vtable00;
    uint8_t pad08[0x60];
    void* vtable68;
    uint8_t pad70[8];
    void* vtable78;
    uint8_t pad80[0x38];
    void* vtableB8;
    uint8_t padC0[8];
    void* vtableC8;
    void* vtableD0;
    void* vtableD8;
    uint8_t padE0[0x10];
    void* vtableF0;
    uint8_t padF8[8];
    void* vtable100;
    uint8_t pad108[8];
    void* vtable110;
    uint8_t pad118[0x30];
    LocalBSTArray array148;
    uint8_t unk160[0x28];
    LocalBSTArray array188;
};

void TESFurniture_dtor(Furniture* object)  // src: PC_PDB_2019 0x1403143b0
{
    object->vtable00 = TESFurniture_vftable_TESBoundAnimObject;
    object->vtable68 = TESFurniture_vftable_TESFullName;
    object->vtable78 = TESFurniture_vftable_BGSModelMaterialSwap;
    object->vtableB8 = TESFurniture_vftable_BGSDestructibleObjectForm;
    object->vtableC8 = TESFurniture_vftable_BGSOpenCloseForm;
    object->vtableD0 = TESFurniture_vftable_BaseFormComponent;
    object->vtableD8 = TESFurniture_vftable_IKeywordFormBase;
    object->vtableF0 = TESFurniture_vftable_BGSPropertySheet;
    object->vtable100 = TESFurniture_vftable_BGSForcedLocRefType;
    object->vtable110 = TESFurniture_vftable_BGSNativeTerminalForm;

    TESObjectACTI_ClearData(object);
    LocalBSTArray* first = &object->array148;
    LocalBSTArray* second = &object->array188;
    if (first->data != 0) { BSTArrayHeapAllocator_Deallocate(first); first->size = 0; }
    TESFurniture_ClearContainer(object);
    if (second->data != 0) { BSTArrayHeapAllocator_Deallocate(second); second->size = 0; }
    BSTArrayBase_dtor(&object->array188.size);
    BSTArrayHeapAllocator_dtor(&object->array188);
    BGSAttachParentArray_dtor(&object->unk160);
    if (first->data != 0) { BSTArrayHeapAllocator_Deallocate(first); first->size = 0; }
    BSTArrayBase_dtor(&first->size);
    BSTArrayHeapAllocator_dtor(first);
    TESObjectACTI_dtor(object);
}
}   // namespace ns_TESFurniture_dtor

// @f4 0x140314500
namespace ns_TESFurniture_InitializeData {
// addr: 0x140314500
// src: RTTI (TESFurniture, virtual slot 7)

void TESObjectACTI_InitializeData(void* object);

struct EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory = true) {
        if (data) {
            if (freeMemory) {
                Deallocate();
            }
            size = 0;
        }
    }
};

struct LocalTESFurniture {
    void TESFurniture_InitializeData();

    uint8_t pad000[0x17c];
    uint32_t unk17c;
    uint64_t unk180;
    EntryPointDataArray entryPointDataArray;
};

void LocalTESFurniture::TESFurniture_InitializeData() {
    unk17c = 0;
    unk180 = 0;
    entryPointDataArray.Clear();
    TESObjectACTI_InitializeData(this);
}
}   // namespace ns_TESFurniture_InitializeData

// @f4 0x140314560
namespace ns_TESFurniture_ClearData {
// A furniture marker entry.
struct MarkerEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// An array of marker entries, laid out as the engine's dynamic array.
struct MarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    // Destroys the elements and frees the storage.
    void clear()
    {
        if (data) {
            MarkerEntry* entries = static_cast<MarkerEntry*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                entries[i].~MarkerEntry();
            }
            Deallocate();
            size = 0;
        }
    }
};

// A piece of furniture.  src: RTTI (the class owning this virtual function)
class TESFurniture {
public:
    void ClearData();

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
    MarkerArray markers;
};

void TESObjectACTI_ClearData(TESFurniture* furniture);
void TESFurniture_ClearContainer(TESFurniture* furniture);

// Releases what the form loaded: the base class's data, the marker array, then the remaining component data.
// src: modding community (TESForm virtual function 8, ClearData)
void TESFurniture::ClearData()
{
    TESObjectACTI_ClearData(this);
    markers.clear();
    TESFurniture_ClearContainer(this);
}
}   // namespace ns_TESFurniture_ClearData

// @f4 0x1403145b0
namespace ns_TESFurniture_Load {
class TESFile;

uint32_t TESFile_GetTESChunk(TESFile* file);   // current chunk type, 0 at the end
bool TESFile_NextChunk(TESFile* file);       // advance to the next chunk
void BGSNavmeshableObject_LoadEmbeddedNavmesh(void* component, TESFile* file);

// src: RTTI (class TESFurniture; this is its vtable slot 9, the form's record loader)
class TESFurniture {
public:
    bool Load(TESFile* file);
};

void TESForm_LoadForm(TESFurniture* form);
void TESForm_SetInitialized(TESFurniture* form, bool flag);
void TESFurniture_LoadFurnitureData(TESFurniture* form, TESFile* file);

// src: reasoned name (reads every subrecord of the furniture record)
bool TESFurniture::Load(TESFile* file)
{
    TESForm_LoadForm(this);
    TESForm_SetInitialized(this, false);
    while (TESFile_GetTESChunk(file)) {
        TESFurniture_LoadFurnitureData(this, file);
        BGSNavmeshableObject_LoadEmbeddedNavmesh(reinterpret_cast<char*>(this) + 0x120, file);
        if (!TESFile_NextChunk(file))
            break;
    }
    return true;
}
}   // namespace ns_TESFurniture_Load

// @f4 0x140314fe0
namespace ns_TESFurniture_InitItemImpl {
// src: PC_PDB_2019 0x140314fe0

class BGSKeyword;
class TESFile;
class TESFurniture;
class BSFurnitureMarker;

extern "C" BGSKeyword* PowerArmor_GetFurnitureKeyword();
extern "C" void BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ForEach_lambda_cfdfa0f9(unsigned int* markers, void* visitor);

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class BGSDefaultObjectManager
{
public:
    unsigned char mManager[0x708];   // 0x000
    BGSKeyword*   pDefaultKeyword;   // 0x708
};

class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();                                            // 0x00
    virtual bool HasKeyword(BGSKeyword* keyword, bool checkParents);      // 0x08
};

class TESForm
{
public:
    virtual void Initialize();       // 0x00
    TESFile* GetFile(int changeFlags);
    static void AddCompileIndex(unsigned int& formID, TESFile* file);
    static TESForm* GetFormByNumericID(unsigned int formID);
    void SetInitialized(bool initialized);

    unsigned char  mForm[0x8];       // 0x008
    unsigned int   formFlags;        // 0x010, bit 3: initialized
    unsigned char  mForm2[0xc4];     // 0x014
    BGSKeywordForm keywordForm;      // 0x0d8
};

class TESObjectACTI : public TESForm
{
public:
    void InitActivatorData();

    unsigned char mActivator[0x68];  // 0x0e0
};

class TESFurniture : public TESObjectACTI
{
public:
    virtual void InitItemImpl();

    unsigned int mEntryPointData[6]; // 0x148 EntryPointDataArray
    unsigned int mAttachParents[6];  // 0x160 AttachParents
    unsigned int workbenchData;      // 0x178 WBData
    unsigned int iFurnFlags;         // 0x17c
    union
    {
        TESForm*     pAssociatedForm;    // 0x180
        unsigned int uiAssociatedFormID; // 0x180
    };
    unsigned int mMarkers[6];        // 0x188 MarkersArray
};

struct MarkerInit
{
    TESFurniture* furniture;
    unsigned int* formID;

    void operator()(BSFurnitureMarker& marker);
};

void TESFurniture::InitItemImpl()
{
    bool bInitialized = (formFlags >> 3) & 1;
    if (bInitialized)
        return;

    InitActivatorData();

    unsigned int uitempint = uiAssociatedFormID;
    if (uitempint)
    {
        TESFile* file = GetFile(-1);
        AddCompileIndex(uitempint, file);
        pAssociatedForm = GetFormByNumericID(uitempint);
    }

    MarkerInit visitor = { this, &uitempint };
    BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ForEach_lambda_cfdfa0f9(&mMarkers[0], &visitor);

    BGSKeyword* keyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pDefaultKeyword;
    if (keywordForm.HasKeyword(keyword, false))
        iFurnFlags |= 0x20000000;
    else
        iFurnFlags &= 0xdfffffff;

    SetInitialized(true);

    bool bWantsPipboyLight = (iFurnFlags >> 28) & 1;
    if (bWantsPipboyLight)
        return;

    if (keywordForm.HasKeyword(PowerArmor_GetFurnitureKeyword(), false))
        iFurnFlags |= 0x10000000;
}
}   // namespace ns_TESFurniture_InitItemImpl

// @f4 0x1403150f0
namespace ns_TESFurniture_CanSitOn {
// src: RTTI
class TESFurniture {
public:
    bool CanSitOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x40000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSitOn()
{
    return (flags & 0x40000000) > 0;
}
}   // namespace ns_TESFurniture_CanSitOn

// @f4 0x140315110
namespace ns_TESFurniture_CanSleepOn {
// src: RTTI
class TESFurniture {
public:
    bool CanSleepOn();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x80000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::CanSleepOn()
{
    return (flags & 0x80000000) > 0;
}
}   // namespace ns_TESFurniture_CanSleepOn

// @f4 0x140315130
namespace ns_TESFurniture_QMustExitToTalk {
// src: RTTI
class TESFurniture {
public:
    bool QMustExitToTalk();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x8000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::QMustExitToTalk()
{
    return (flags & 0x8000000) > 0;
}
}   // namespace ns_TESFurniture_QMustExitToTalk

// @f4 0x140315150
namespace ns_TESFurniture_IsSpecial {
// src: RTTI
class TESFurniture {
public:
    bool IsSpecial();

    uint8_t pad00[0x17C];
    uint32_t flags;
};

// Whether flag 0x20000000 is set.  src: modding community (Buffout 4 PDB)
bool TESFurniture::IsSpecial()
{
    return (flags & 0x20000000) > 0;
}
}   // namespace ns_TESFurniture_IsSpecial

// @f4 0x140315170
namespace ns_TESFurniture_GetMarkerEnabled {
struct Object {
    uint8_t unk000[0x17c];
    uint32_t mask;
};

// True when bit 'index' (0..21) of the mask is set.
bool TESFurniture_GetMarkerEnabled(Object* object, uint32_t index)
{
    bool result = false;
    if (index < 22) {
        if (object->mask & (1 << index))
            result = true;
    }
    return result;
}
}   // namespace ns_TESFurniture_GetMarkerEnabled

// @f4 0x1403151a0
namespace ns_TESFurniture_SetMarkerEnabled {
// src: reasoned — updates one of the object's 22 category bits.
void SetObjectCategoryBit(void *object, uint32_t category, bool enabled) {
  if (category < 22) {
    uint32_t mask = 1u << category;
    uint32_t *flags =
        reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(object) + 0x17C);
    if (enabled)
      *flags |= mask;
    else
      *flags &= ~mask;
  }
}
}   // namespace ns_TESFurniture_SetMarkerEnabled

// @f4 0x1403151d0
namespace ns_TESFurniture_SetDropStaticAvoidNode {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask10000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x10000000;
    } else {
        fields[95] &= ~0x10000000;
    }
}
}   // namespace ns_TESFurniture_SetDropStaticAvoidNode

// @f4 0x1403151f0
namespace ns_TESFurniture_IsWorkbench {
class BGSKeyword;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const void* apInstanceData) const;
};

class RefBase
{
public:
    virtual ~RefBase();
    char pad8[0x48];
};

class TESObjectREFR : public RefBase, public IKeywordFormBase
{
};

class FurnitureBase
{
public:
    virtual ~FurnitureBase();
    char pad8[0xd0];
};

class BGSKeywordForm : public IKeywordFormBase
{
public:
    char pad8[0xa0 - 8];
};

extern BGSKeyword* IgnoreWorkbenchData_DO_pForm;

class TESFurniture : public FurnitureBase, public BGSKeywordForm
{
public:
    bool IsWorkbench(TESObjectREFR* apRef) const;

    bool bWorkbench;
};

// src: PC_PDB_2019 0x1403151f0
bool TESFurniture::IsWorkbench(TESObjectREFR* apRef) const
{
    return bWorkbench && ((apRef && !static_cast<const IKeywordFormBase*>(apRef)->HasKeyword(IgnoreWorkbenchData_DO_pForm, 0))
        || !static_cast<const IKeywordFormBase*>(this)->HasKeyword(IgnoreWorkbenchData_DO_pForm, 0));
}
}   // namespace ns_TESFurniture_IsWorkbench

// @f4 0x140315260
namespace ns_TESFurniture_GetContainer {
// src: RTTI (class key)
class TESObjectCONT;

// src: RTTI (class key)
class TESFurniture;

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the furniture to its container hash table.  src: reasoned (key, value, next: 24 bytes)
struct FurnitureContainerEntry {
    const TESFurniture* key;
    TESObjectCONT* value;
    FurnitureContainerEntry* next;
};

// A hash table from furniture to its container.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct FurnitureContainerMap {
    FurnitureContainerEntry* Find(const TESFurniture* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        FurnitureContainerEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    FurnitureContainerEntry* sentinel;
    uint64_t pad20;
    FurnitureContainerEntry* entries;
};

// The furniture to its container table.  src: reasoned (read by the getter below)
extern FurnitureContainerMap AllFurnitureContainersMap;

// src: RTTI
class TESFurniture {
public:
    TESObjectCONT* GetContainer() const;
};

// The container of this furniture, or none.  src: modding community (Buffout 4 PDB)
TESObjectCONT* TESFurniture::GetContainer() const
{
    TESObjectCONT* result = 0;
    FurnitureContainerEntry* entry = AllFurnitureContainersMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace ns_TESFurniture_GetContainer

// @f4 0x1403152e0
namespace ns_TESFurniture_IsFirstOnly {
extern void *BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
// src: reasoned — dispatches the embedded interface to a registry-selected
// observer.
bool DispatchToRegistryObserver(void *object) {
  void *registry = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  void *observer =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(registry) + 0x710);
  void *component = static_cast<uint8_t *>(object) + 0x50;
  typedef bool (*Dispatch)(void *, void *, uint32_t);
  Dispatch *methods = *static_cast<Dispatch **>(component);
  return methods[1](component, observer, 0);
}
}   // namespace ns_TESFurniture_IsFirstOnly

// @f4 0x140315310
namespace ns_TESFurniture_IsThirdOnly {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* KeywordFurnitureThirdPersonOnlyDO_SC_pForm;

bool TESFurniture_IsThirdOnly(Object* object)
{
    GlobalData* value = KeywordFurnitureThirdPersonOnlyDO_SC_pForm;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace ns_TESFurniture_IsThirdOnly

// @f4 0x140315340
namespace ns_TESFurniture_ShouldPlayerPathTo {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* KeywordPlayerShouldPathToFurnitureDO_SC_pForm;

bool TESFurniture_ShouldPlayerPathTo(Object* object)
{
    GlobalData* value = KeywordPlayerShouldPathToFurnitureDO_SC_pForm;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace ns_TESFurniture_ShouldPlayerPathTo

// @f4 0x140315370
namespace ns_TESFurniture_CanUseForCombat {
struct GlobalData
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct SubObject
{
    virtual void unknown000();
    virtual bool unknown008(GlobalData* value, int flags);
};

struct Object
{
    uint8_t unknown000[0x50];
    SubObject unknown050;
};

extern GlobalData* KeywordCanUseThisFurnitureForCombatDO_SC_pForm;

bool TESFurniture_CanUseForCombat(Object* object)
{
    GlobalData* value = KeywordCanUseThisFurnitureForCombatDO_SC_pForm;
    if (value == NULL || value->unknown01a != 4)
        value = NULL;
    return object->unknown050.unknown008(value, 0);
}
}   // namespace ns_TESFurniture_CanUseForCombat

// @f4 0x1403153a0
namespace ns_TESFurniture_GetIgnoreWorkbenchDataKeyword {
extern void* IgnoreWorkbenchData_DO_pForm;

void* TESFurniture_GetIgnoreWorkbenchDataKeyword()
{
    return IgnoreWorkbenchData_DO_pForm;
}
}   // namespace ns_TESFurniture_GetIgnoreWorkbenchDataKeyword

// @f4 0x1403153b0
namespace ns_TESFurniture_GetMarker {
struct TargetStruct
{
    uint8_t unk00[0x188];
    uintptr_t arrayBase;
    uint8_t unk190[0x8];
    uint32_t size;
};

extern "C" uintptr_t TESFurniture_GetMarker(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        return self->arrayBase + ((uintptr_t)index << 5);
    }

    return 0;
}
}   // namespace ns_TESFurniture_GetMarker

// @f4 0x1403153d0
namespace ns_TESFurniture_VerifyMarkers {
// Does nothing (an empty override or callback).
void TESFurniture_VerifyMarkers()
{
}
}   // namespace ns_TESFurniture_VerifyMarkers

// @f4 0x1403153e0
namespace ns_TESFurniture_Clone3D {
void TESBoundObject_Clone3D_TESObject();

void TESFurniture_Clone3D(void)
{
    TESBoundObject_Clone3D_TESObject();
    return;
}
}   // namespace ns_TESFurniture_Clone3D

// @f4 0x1403153f0
namespace ns_TESFurniture_GetMarkerActorMustHaveKeyword {
// A 32-byte entry whose third word is a pointer.
struct Entry {
    void* unk00;
    void* unk08;
    void* value;
    void* unk18;
};

struct Owner {
    uint8_t unk000[0x188];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
};

// The value of the entry at the index, or nothing past the end.
void* TESFurniture_GetMarkerActorMustHaveKeyword(Owner* owner, uint32_t index)
{
    if (index < owner->entryCount.size)
        return static_cast<Entry*>(owner->entries.data)[index].value;
    return nullptr;
}
}   // namespace ns_TESFurniture_GetMarkerActorMustHaveKeyword

// @f4 0x140315420
namespace ns_TESFurniture_SetMarkerActorMustHaveKeyword {
struct TESFurniture_SetMarkerActorMustHaveKeyword_Entry
{
    uint8_t unk00[0x10];
    void*   object; // 0x10
    uint64_t unk18;
};

// Reasoned: sets the object of entry i (32-byte entries at 0x188).
struct TESFurniture_SetMarkerActorMustHaveKeyword_Table
{
    void TESFurniture_SetMarkerActorMustHaveKeyword(uint32_t index, void* object);

    uint8_t              unk000[0x188];
    TESFurniture_SetMarkerActorMustHaveKeyword_Entry* entries; // 0x188
};

void TESFurniture_SetMarkerActorMustHaveKeyword_Table::TESFurniture_SetMarkerActorMustHaveKeyword(uint32_t index, void* object)
{
    entries[index].object = object;
}
}   // namespace ns_TESFurniture_SetMarkerActorMustHaveKeyword

// @f4 0x140315440
namespace ns_TESFurniture_GetEntryPointFlags {
uint32_t TESFurniture_GetEntryPointFlags(int64_t argument1,int argument2)

{

  bool value1;

  uint32_t value2;

  int64_t value3;

  uint32_t value4;

  value4 = 0;

  value1 = false;

  value2 = 0;

  if (*(uint32_t *)(argument1 + 0x158) != 0) {

    value3 = 0;

    do {

      if (value1) {

        return value4;

      }

      if (*(int *)(*(int64_t *)(argument1 + 0x148) + value3) == argument2) {

        value4 = *(uint32_t *)(*(int64_t *)(argument1 + 0x148) + 4 + value3);

        value1 = true;

      }

      value2 = value2 + 1;

      value3 = value3 + 8;

    } while (value2 < *(uint32_t *)(argument1 + 0x158));

  }

  return value4;

}
}   // namespace ns_TESFurniture_GetEntryPointFlags

// @f4 0x1403154a0
namespace ns_TESFurniture_SetEntryPointFlags {
// One furniture entry point and the flags set on it.  src: reasoned name
struct FurnitureEntryPointData {
    uint32_t entryPoint;
    uint32_t flags;
};

// The entry points of a furniture form.  src: reasoned name
struct FurnitureEntryPointArray {
    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            if (allocator.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(FurnitureEntryPointData));
            --base.size;
        }
    }

    uint32_t Add(const FurnitureEntryPointData& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(FurnitureEntryPointData));
        if (index != 0xFFFFFFFF) {
            new (static_cast<FurnitureEntryPointData*>(allocator.data) + index) FurnitureEntryPointData(item);
        }
        return index;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI (class key)
class TESFurniture {
public:
    void SetEntryPointFlags(uint32_t entryPoint, uint32_t flags);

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
    FurnitureEntryPointArray entryPoints;  // src: reasoned name
};

// src: PC_PDB_2019 0x1403154a0
void TESFurniture::SetEntryPointFlags(uint32_t entryPoint, uint32_t flags)
{
    bool found = false;
    for (uint32_t i = 0; i < entryPoints.base.size && !found; ++i) {
        FurnitureEntryPointData& entry = static_cast<FurnitureEntryPointData*>(entryPoints.allocator.data)[i];
        if (entry.entryPoint == entryPoint) {
            found = true;
            if (!flags) {
                entryPoints.RemoveAt(i);
            } else {
                entry.flags = flags;
            }
        }
    }
    if (!found && flags) {
        FurnitureEntryPointData item = { entryPoint, flags };
        entryPoints.Add(item);
    }
}
}   // namespace ns_TESFurniture_SetEntryPointFlags

// @f4 0x1403155d0
namespace ns_TESFurniture_LoopingActivate {
// src: RTTI for BGSTerminal, reasoned forwarding to its optional linked
// terminal.
bool ForwardLinkedTerminalOperation(const void *terminal, void *reference,
                                    void *text) {
  void *linked = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(terminal) + 0x138);
  if (linked) {
    typedef bool (*Operation)(void *, void *, void *, bool, uint32_t);
    Operation *methods = *static_cast<Operation **>(linked);
    methods[64](linked, reference, text, false, true);
  }
  return true;
}
}   // namespace ns_TESFurniture_LoopingActivate

// @f4 0x1403160d0
namespace ns_TESFurniture_ShouldPrioritizeForMultiActorUse {
struct Condition;
struct Reference;
struct ReferenceSource;

struct ConditionEvaluator
{
    virtual void Reset();
    virtual bool Evaluate(Condition* condition, Reference* target);
};

struct ReferenceCount
{
    virtual void Retain();
    virtual void DeleteThis();

    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct Reference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCount lifetime;
    uint64_t attachedState[4];
    ConditionEvaluator evaluator;
};

struct ReferencePtr
{
    Reference* pointer;
};

struct Candidate
{
    void* definition;
    void* data;
    Condition* condition;
    uint64_t flags;
};

struct Candidates
{
    Candidate* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ConditionGroup
{
    uint64_t groupState[49];
    Candidates candidates;
};

struct ReferenceHandle
{
    uint32_t value;
};

ReferenceHandle* TESObjectREFR_GetMarkerUser(ReferenceSource* source, ReferenceHandle* handle, uint32_t index, bool includeDisabled);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ReferenceHandle* handle, ReferencePtr* reference);

inline Reference* ResolveCandidate(ReferenceHandle candidateHandle)
{
    ReferencePtr candidate = { 0 };
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&candidateHandle, &candidate);
    return candidate.pointer;
}

bool TESFurniture_ShouldPrioritizeForMultiActorUse(const ConditionGroup* group, Reference* subject, ReferenceSource* source)
{
    bool matched = false;
    const Candidates& candidates = group->candidates;
    if (candidates.count > 1)
    {
        bool hasOtherCondition = false;
        bool hasMatchingCandidate = false;
        for (uint32_t index = 0; index < candidates.count; ++index)
        {
            if (matched)
            {
                break;
            }

            Condition* condition = candidates.entries[index].condition;
            ReferenceHandle handle;
            Reference* candidateReference = ResolveCandidate(*TESObjectREFR_GetMarkerUser(source, &handle, index, false));
            if (candidateReference && candidateReference != subject)
            {
                if (condition)
                {
                    hasOtherCondition = true;
                    matched = hasMatchingCandidate;
                }
            }
            else if (condition)
            {
                hasMatchingCandidate = subject->evaluator.Evaluate(condition, 0);
                matched = hasMatchingCandidate;
            }
            else
            {
                hasMatchingCandidate = true;
                matched = hasOtherCondition;
            }
            if (candidateReference)
            {
                candidateReference->lifetime.Release();
            }
        }
    }
    return matched;
}
}   // namespace ns_TESFurniture_ShouldPrioritizeForMultiActorUse

// @f4 0x140316910
namespace ns_TESFurniture_ShouldIgnoreNavmeshObstacleCutting {
struct ConditionTarget;

// Condition interface; slot 1 evaluates it against a target.
class ConditionCheck
{
public:
    virtual ~ConditionCheck();
    virtual bool Evaluate(ConditionTarget* target, ConditionTarget* other);
};

// Object with an embedded condition and a flag (bit 28) that bypasses it.
struct ConditionalObject
{
    uint8_t headerData[0xd8];
    ConditionCheck condition;   // 0xd8
    uint8_t pade0[0x17c - 0xe0];
    uint32_t flags;             // 0x17c

    bool IsAlwaysTrue() const { return (flags >> 28) & 1; }
};

ConditionTarget* PowerArmor_GetFurnitureKeyword(ConditionalObject* object);

// True when the bypass flag is set or the condition passes for the object's target.
bool TESFurniture_ShouldIgnoreNavmeshObstacleCutting(ConditionalObject* object)
{
    return object->IsAlwaysTrue() || object->condition.Evaluate(PowerArmor_GetFurnitureKeyword(object), 0);
}
}   // namespace ns_TESFurniture_ShouldIgnoreNavmeshObstacleCutting

// @f4 0x140316970
namespace ns_TESFurniture_GetObstacle {
// src: reasoned (an embedded condition list with a check in slot 1)
class Conditions
{
public:
    virtual void Unk00();
    virtual bool Evaluate(void* subject, void* target); // slot 1
};

void* PowerArmor_GetFurnitureKeyword(); // the player

// src: RTTI
class BGSTerminal
{
public:
    bool TESFurniture_GetObstacle();
    bool IsDeleted() const { return (flags10 >> 25) & 1; }
    bool IsLocked() const { return (flags17C >> 28) & 1; }

    uint8_t              unk000[0x10];
    uint32_t             flags10;    // 0x10
    uint8_t              unk014[0xC4];
    Conditions conditions; // 0xD8
    uint8_t              unk0E0[0x9C];
    uint32_t             flags17C;   // 0x17C
};

// Virtual slot 34: true when the terminal is not locked, its conditions fail for the player, and flag 25 is set.
bool BGSTerminal::TESFurniture_GetObstacle()
{
    if (!IsLocked() && !conditions.Evaluate(PowerArmor_GetFurnitureKeyword(), NULL) && IsDeleted())
        return true;
    return false;
}
}   // namespace ns_TESFurniture_GetObstacle

// @f4 0x1403169e0
namespace ns_TESFurniture_ClearContainer {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

struct BSTDefaultScatterTable;

// Entry names are the real ones; the table fields named uiUnknown are guesses. Offsets are the real ones.
template <class K, class V>
struct BSTScatterTableEntry
{
    K Key;
    V Value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    // GetAt, GetAtImpl, RemoveAt and RemoveImpl follow the symbol map; their bodies and parameters are reasoned.
    const Entry* GetAt(const Entry* apTable, unsigned int auiHash, const Key& arKey) const
    {
        const Entry* pFound = 0;
        if (apTable)
        {
            const Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->Key == arKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pFound;
    }

    bool GetAtImpl(const Key& arKey, Value& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        const Entry* pEntry = GetAt(pTable, uiHash, arKey);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->Value;
        return bFound;
    }

    void RemoveAt(Entry* apTable, unsigned int auiHash, const Key& arKey)
    {
        if (!apTable)
            return;
        Entry* pEntry = &apTable[auiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->Key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pTerminator)
                {
                    if (pPrevious)
                        pPrevious->pNext = pTerminator;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(*pEntry), pNext, sizeof(*pNext));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pTerminator);
    }

    void RemoveImpl(const Key& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        RemoveAt(pTable, uiHash, arKey);
    }

    uint64_t uiUnknown00;     // meaning unknown
    unsigned int uiUnknown08; // meaning unknown
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
    uint64_t uiAllocator;     // meaning unknown (allocator state)
    Entry* pTable;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

// src: PC_PDB_2019 (class TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    struct ContainerObject;

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

class TESFurniture;

// The furniture-to-container map of TESFurniture.cpp (its real symbol name is unknown).
extern BSTHashMap<TESFurniture*, TESContainer*, BSTDefaultScatterTable> AllFurnitureContainersMap;

class TESFurniture
{
protected:
    void ClearContainer();
};

// src: PC_PDB_2019 0x1403169e0
void TESFurniture::ClearContainer()
{
    TESContainer* pcont = 0;
    AllFurnitureContainersMap.GetAtImpl(this, pcont);
    if (pcont)
    {
        AllFurnitureContainersMap.RemoveImpl(this);
        delete pcont;
    }
}
}   // namespace ns_TESFurniture_ClearContainer

// @f4 0x140316cc0
namespace ns_TESFurniture_SetCanSitOn {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask40000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x40000000;
    } else {
        fields[95] &= ~0x40000000;
    }
}
}   // namespace ns_TESFurniture_SetCanSitOn

// @f4 0x140316ce0
namespace ns_TESFurniture_SetCanSleepOn {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt17CMask80000000(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[95] |= 0x80000000;
    } else {
        fields[95] &= ~0x80000000;
    }
}
}   // namespace ns_TESFurniture_SetCanSleepOn

// @f4 0x140316d00
namespace ns_TESFurniture_SetupSpecial {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

void TESFurniture_SetupSpecial(int64_t argument1)

{
  int64_t value1;
  char value2;

  value1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  value2 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0xd8) + 8)))((uint64_t)((int64_t *)(argument1 + 0xd8)), (uint64_t)(*(uint64_t *)(value1 + 0x708)), (uint64_t)(0)));
  if (value2 != '\0') {
    *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) | 0x20000000;
    return;
  }
  *(uint32_t *)(argument1 + 0x17c) = *(uint32_t *)(argument1 + 0x17c) & 0xdfffffff;
  return;
}
}   // namespace ns_TESFurniture_SetupSpecial

// @f4 0x140316d80
namespace ns_TESFurniture_lambda_fab083d4_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESFurniture_lambda_fab083d4_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESFurniture_lambda_fab083d4_operator_call

// @f4 0x140316db0
namespace ns_TESFurniture_lambda_9d7be34e_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESFurniture_lambda_9d7be34e_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESFurniture_lambda_9d7be34e_operator_call

// @f4 0x140316dd0
namespace ns_LookupKeyword {
// The engine's fixed string.  src: RTTI (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* aStr);
    ~BSFixedString();

    void* m_pData;
};

// The looked-up record.  src: reasoned name
struct Record
{
    char pad000[0x1a];
    unsigned char m_type;   // 0x1a
};

// Looks the record up by name.  src: reasoned name
extern "C" Record* TESForm_GetFormByEditorID_BSFixedString(BSFixedString& aName);

// Looks up the named record and keeps it only when it has the wanted type.
// src: reasoned name
Record* LookupKeyword(const char* a1)
{
    Record* result = NULL;
    Record* r = TESForm_GetFormByEditorID_BSFixedString(BSFixedString(a1));
    if (r != NULL && r->m_type == 4)
        result = r;
    return result;
}
}   // namespace ns_LookupKeyword

// @f4 0x140316e20
namespace ns_GetComponentsFURN {
// Form whose sub-records can be looked up by their four-character type.
class RecordedForm
{
public:
    virtual void Slot00();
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
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void* GetObjectTemplateData();

    void* GetComponentsFURN(uint32_t type);

    uint8_t pad008[0x158];
    uint8_t appearanceData[8];  // 0x160
};

void* TESFurniture_GetContainer(RecordedForm* form);
void* TESForm_GetFormComponentFromForm(RecordedForm* form, uint32_t componentKind, uint32_t type);

// Returns the data for the given record type ('OBJT', 'APPA', 'CCNT'), falling back to the generic component lookup.
void* RecordedForm::GetComponentsFURN(uint32_t type)
{
    void* data = 0;
    if (type == 0x544a424f)  // 'OBJT'
        data = GetObjectTemplateData();
    else if (type == 0x41505041)  // 'APPA'
        data = appearanceData;
    else if (type == 0x544e4343)  // 'CCNT'
        data = TESFurniture_GetContainer(this);
    if (!data)
        data = TESForm_GetFormComponentFromForm(this, 0x1b, type);
    return data;
}
}   // namespace ns_GetComponentsFURN

// @f4 0x140316eb0
namespace ns_TESFurniture_lambda_cfdfa0f9_operator_call {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSKeyword_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint32_t TESFurniture_lambda_cfdfa0f9_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint32_t*>(value2) = static_cast<uint32_t>(value1);
    if (!(static_cast<uint32_t>(value1) == 0)) {
        if (!(value3 == 0)) {
            const uint64_t callResult1 = TESForm_GetFile(value3, (static_cast<uint32_t>(arg2) | 0xffffffffu));
            TESForm_AddCompileIndex(value2, callResult1);
            const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value2);
            const uint64_t callResult3 = TESForm_GetFormByNumericID(value7);
            const uint64_t callResult4 = RTDynamicCast(callResult3, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSKeyword_RTTI_Type_Descriptor), 0);
            *reinterpret_cast<uint64_t*>(arg2 + 0x10) = callResult4;
            return 1;
        }
        *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
        return 1;
    }
    *reinterpret_cast<uint64_t*>(arg2 + 0x10) = value1;
    return 1;
}
}   // namespace ns_TESFurniture_lambda_cfdfa0f9_operator_call

// @f4 0x140316f50
namespace ns_TESFurniture_lambda_d1febc32_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFurniture_lambda_d1febc32_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFurniture_lambda_d1febc32_operator_call

// @f4 0x140316fd0
namespace ns_TESFurniture_lambda_4081d660_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFurniture_lambda_4081d660_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFurniture_lambda_4081d660_operator_call

// @f4 0x140317050
namespace ns_TESFurniture_lambda_21a38b9e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESFurniture_lambda_21a38b9e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESFurniture_lambda_21a38b9e_operator_call

// @f4 0x1403170e0
namespace ns_TESFurniture_lambda_dbb91358_operator_call {
// Table of callbacks indexed by the dispatch code stored in the event argument.
extern "C" {
extern void* BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[];
}

// The reference carries its kind byte at +0xc2; only kind 42 (and 0 / absent)
// are allowed through to the dispatch logic.
struct RefData {
    char pad[0xc2];
    uint8_t kind;
};

// Holds the dispatch code at +8.
struct DispatchArgs {
    char pad[8];
    uint32_t code;
};

// A pair of indirect pointers used as the callback's first and third arguments.
struct CallbackTargets {
    void** first;
    void** second;
};

typedef void (*Callback)(void* first, void* middle, void* third, void* extra);

// Routes an event to the registered callback for its dispatch code.
// Returns 1 after dispatch (or when the event is filtered out).
extern "C" int TESFurniture_lambda_dbb91358_operator_call(CallbackTargets* targets, RefData* ref, DispatchArgs* args, void* extra)
{
    if (ref) {
        uint8_t kind = ref->kind;
        if (kind && kind != 0x2a)
            return 1;
    }

    uint32_t code = args->code & 0x7ff;
    if (code < 1) {
        Callback callback = (Callback)BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[(uintptr_t)code * 6];
        if (callback) {
            void* third = *targets->second;
            void* first = *targets->first;
            callback(first, args, third, extra);
        }
    }
    return 1;
}
}   // namespace ns_TESFurniture_lambda_dbb91358_operator_call

// @f4 0x140317190
namespace ns_TESFurniture_lambda_52a3d4e4_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFurniture_lambda_52a3d4e4_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESFurniture_lambda_52a3d4e4_operator_call

// @f4 0x1403171e0
namespace ns_TESFurniture_lambda_52a3d4e4_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFurniture_lambda_52a3d4e4_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESFurniture_lambda_52a3d4e4_helper_func_cdecl

// @f4 0x140317260
namespace ns_TESFurniture_lambda_12bcd1d2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESFurniture_lambda_12bcd1d2_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESFurniture_lambda_12bcd1d2_operator_call

// @f4 0x140317280
namespace ns_TESFurniture_lambda_12bcd1d2_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESFurniture_lambda_12bcd1d2_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESFurniture_lambda_12bcd1d2_helper_func_cdecl

// @f4 0x1403172b0
namespace ns_TESFurniture_lambda_3cbd6713_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFurniture_lambda_3cbd6713_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TESFurniture_lambda_3cbd6713_operator_call

// @f4 0x140317300
namespace ns_TESFurniture_lambda_3cbd6713_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESFurniture_lambda_3cbd6713_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TESFurniture_lambda_3cbd6713_helper_func_cdecl

// @f4 0x1403173c0
namespace ns_TESFurniture_lambda_27be115b_operator_call {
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
}   // namespace ns_TESFurniture_lambda_27be115b_operator_call

// @f4 0x140317400
namespace ns_TESFurniture_lambda_6c7d75ec_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESFurniture_lambda_6c7d75ec_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESFurniture_lambda_6c7d75ec_operator_call

// @f4 0x140317450
namespace ns_TESFurniture_lambda_467e152c_operator_call {
// addr: 0x140317450
// src: public symbol TESFurniture lambda operator(), PC_PDB_2019 0x140317450

struct ConditionTarget;
struct ConditionSubject;

struct ConditionItem
{
    void* pData;
    uint32_t uiFunctionIndex : 11;
    uint32_t uiKind : 2;
};

struct ConditionForm
{
    uint8_t aucHeader[0xc2];
    uint8_t ucType;
};

typedef void (*ConditionCallback)(ConditionTarget* apTarget, ConditionItem* apItem, ConditionSubject* apSubject, bool abFlag);

struct ConditionFunctionEntry
{
    ConditionCallback pCallback;
    const char* pName;
    uint64_t auiUnused[4];
};

extern ConditionFunctionEntry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[1];

struct ConditionContext
{
    ConditionTarget** ppTarget;
    ConditionSubject** ppSubject;
};

struct ConditionVisitor
{
    uint32_t* puiMode;
    bool* pbSawKindOne;
    bool* pbSawKindTwo;
    ConditionContext* pContext;
    ConditionForm** ppForm;
    bool* pbFlag;

    int32_t TESFurniture_lambda_467e152c_operator_call(ConditionItem* apItem);
};

int32_t ConditionVisitor::TESFurniture_lambda_467e152c_operator_call(ConditionItem* apItem)
{
    if (*puiMode != 3)
    {
        uint32_t kind = apItem->uiKind;
        if (kind == 1)
            *pbSawKindOne = true;
        else if (kind == 2)
            *pbSawKindTwo = true;
    }
    uint32_t mode = *puiMode;
    if (mode == 3 || apItem->uiKind == mode)
    {
        bool flag = *pbFlag;
        ConditionForm* form = *ppForm;
        ConditionContext* context = pContext;
        if (!form || !form->ucType || form->ucType == 0x2a)
        {
            uint32_t index = apItem->uiFunctionIndex;
            if (index < 1)
            {
                ConditionCallback callback = BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[index].pCallback;
                if (callback)
                    callback(*context->ppTarget, apItem, *context->ppSubject, flag);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESFurniture_lambda_467e152c_operator_call

// @f4 0x1403175f0
namespace ns_TESFurniture_lambda_9317639b_operator_call {
struct CategorizedEntry {
    uint8_t unknown00[0x88];
    uint8_t children[0x3d];
    uint8_t category;
};

struct CategorizedEntryVisitor {
    const bool* filterByCategory;
    const uint8_t* category;
    CategorizedEntry** currentEntry;
    bool* currentFlag;
    void* context;

    uint32_t Visit(CategorizedEntry* entry, void* unused, bool flag);
};

void BGSMod_Container_ForEachPropertyMod_lambda_467e152c(void* children, void* context);

// src: reasoned name (visits each entry, optionally only those of one category, with the current entry published)
uint32_t CategorizedEntryVisitor::Visit(CategorizedEntry* entry, void* unused, bool flag)
{
    if (!*filterByCategory || entry->category == *category) {
        *currentEntry = entry;
        *currentFlag = flag;
        BGSMod_Container_ForEachPropertyMod_lambda_467e152c(entry->children, context);
        *currentEntry = 0;
        *currentFlag = true;
    }
    return 1;
}
}   // namespace ns_TESFurniture_lambda_9317639b_operator_call

// @f4 0x140317680
namespace ns_TESFurniture_lambda_7f507289_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESFurniture_lambda_7f507289_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_TESFurniture_lambda_7f507289_operator_call

// @f4 0x140317740
namespace ns_TESFurniture_lambda_6df4dd12_operator_call {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_467e152c(WorkSection* section, void* context);

int TESFurniture_lambda_6df4dd12_operator_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_467e152c(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace ns_TESFurniture_lambda_6df4dd12_operator_call

// @f4 0x1403177e0
namespace ns_TESFurniture_lambda_218a9c1c_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t TESFurniture_lambda_5ceb06b2_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = TESFurniture_lambda_5ceb06b2_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t TESFurniture_lambda_218a9c1c_operator_call(const Entry* entry);
};

int32_t EntryVisitor::TESFurniture_lambda_218a9c1c_operator_call(const Entry* entry)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_TESFurniture_lambda_218a9c1c_operator_call

// @f4 0x140317860
namespace ns_TESFurniture_lambda_32edab63_operator_call {
struct Form;
struct VisitorContext;

struct FormRecord
{
    uint32_t formId;
    uint8_t flags;
    uint8_t type;
    bool excluded;
};

enum VisitResult { Continue = 1 };

struct FormVisitor
{
    VisitorContext* context;

    VisitResult TESFurniture_lambda_32edab63_operator_call(const FormRecord& record) const;
};

Form* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
VisitResult TESFurniture_lambda_6df4dd12_operator_call(VisitorContext* context, Form* form, const FormRecord& record);

VisitResult FormVisitor::TESFurniture_lambda_32edab63_operator_call(const FormRecord& record) const
{
    Form* form = BGSObjectInstanceExtra_GetModFromID(record.formId);
    if (form)
        return TESFurniture_lambda_6df4dd12_operator_call(context, form, record);
    return Continue;
}
}   // namespace ns_TESFurniture_lambda_32edab63_operator_call

// @f4 0x1403178b0
namespace ns_BSCRC32_CRC_TESFurniture {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_TESFurniture: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_TESFurniture(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_TESFurniture

// @f4 0x1403178d0
namespace ns_BSCRC32_CRC_TESFurniture_BSIntToType {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_TESFurniture_BSIntToType(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_TESFurniture_BSIntToType

// @f4 0x1403178f0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture {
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

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture

// @f4 0x140317a20
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ForEach_lambda_cfdfa0f9 {
namespace BSContainer
{
	enum ForEachResult
	{
		kAbort = 0,
		kContinue = 1
	};
}

class TESFile;

class TESForm
{
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& aruiFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm
{
};

struct BSFurnitureMarker
{
	float fPosX;
	float fPosY;
	float fPosZ;
	float fHeading;
	BGSKeyword* pKeyword;
	uint32_t uiEntryTypes;
	uint32_t uiPad1C;
};

struct FurnitureMarkerKeywordFixup
{
	TESForm* pForm;
	unsigned int& ruiFormID;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSContainer::ForEachResult ForEach(const FurnitureMarkerKeywordFixup& functor);
};

// src: PC_PDB_2019 0x140317a20
BSContainer::ForEachResult BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ForEach(const FurnitureMarkerKeywordFixup& functor)
{
	BSFurnitureMarker* pIt = 0;
	if (size)
	{
		pIt = static_cast<BSFurnitureMarker*>(data);
	}
	BSFurnitureMarker* pEnd = !size ? 0 : pIt + size;
	for (; pIt != pEnd; ++pIt)
	{
		BGSKeyword* pKeyword = pIt->pKeyword;
		unsigned int& ruiFormID = functor.ruiFormID;
		TESForm* pForm = functor.pForm;
		unsigned int uiID = static_cast<unsigned int>(reinterpret_cast<uintptr_t>(pKeyword));
		ruiFormID = uiID;
		if (uiID && pForm)
		{
			TESFile* pFile = pForm->GetFile(-1);
			TESForm::AddCompileIndex(ruiFormID, pFile);
			pKeyword = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(ruiFormID));
		}
		pIt->pKeyword = pKeyword;
	}
	return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ForEach_lambda_cfdfa0f9

// @f4 0x140317af0
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_5ceb06b2 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_5ceb06b2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_5ceb06b2

// @f4 0x140317b20
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_9317639b {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_9317639b(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_9317639b

// @f4 0x140317b50
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6ab927c8 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_6ab927c8(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6ab927c8

// @f4 0x140317b70
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6df4dd12 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_6df4dd12(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_6df4dd12

// @f4 0x140317b90
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int TESFurniture_lambda_5ceb06b2_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!TESFurniture_lambda_5ceb06b2_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_218a9c1c

// @f4 0x140317c80
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESFurniture_lambda_6df4dd12_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63(void* object, void* contextPtr)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)contextPtr;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (TESFurniture_lambda_6df4dd12_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_32edab63

// @f4 0x140318200
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_467e152c {
struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESFurniture_lambda_467e152c_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_467e152c(RecordTable* table, void* context)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = TESFurniture_lambda_467e152c_operator_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_467e152c

// @f4 0x1403182b0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture

// @f4 0x140318360
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESFurniture {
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

void BSTScatterTableBase_KillTable_TESFurniture(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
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
}   // namespace ns_BSTScatterTableBase_KillTable_TESFurniture
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140318420
namespace ns_BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_TESFurniture(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESFurniture(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor

// @f4 0x140318590
namespace ns_BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableKernel {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_TESFurniture(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_TESFurniture(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableKernel

// @f4 0x140318630
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_char_ctor_TESFurniture {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_char_ctor_TESFurniture(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace ns_BSScrapArray_char_ctor_TESFurniture
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1403186a0
namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_ctor {
void BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_BSFurnitureMarkerSaveStruct_ctor(void* apThis)
{
	BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_ctor

// @f4 0x1403186c0
namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_ctor {
void BSTArray_ctor_BSFurnitureMarkerSaveStruct_BeforeVersion125(void* apThis);

void* BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_ctor(void* apThis)
{
	BSTArray_ctor_BSFurnitureMarkerSaveStruct_BeforeVersion125(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_ctor

// @f4 0x1403186e0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_TESFurniture {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_char_BSScrapArrayAllocator_ctor_TESFurniture(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 1);
    return storage;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_ctor_TESFurniture
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140318750
namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSScrapArrayAllocator {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator* BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_ctor(BSScrapArrayAllocator* self, uint32_t capacity, uint32_t size)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->size);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t allocCount = capacity > size ? capacity : size;
    self->size = 0;
    functor.allocator = self;
    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, allocCount, 0x18);
    if (ok && size != 0) {
        self->size = size;
    }
    return self;
}
}   // namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_ctor

// @f4 0x1403187e0
namespace ns_BSTArray_ctor_BSFurnitureMarkerSaveStruct_BeforeVersion125 {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 20)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_ctor_BSFurnitureMarkerSaveStruct_BeforeVersion125

// @f4 0x140318870
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_ctor

// @f4 0x140318890
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ctor

// @f4 0x140318a00
namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor {
struct ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor_Factory {
    void** vtable;
    void* name;
    void* extra;
};

void IFormFactory_RegisterFormFactory(uint8_t type, ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor_Factory* factory);

extern void* ConcreteFormFactory_TESFurniture_42_vftable[];
extern void* ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_vftable[];

// Constructor: registers the furniture factory under form type 0x2a and installs the bound-object factory vtable.
ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor_Factory* ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor(ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor_Factory* factory, void* name, void* extra)
{
    factory->name = name;
    factory->vtable = ConcreteFormFactory_TESFurniture_42_vftable;
    IFormFactory_RegisterFormFactory(0x2a, factory);
    factory->vtable = ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_vftable;
    factory->extra = extra;
    return factory;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_ctor

// @f4 0x140318a50
namespace ns_ConcreteFormFactory_TESFurniture_42_ctor {
class TESForm;
class TESFurniture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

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
ConcreteFormFactory<TESFurniture, 42>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(42, this);
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_ctor

// @f4 0x140318bb0
namespace ns_BSScrapArray_char_dtor_TESFurniture {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_char_dtor_TESFurniture();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void CharArrayScrap::BSScrapArray_char_dtor_TESFurniture()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_char_dtor_TESFurniture

// @f4 0x140318be0
namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_dtor {
struct BSFurnitureMarkerSaveStruct;  // BSFurnitureMarkerSaveStruct
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSFurnitureMarkerSaveStruct, BSScrapArrayAllocator>
struct BSFurnitureMarkerSaveStructArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFurnitureMarkerSaveStruct_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSFurnitureMarkerSaveStructArrayScrap::BSScrapArray_BSFurnitureMarkerSaveStruct_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_dtor

// @f4 0x140318c10
namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_dtor {
struct Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125;  // `anonymous_namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<`anonymous_namespace'::BSFurnitureMarkerSaveStruct_BeforeVersion125, BSScrapArrayAllocator>
struct Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void Anonymous_namespace_BSFurnitureMarkerSaveStruct_BeforeVersion125ArrayScrap::BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSFurnitureMarkerSaveStruct_BeforeVersion125_dtor

// @f4 0x140318c40
namespace ns_BSTArray_char_BSScrapArrayAllocator_dtor_TESFurniture {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_char_BSScrapArrayAllocator_dtor_TESFurniture();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_char_BSScrapArrayAllocator_dtor_TESFurniture()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_dtor_TESFurniture

// @f4 0x140318c70
namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_dtor

// @f4 0x140318ca0
namespace ns_BSTArray_dtor_BSFurnitureMarkerSaveStruct_BeforeVersion125 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSFurnitureMarkerSaveStruct_BeforeVersion125();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSFurnitureMarkerSaveStruct_BeforeVersion125()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSFurnitureMarkerSaveStruct_BeforeVersion125

// @f4 0x140318cd0
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_dtor {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFurniture_EntryPointDataArray::BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_dtor

// @f4 0x140318d10
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_dtor {
struct BSFurnitureMarker;  // BSFurnitureMarker
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFurnitureMarkerArray::BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_dtor

// @f4 0x140318db0
namespace ns_BSTScatterTableBase_dtor_TESFurniture {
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

void BSTScatterTableKernel_NoOpFunctor_TESFurniture(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_TESFurniture(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_TESFurniture(entry, &entry->owner);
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
}   // namespace ns_BSTScatterTableBase_dtor_TESFurniture

// @f4 0x140318ee0
namespace ns_ConcreteFormFactory_TESFurniture_42_dtor {
class TESForm;
class TESFurniture;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void UnregisterFormFactory(uint8_t formType);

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
ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory()
{
    UnregisterFormFactory(42);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_dtor

// @f4 0x140318f60
namespace ns_BSPointerHandleSmartPointer_operator_assign_TESFurniture {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& BSPointerHandleSmartPointer_operator_assign_TESFurniture(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_BSPointerHandleSmartPointer_operator_assign_TESFurniture

// @f4 0x140318fb0
namespace ns_NiPointer_Actor_operator_assign_TESFurniture {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_Actor_operator_assign_TESFurniture(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace ns_NiPointer_Actor_operator_assign_TESFurniture

// @f4 0x140319020
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESFurniture {
// addr: 0x140319020
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool BGSMod_Property_Bridge_Entry_operator_eq_TESFurniture(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESFurniture

// @f4 0x140319100
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESFurniture {
extern "C" void BGSMod_Property_Bridge_Entry_operator_call_TESFurniture(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESFurniture

// @f4 0x140319160
namespace ns_ServeJailTimeCallback_operator_call {
extern "C" {
    extern void* pPlayer_2;
}

extern "C" void ServeJailTimeCallback_operator_call(void* rcx, uint8_t flag);

extern "C" void ServeJailTimeCallback_operator_call(void* rcx, uint8_t flag)
{
    if (flag == 0)
    {
        void** vtable = *reinterpret_cast<void***>(pPlayer_2);
        typedef void (*Func)(void*);
        Func f = reinterpret_cast<Func>(vtable[0x6D8 / 8]);
        f(pPlayer_2);
    }
}
}   // namespace ns_ServeJailTimeCallback_operator_call

// @f4 0x140319190
namespace ns_TESFurniture_vector_deleting_dtor {
// src: modding community, bound object components preceding the full name
class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short x, y, z;
    };

    Bounds minimum;
    Bounds maximum;
    struct ObjectTemplate
    {
        void* items;
        unsigned int capacity;
        unsigned int count;
        void* defaultInstance;
        void* combinations;
    } objectTemplate;
    struct Preview
    {
        const void* componentTable;
        TESForm* transform;
    } preview;
    const void* soundTagTable;
};

class TESFullName : public BaseFormComponent
{
public:
    BSFixedString* name;
};

static_assert(sizeof(TESBoundObject) == 0x68, "Furniture full name offset");

// src: RTTI TESFurniture
class TESFurniture : public TESBoundObject, public TESFullName
{
public:
    virtual ~TESFurniture();
};

// src: reasoned from the secondary virtual destructor of TESFurniture
TESFurniture::~TESFurniture()
{
}
}   // namespace ns_TESFurniture_vector_deleting_dtor

// @f4 0x14031919c
namespace ns_TESFurniture_vector_deleting_dtor_2 {
struct TESFurniturePrimaryBase {
    virtual ~TESFurniturePrimaryBase();
    char pad[0x70];
};

struct TESFurnitureSecondaryBase {
    virtual ~TESFurnitureSecondaryBase();
};

class TESFurniture : public TESFurniturePrimaryBase, public TESFurnitureSecondaryBase {
public:
    // src: RTTI 0x14031919c
    virtual ~TESFurniture();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESFurniture>();
}   // namespace ns_TESFurniture_vector_deleting_dtor_2

// @f4 0x1403191f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESFurniture {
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

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESFurniture(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESFurniture(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESFurniture

// @f4 0x140319240
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403192b0
namespace ns_ConcreteFormFactory_TESFurniture_42_scalar_deleting_dtor {
struct FurnitureFormFactory
{
    const void* const* vtable;
};

struct FormMemoryManager;
extern const void* const ConcreteFormFactory_TESFurniture_42_vftable[];
extern FormMemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(FurnitureFormFactory* factory);
extern void MemoryManager_UpdateInitState(FormMemoryManager* manager, unsigned int* state);
extern void MemoryManager_Deallocate(FormMemoryManager* manager, void* object, bool aligned);

FurnitureFormFactory* ConcreteFormFactory_TESFurniture_42_scalar_deleting_dtor(FurnitureFormFactory* factory, unsigned int flags)
{
    factory->vtable = ConcreteFormFactory_TESFurniture_42_vftable;
    IFormFactory_UnregisterFormFactory(42);
    IFormFactory_dtor(factory);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, factory, false);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_scalar_deleting_dtor

// @f4 0x140319320
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESFurniture;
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

ConcreteFormFactory<TESFurniture, 42>* ConcreteObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor(ConcreteFormFactory<TESFurniture, 42>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESFurniture, 42>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140319390
namespace ns_BSFurnitureMarker_scalar_deleting_dtor {
struct MemoryManager;
struct ManagedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ManagedObject* BSFurnitureMarker_scalar_deleting_dtor(ManagedObject* object, uint32_t deletionFlags)
{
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
}   // namespace ns_BSFurnitureMarker_scalar_deleting_dtor

// @f4 0x1403193e0
namespace ns_ServeJailTimeCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ServeJailTimeCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ServeJailTimeCallback_scalar_deleting_dtor

// @f4 0x140319430
namespace ns_TESFurniture_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESFurniture_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESFurniture_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESFurniture_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESFurniture_scalar_deleting_dtor

// @f4 0x140319490
namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_TESFurniture {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(char&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t CharArrayScrap::Add(char&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(char));
    new (&static_cast<char*>(data)[index]) char(static_cast<char&&>(item));
    return index;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Add_TESFurniture

// @f4 0x1403194f0
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Add

// @f4 0x140319550
namespace ns_BSTArray_char_BSScrapArrayAllocator_AddUninitialized_TESFurniture {
class ScrapHeap;

// BSTArray<char, BSScrapArrayAllocator>
struct CharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(char) */);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_AddUninitialized_TESFurniture

// @f4 0x140319590
namespace ns_BSTArray_AddUninitialized_TESFurniture {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFurniture_EntryPointDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESFurniture

// @f4 0x1403195d0
namespace ns_BSTScatterTableHeapAllocator_Allocate_TESFurniture {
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

// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESFurniture*, TESContainer*>>
struct TESFurnitureTESContainerEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_TESFurniture(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESFurnitureTESContainerEntryAllocator::BSTScatterTableHeapAllocator_Allocate_TESFurniture(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESFurnitureTESContainerEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_TESFurniture

// @f4 0x1403196c0
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_dbb91358(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_BGSObjectInstanceExtra(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_dbb91358(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x140319720
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_Mod {
struct Object
{
    uint64_t unk00;
    uint32_t type;
    uint32_t unk0c;
};

class Target
{
public:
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
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(void* context);
};

typedef void (*Callback)(Target* target, Object* entry, void* context, bool flag);

extern Callback BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[];

void BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_Mod(void* unused, Target* target, Object* entries, void* context, uint32_t count)
{
    Object* entry = entries;
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t index = entry->type & 0x7ff;
        if (index < 1)
        {
            size_t slot = (size_t)index * 6;
            Callback callback = BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[slot];
            if (callback != 0)
                callback(target, entry, context, true);
        }
        ++entry;
    }

    if (target != 0)
        target->unk90(context);
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_ApplyMods_Mod

// @f4 0x1403197c0
namespace ns_BSTArray_char_BSScrapArrayAllocator_Clear_TESFurniture {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_char_BSScrapArrayAllocator_Clear_TESFurniture(bool enable);
};

void NiCamera::BSTArray_char_BSScrapArrayAllocator_Clear_TESFurniture(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Clear_TESFurniture

// @f4 0x1403197f0
namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_Clear

// @f4 0x140319820
namespace ns_BSTArray_Clear_BSFurnitureMarkerSaveStruct_BeforeVersion125 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSFurnitureMarkerSaveStruct_BeforeVersion125(bool enable);
};

void NiCamera::BSTArray_Clear_BSFurnitureMarkerSaveStruct_BeforeVersion125(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSFurnitureMarkerSaveStruct_BeforeVersion125

// @f4 0x140319850
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Clear {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFurniture_EntryPointDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Clear

// @f4 0x140319880
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_Clear {
struct BSFurnitureMarker;  // BSFurnitureMarker

// BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>
struct BSFurnitureMarkerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFurnitureMarkerArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_Clear

// @f4 0x1403198d0
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ConstructDefaultItems {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern NiPoint3 NiPoint3_ZERO;
class BGSKeyword;

class BSFurnitureMarker {
public:
    BSFurnitureMarker() : offset(NiPoint3_ZERO), keyword(nullptr), flags(0), markerIndex(-1) {}

    NiPoint3 offset;
    BGSKeyword* keyword;
    unsigned flags;
    int markerIndex;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x1403198d0
template <>
void BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    BSFurnitureMarker* next = static_cast<BSFurnitureMarker*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFurnitureMarker;
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x140319930
namespace ns_BSTScatterTableKernel_ConstructEntry_TESFurniture {
void BSTScatterTableKernel_ConstructEntry_TESFurniture(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_TESFurniture

// @f4 0x140319950
namespace ns_ConcreteFormFactory_TESFurniture_42_Create {
class MemoryManager;
class TESFurniture;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESFurniture* TESFurniture_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESFurniture* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESFurniture* ConcreteFormFactory<TESFurniture, static_cast<ENUM_FORM_ID>(42)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1a0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESFurniture_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_Create

// @f4 0x1403199a0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESFurniture {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_TESFurniture(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_TESFurniture

// @f4 0x140319a80
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESFurniture_TESContainer_TESFurniture_2

// @f4 0x140319ae0
namespace ns_BSTScatterTableBase_GetAtImpl_TESFurniture {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_TESFurniture(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESFurniture

// @f4 0x140319b80
namespace ns_ConcreteFormFactory_TESFurniture_42_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESFurnitureFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x2a);
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_GetFormID

// @f4 0x140319b90
namespace ns_ConcreteFormFactory_TESFurniture_42_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESFurniture_42_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESFurniture_42_GetFormName

// @f4 0x140319ba0
namespace ns_BSTScatterTableKernel_GetNewEntry_TESFurniture {
// BSTScatterTableEntry<TESFurniture*, TESContainer*>: one slot of the hash table.
struct TESFurnitureTESContainerEntry {
    void* key;
    void* value;
    TESFurnitureTESContainerEntry* next;
};

// BSTScatterTableKernel for keys TESFurniture* and values TESContainer*: the counts of a hash table.
struct TESFurnitureTESContainerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESFurnitureTESContainerEntry* BSTScatterTableKernel_GetNewEntry_TESFurniture(TESFurnitureTESContainerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESFurnitureTESContainerEntry* TESFurnitureTESContainerEntryKernel::BSTScatterTableKernel_GetNewEntry_TESFurniture(TESFurnitureTESContainerEntry* entries)
{
    TESFurnitureTESContainerEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_TESFurniture

// @f4 0x140319c00
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESFurnitureFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectCategory

// @f4 0x140319c10
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectName

// @f4 0x140319c20
namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESFurniture factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESFurnitureFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x16);
}
}   // namespace ns_ConcreteObjectFormFactory_TESFurniture_42_22_3_GetObjectType

// @f4 0x140319c30
namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_GetPropertyBridge {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_GetPropertyBridge

// @f4 0x140319c40
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyCount {
// Reports whether this form takes part in the action being queried.
int BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyCount()
{
    return 1;
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyCount

// @f4 0x140319c50
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayName {
class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319c50
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName(unsigned int auiIndex) const
{
    const PropertyEntry& property = BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayName

// @f4 0x140319c90
namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESFurniture {
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pDisplayName[];
}

void* BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESFurniture(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pDisplayName[offset];
}
}   // namespace ns_BGSMod_Property_Bridge_GetPropertyDisplayNameGS_TESFurniture

// @f4 0x140319cb0
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayScale {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader
{
	float BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader::BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayScale(uint32_t a_index) const
{
	return BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[a_index].GetFloat();
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyDisplayScale

// @f4 0x140319ce0
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyHigherIsBad {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_bHigherIsBad[];

uint8_t BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_bHigherIsBad[index].unknown000;
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyHigherIsBad

// @f4 0x140319d00
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyIndex {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char*, const char*);

struct Entry {
    const char* name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" Entry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pName[1];

extern "C" int32_t BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyIndex(void* self, const char* name)
{
    uint32_t index = 0;
    Entry* entry = BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pName;
    do {
        const char* entryName = entry->name;
        if (entryName != nullptr && name != nullptr) {
            if (_stricmp(entryName, name) == 0) {
                return (int32_t)index;
            }
        }
        ++index;
        ++entry;
    } while (index < 1);
    return -1;
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyIndex

// @f4 0x140319d70
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyName {
extern "C" {
    extern const void* BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pName[];
}

void* BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA_0_pName[offset];
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyName

// @f4 0x140319d90
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyValue {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140319d90
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(BGSMod_Property_Bridge_TESFurniture_InstanceData_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetPropertyValue

// @f4 0x140319dc0
namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName {
struct BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result
{
    uint8_t unknown000;
};

class BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* unknown010() = 0;
};

BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName(BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Object* object)
{
    BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace ns_BGSMod_Property_Bridge_TESFurniture_InstanceData_GetViewablePropertyName

// @f4 0x140319df0
namespace ns_BSTScatterTableDefaultHashPolicy_TESFurniture_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_TESFurniture_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESFurniture_Hash

// @f4 0x140319e60
namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialReserve {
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

    void BSTArray_char_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_char_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 1);
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialReserve

// @f4 0x140319ea0
namespace ns_BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct {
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

    void BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct

// @f4 0x140319ee0
namespace ns_BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct_BeforeVersion125 {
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

    void BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct_BeforeVersion125(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct_BeforeVersion125(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 20);
}
}   // namespace ns_BSTArray_InitialReserve_BSFurnitureMarkerSaveStruct_BeforeVersion125

// @f4 0x140319f20
namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_InitialSetup {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable, addressed directly
// (the checker compares resolved addresses).
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

// Stand-ins (Q5 flagged until include/ has the classes).
struct Base {
    uint32_t size;          // +0x00
};

class Cls {
public:
    void* unk00;            // +0x00
    void* unk08;            // +0x08
    void* unk10;            // +0x10
    Base f18;      // +0x18

    void BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_InitialSetup(uint32_t a2, uint32_t a3);
};

struct FunctorF {
    void* vtbl;
    void* owner;
};

extern bool BSTArrayBase_InitialReserve(Base*, FunctorF*, uint32_t, uint32_t);

void Cls::BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_InitialSetup(uint32_t a2, uint32_t a3)
{
    FunctorF functor;
    functor.owner = this;
    f18.size = 0;
    functor.vtbl = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t m = a2 > a3 ? a2 : a3;
    bool ok = BSTArrayBase_InitialReserve(&f18, &functor, m, 0x18);
    if (ok && a3 != 0) {
        f18.size = a3;
    }
}
}   // namespace ns_BSTArray_BSFurnitureMarkerSaveStruct_BSScrapArrayAllocator_InitialSetup

// @f4 0x140319f80
namespace ns_BSTArray_InitialSetup_BSFurnitureMarkerSaveStruct_BeforeVersion125 {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor14ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x14) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_InitialSetup_BSFurnitureMarkerSaveStruct_BeforeVersion125

// @f4 0x14031a000
namespace ns_BSTArray_char_BSScrapArrayAllocator_Insert {
class BSScrapArrayAllocator {
public:
    void* scrapHeap;
    void* items;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

class ByteArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_char_BSScrapArrayAllocator_Insert(ByteArray* array, uint32_t position, const uint8_t* value)
{
    ScrapArrayAllocatorFunctor allocator(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, allocator, static_cast<void**>(array->items),
                                  array->capacity, position, 1);
    if (inserted)
    {
        uint8_t* slot = static_cast<uint8_t*>(array->items) + position;
        if (slot)
            *slot = *value;
    }
    return inserted;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_Insert

// @f4 0x14031a070
namespace ns_BSTArray_char_BSScrapArrayAllocator_InsertUninitialized {
uint64_t BSTArrayBase_InsertUninitialized(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

uint64_t BSTArray_char_BSScrapArrayAllocator_InsertUninitialized(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    const uint64_t callResult1 = BSTArrayBase_InsertUninitialized((arg1 + 0x18), reinterpret_cast<uintptr_t>(&localState1), value2, value1, static_cast<uint32_t>(arg2), 1);
    return callResult1;
}
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x14031a0b0
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_MoveItems {
struct TESFurniture_EntryPointData;  // TESFurniture::EntryPointData

// BSTArray<TESFurniture::EntryPointData, BSTArrayHeapAllocator>
struct TESFurniture_EntryPointDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void TESFurniture_EntryPointDataArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(TESFurniture::EntryPointData) */);
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_MoveItems

// @f4 0x14031a0e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESFurniture {
void BSTScatterTableKernel_NoOpFunctor_TESFurniture()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESFurniture

// @f4 0x14031a0f0
namespace ns_BSFurnitureMarker_QActorMustHaveKeyword {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSFurnitureMarker_QActorMustHaveKeyword(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BSFurnitureMarker_QActorMustHaveKeyword

// @f4 0x14031a100
namespace ns_TESFurniture_QAttachParents {
void* TESFurniture_QAttachParents(void* object)
{
    return static_cast<char*>(object) + 0x160;
}
}   // namespace ns_TESFurniture_QAttachParents

// @f4 0x14031a110
namespace ns_PlayerCharacter_QDaysInJail {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    long long unka08;
    long long unka10;
    long long unka18;
    long long unka20;
    long long unka28;
    unsigned int unka30;
};

unsigned int PlayerCharacter_QDaysInJail(C* self)
{
    return self->unka30;
}
}   // namespace ns_PlayerCharacter_QDaysInJail

// @f4 0x14031a120
namespace ns_BGSMod_Property_Bridge_Entry_QDisplayName {
// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    void* value;
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    void* BGSMod_Property_Bridge_Entry_QDisplayName() const;
};

// The part's value, or null when there is no part.
void* Owner::BGSMod_Property_Bridge_Entry_QDisplayName() const
{
    return part ? part->value : 0;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_QDisplayName

// @f4 0x14031a130
namespace ns_BGSMod_Property_Bridge_Entry_QDisplayNameGS {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* BGSMod_Property_Bridge_Entry_QDisplayNameGS(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_QDisplayNameGS

// @f4 0x14031a140
namespace ns_BGSMod_Property_Bridge_Entry_QDisplayScale {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x8.  src: reasoned name
struct Part {
    char unknown000[0x8];
    float value;
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    float BGSMod_Property_Bridge_Entry_QDisplayScale() const;
};

// The part's value, or the default when there is no part.
float Owner::BGSMod_Property_Bridge_Entry_QDisplayScale() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_QDisplayScale

// @f4 0x14031a160
namespace ns_TESFurniture_QDropStaticAvoidNode {
struct Obj {
    char m_pad_0x0[0x17c];
    unsigned m_value;
};

unsigned TESFurniture_QDropStaticAvoidNode(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace ns_TESFurniture_QDropStaticAvoidNode

// @f4 0x14031a170
namespace ns_PlayerCharacter_QEscaping {
// Reasoned: the top bit of the flag byte at 0xdfc.
struct PlayerCharacter_QEscaping_Object
{
    uint8_t PlayerCharacter_QEscaping() const;

    uint8_t unk000[0xdfc];
    uint8_t unkLow : 7; // 0xdfc
    uint8_t top : 1;    // bit 7
};

uint8_t PlayerCharacter_QEscaping_Object::PlayerCharacter_QEscaping() const
{
    return top;
}
}   // namespace ns_PlayerCharacter_QEscaping

// @f4 0x14031a180
namespace ns_BGSMod_Property_Bridge_Entry_QHigherIsBad {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int BGSMod_Property_Bridge_Entry_QHigherIsBad(UnkObject* self) {
    return self->unk28;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_QHigherIsBad

// @f4 0x14031a190
namespace ns_BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QKey {
// Returns the pointer it is given, unchanged.
void* BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QKey(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QKey

// @f4 0x14031a1a0
namespace ns_BSTScatterTableEntry_QKey_TESFurniture {
// Returns the object itself.
void* BSTScatterTableEntry_QKey_TESFurniture(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_QKey_TESFurniture

// @f4 0x14031a1b0
namespace ns_BGSMod_Property_Bridge_Entry_QName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BGSMod_Property_Bridge_Entry_QName(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_QName

// @f4 0x14031a1c0
namespace ns_TESFurniture_QPlayAnimWhenFull {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt17FBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[383]) & 0x1;
}
}   // namespace ns_TESFurniture_QPlayAnimWhenFull

// @f4 0x14031a1d0
namespace ns_BGSMod_Attachment_Mod_QPriority {
// movzx eax, byte ptr [rcx + 0xc5]. // src: reasoned name

unsigned char BGSMod_Attachment_Mod_QPriority(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc5);
}
}   // namespace ns_BGSMod_Attachment_Mod_QPriority

// @f4 0x14031a1e0
namespace ns_BGSMod_Attachment_Mod_QTarget {
// movzx eax, byte ptr [rcx + 0xc2]. // src: reasoned name

unsigned char BGSMod_Attachment_Mod_QTarget(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xc2);
}
}   // namespace ns_BGSMod_Attachment_Mod_QTarget

// @f4 0x14031a1f0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESFurniture {
// src: reasoned name

extern unsigned char BSTScatterTableKernel_deadbeef_TESFurniture[];

void* BSTScatterTableKernel_QTerminatorAddr_TESFurniture()
{
    return BSTScatterTableKernel_deadbeef_TESFurniture;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_TESFurniture

// @f4 0x14031a200
namespace ns_BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QValue {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_TESFurniture_TESContainer_QValue

// @f4 0x14031a210
namespace ns_BSTScatterTableEntry_QValue_TESFurniture {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_TESFurniture(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_TESFurniture

// @f4 0x14031a220
namespace ns_TESFurniture_QWorkbenchType {
int32_t TESFurniture_QWorkbenchType(const void* self)
{
    return *reinterpret_cast<const int8_t*>(static_cast<const unsigned char*>(self) + 0x178);
}
}   // namespace ns_TESFurniture_QWorkbenchType

// @f4 0x14031a230
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_TESFurniture {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_BSTScatterTableHeapAllocator(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void BSTScatterTableBase_Rehash_TESFurniture(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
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
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_BSTScatterTableHeapAllocator(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_TESFurniture
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14031a340
namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Remove {
void BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_TESFurniture_EntryPointData_BSTArrayHeapAllocator_Remove

// @f4 0x14031a3a0
namespace ns_BSTHashMapBase_Remove_TESFurniture {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_TESFurniture(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_TESFurniture

// @f4 0x14031a3f0
namespace ns_BSTScatterTableKernel_Remove_TESFurniture {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_TESFurniture(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESFurniture

// @f4 0x14031a410
namespace ns_BSTScatterTableBase_RemoveImpl_TESFurniture {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void BSCRC32_GenerateCRC_uint64(unsigned* hashOut, const char* name, int flags);
extern void BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName(HashedNameTable* table, const char** name)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, *name, 0);
    bool inserted;
    BSTScatterTableKernel_ConditionalRemoveAt_TESFurniture(table, table->buckets, hash, name, &inserted);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESFurniture

// @f4 0x14031a490
namespace ns_BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESFurniture(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_BSTScatterTableHeapAllocator(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESFurniture(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_BSTScatterTableHeapAllocator

// @f4 0x14031a5e0
namespace ns_BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESFurniture(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFurniture_TESContainer_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESFurniture(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFurniture_TESContainer_BSTScatterTableHeapAllocator

// @f4 0x14031a6a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetSize {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14031a6a0 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the size, 0x20, and the destructor; its members are not used here); a private stand-in until
// include/ has it
class BSFurnitureMarker
{
public:
    ~BSFurnitureMarker() {}

private:
    uint8_t unknown000[0x20];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and DestructItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<BSFurnitureMarker, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(BSFurnitureMarker));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(BSFurnitureMarker));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_BSFurnitureMarker_BSTArrayHeapAllocator_SetSize
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1429c3650
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture

// @f4 0x1429c3680
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESFurniture {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESFurniture(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESFurniture

// @f4 0x1429c3690
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESFurniture {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESFurniture

// @f4 0x1429c36e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture

// @f4 0x1429c36f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture

// @f4 0x1429c3700
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture

// @f4 0x1429c3710
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture

// @f4 0x1429c3720
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture

// @f4 0x1429c3730
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture

// @f4 0x1429c3740
namespace ns_init_AllFurnitureContainersMap {
extern uint8_t atexit_AllFurnitureContainersMap;
void* atexit_atonexit(void*);

void* init_AllFurnitureContainersMap(void) {
    return atexit_atonexit(&atexit_AllFurnitureContainersMap);
}
}   // namespace ns_init_AllFurnitureContainersMap

// @f4 0x1429c3750
namespace ns_init_CantWaitKeyword_DO {
extern unsigned char CantWaitKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_CantWaitKeyword_DO();

void init_CantWaitKeyword_DO()
{
    BGSDefaultObject_ctor(CantWaitKeyword_DO, "FurnitureCantWaitKeyword_DO", 4, "Keyword to indicate furniture in which an actor can't pass time.");
    atexit_atonexit(atexit_CantWaitKeyword_DO);
}
}   // namespace ns_init_CantWaitKeyword_DO

// @f4 0x1429c3790
namespace ns_init_DEG_15_TESFurniture {
extern float DEG_1_TESFurniture;
extern float real_41700000;
extern float DEG_15_TESFurniture;

void init_DEG_15_TESFurniture()
{
	DEG_15_TESFurniture = real_41700000 * DEG_1_TESFurniture;
}
}   // namespace ns_init_DEG_15_TESFurniture

// @f4 0x1429c37b0
namespace ns_init_DEG_1_TESFurniture {
extern float DEG_TO_RAD_TESFurniture;
extern float DEG_1_TESFurniture;

void init_DEG_1_TESFurniture()
{
    DEG_1_TESFurniture = DEG_TO_RAD_TESFurniture;
}
}   // namespace ns_init_DEG_1_TESFurniture

// @f4 0x1429c37d0
namespace ns_init_DetectWhileSleepingKeywordDO_SC {
extern unsigned char DetectWhileSleepingKeywordDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_DetectWhileSleepingKeywordDO_SC();

void init_DetectWhileSleepingKeywordDO_SC()
{
    BGSDefaultObject_ctor(DetectWhileSleepingKeywordDO_SC, "DetectWhileSleepingKeyword_DO", 4, "Keyword to indicate sleep furniture in which an actor should still do detection.");
    atexit_atonexit(atexit_DetectWhileSleepingKeywordDO_SC);
}
}   // namespace ns_init_DetectWhileSleepingKeywordDO_SC

// @f4 0x1429c3810
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESFurniture {
extern unsigned char EmptyIdentifierSC_TESFurniture[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESFurniture()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESFurniture, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESFurniture

// @f4 0x1429c3820
namespace ns_init_FURNregister {
extern unsigned char FURNregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsFURN();

void init_FURNregister()
{
    RegisterComponentAccessFunction_ctor(FURNregister, 0x2a, GetComponentsFURN);
}
}   // namespace ns_init_FURNregister

// @f4 0x1429c3840
namespace ns_init_FurnitureAllowPerspectiveSwitchAfterSitting_DO {
extern unsigned char FurnitureAllowPerspectiveSwitchAfterSitting_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FurnitureAllowPerspectiveSwitchAfterSitting_DO();

void init_FurnitureAllowPerspectiveSwitchAfterSitting_DO()
{
    BGSDefaultObject_ctor(FurnitureAllowPerspectiveSwitchAfterSitting_DO, "FurnitureAllowPerspectiveSwitchAfterSitting_DO", 4, "Furnitures with this keyword will allow perspective switching, even if the furniture is marked as 1st/3rd Only");
    atexit_atonexit(atexit_FurnitureAllowPerspectiveSwitchAfterSitting_DO);
}
}   // namespace ns_init_FurnitureAllowPerspectiveSwitchAfterSitting_DO

// @f4 0x1429c3880
namespace ns_init_FurnitureFullAction {
extern unsigned char FurnitureFullAction[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FurnitureFullAction();

void init_FurnitureFullAction()
{
    BGSDefaultObject_ctor(FurnitureFullAction, "FurnitureFullAction_DO", 6, "Action sent when a piece of furniture is full and has the play anim when full flag set.");
    atexit_atonexit(atexit_FurnitureFullAction);
}
}   // namespace ns_init_FurnitureFullAction

// @f4 0x1429c38c0
namespace ns_init_FurnitureNoLongerFullAction {
extern unsigned char FurnitureNoLongerFullAction[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_FurnitureNoLongerFullAction();

void init_FurnitureNoLongerFullAction()
{
    BGSDefaultObject_ctor(FurnitureNoLongerFullAction, "FurnitureNoLongerFullAction_DO", 6, "Action sent when a piece of furniture, with the play anim when full flag set, was full but one actor is exiting.");
    atexit_atonexit(atexit_FurnitureNoLongerFullAction);
}
}   // namespace ns_init_FurnitureNoLongerFullAction

// @f4 0x1429c3900
namespace ns_init_IgnoreWorkbenchData_DO {
extern unsigned char IgnoreWorkbenchData_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IgnoreWorkbenchData_DO();

void init_IgnoreWorkbenchData_DO()
{
    BGSDefaultObject_ctor(IgnoreWorkbenchData_DO, "IgnoreWorkbenchDataKeyword_DO", 4, "Keyword to make the game ignore the workbench data on a furniture.");
    atexit_atonexit(atexit_IgnoreWorkbenchData_DO);
}
}   // namespace ns_init_IgnoreWorkbenchData_DO

// @f4 0x1429c3940
namespace ns_init_IsSleepFurnitureKeyword_S {
extern unsigned char IsSleepFurnitureKeyword_S[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_IsSleepFurnitureKeyword_S();

void init_IsSleepFurnitureKeyword_S()
{
    BGSDefaultObject_ctor(IsSleepFurnitureKeyword_S, "IsSleepFurniture_DO", 4, "Keyword applied to furniture to determine it's a sleep furniture.");
    atexit_atonexit(atexit_IsSleepFurnitureKeyword_S);
}
}   // namespace ns_init_IsSleepFurnitureKeyword_S

// @f4 0x1429c3980
namespace ns_init_KeywordCanUseThisFurnitureForCombatDO_SC {
extern unsigned char KeywordCanUseThisFurnitureForCombatDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordCanUseThisFurnitureForCombatDO_SC();

void init_KeywordCanUseThisFurnitureForCombatDO_SC()
{
    BGSDefaultObject_ctor(KeywordCanUseThisFurnitureForCombatDO_SC, "CanUseThisFurnitureForCombat_DO", 4, "The keyword to add to furniture to allow people to use it while in combat.");
    atexit_atonexit(atexit_KeywordCanUseThisFurnitureForCombatDO_SC);
}
}   // namespace ns_init_KeywordCanUseThisFurnitureForCombatDO_SC

// @f4 0x1429c39c0
namespace ns_init_KeywordFurnitureThirdPersonOnlyDO_SC {
extern unsigned char KeywordFurnitureThirdPersonOnlyDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordFurnitureThirdPersonOnlyDO_SC();

void init_KeywordFurnitureThirdPersonOnlyDO_SC()
{
    BGSDefaultObject_ctor(KeywordFurnitureThirdPersonOnlyDO_SC, "FurnitureThirdPersonOnly_DO", 4, "The keyword to add to furniture to force it to be 3rd person only.");
    atexit_atonexit(atexit_KeywordFurnitureThirdPersonOnlyDO_SC);
}
}   // namespace ns_init_KeywordFurnitureThirdPersonOnlyDO_SC

// @f4 0x1429c3a00
namespace ns_init_KeywordPlayerShouldPathToFurnitureDO_SC {
extern unsigned char KeywordPlayerShouldPathToFurnitureDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_KeywordPlayerShouldPathToFurnitureDO_SC();

void init_KeywordPlayerShouldPathToFurnitureDO_SC()
{
    BGSDefaultObject_ctor(KeywordPlayerShouldPathToFurnitureDO_SC, "PlayerShouldPathToFurniture_DO", 4, "The keyword to add to furniture to have the player path to it rather than pop instantly.");
    atexit_atonexit(atexit_KeywordPlayerShouldPathToFurnitureDO_SC);
}
}   // namespace ns_init_KeywordPlayerShouldPathToFurnitureDO_SC

// @f4 0x1429c3a40
namespace ns_init_LinkedWorkbenchContainer_DO {
extern unsigned char LinkedWorkbenchContainer_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_LinkedWorkbenchContainer_DO();

void init_LinkedWorkbenchContainer_DO()
{
    BGSDefaultObject_ctor(LinkedWorkbenchContainer_DO, "LinkedWorkbenchContainer_DO", 4, "The container we should use in addition to this workbench's container as an item source.");
    atexit_atonexit(atexit_LinkedWorkbenchContainer_DO);
}
}   // namespace ns_init_LinkedWorkbenchContainer_DO

// @f4 0x1429c3a80
namespace ns_init_WorkbenchChemlabKeyword_DO {
struct DefaultObject;
// The global BGSDefaultObject and its at-exit destructor.
extern DefaultObject WorkbenchChemlabKeyword_DO;
void atexit_WorkbenchChemlabKeyword_DO();
// BGSDefaultObject constructor (name, form type, description).
void BGSDefaultObject_ctor(DefaultObject* object, const char* name, uint8_t formType, const char* description);
int atexit_atonexit(void (*function)());

// src: string "WorkbenchChemlabKeyword_DO" - static initializer of that default object.
void init_WorkbenchChemlabKeyword_DO()
{
    BGSDefaultObject_ctor(&WorkbenchChemlabKeyword_DO, "WorkbenchChemlabKeyword_DO", 4, "Keyword indicating a workbench used for making chems.");
    atexit_atonexit(atexit_WorkbenchChemlabKeyword_DO);
}
}   // namespace ns_init_WorkbenchChemlabKeyword_DO

// @f4 0x1429c3ac0
namespace ns_init_WorkbenchCookingKeyword_DO {
extern unsigned char WorkbenchCookingKeyword_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_WorkbenchCookingKeyword_DO();

void init_WorkbenchCookingKeyword_DO()
{
    BGSDefaultObject_ctor(WorkbenchCookingKeyword_DO, "WorkbenchCookingKeyword_DO", 4, "Keyword indicating a workbench used for cooking food.");
    atexit_atonexit(atexit_WorkbenchCookingKeyword_DO);
}
}   // namespace ns_init_WorkbenchCookingKeyword_DO

// @f4 0x1429c3c20
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFurniture {
extern float fHk2BSScaleSC_TESFurniture;
extern float fBS2HkScaleSC_TESFurniture;

float init_bhkConvert_fBS2HkScaleSC_TESFurniture()
{
    fBS2HkScaleSC_TESFurniture = 1.0f / fHk2BSScaleSC_TESFurniture;
    return 1.0f / fHk2BSScaleSC_TESFurniture;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESFurniture

// @f4 0x1429c3c40
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFurniture {
extern float DEG_15_TESFurniture;
extern float fMaxAngleToConsiderForwardC_TESFurniture;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFurniture()
{
    fMaxAngleToConsiderForwardC_TESFurniture = DEG_15_TESFurniture;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESFurniture

// @f4 0x1429c3c60
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFurniture {
extern float DEG_15_TESFurniture;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFurniture;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFurniture()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFurniture = DEG_15_TESFurniture;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESFurniture

// @f4 0x1429c3c80
namespace ns_init_Movement_Constants_fSmallAngleS_TESFurniture {
extern float DEG_1_TESFurniture;
extern float fSmallAngleS_TESFurniture;

void init_Movement_Constants_fSmallAngleS_TESFurniture()
{
    fSmallAngleS_TESFurniture = DEG_1_TESFurniture;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESFurniture

// @f4 0x1429c3ca0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFurniture {
extern float DEG_1_TESFurniture;
extern float fSmallAngleSpeedS_TESFurniture;

void init_Movement_Constants_fSmallAngleSpeedS_TESFurniture()
{
    fSmallAngleSpeedS_TESFurniture = DEG_1_TESFurniture;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESFurniture

// @f4 0x1429c3cc0
namespace ns_init_sFurnitureFactory {
extern unsigned char ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_vftable[];
extern unsigned char FurnitureBridgeInstance[];
extern void* sFurnitureFactory;
extern void* sFurnitureFactory_pBridge;
void IFormFactory_RegisterFormFactory(unsigned char, void*);
void atexit_atonexit(void (*)());
void atexit_sFurnitureFactory();

void init_sFurnitureFactory()
{
    IFormFactory_RegisterFormFactory(0x2a, &sFurnitureFactory);
    sFurnitureFactory = ConcreteBoundObjectFormFactory_TESFurniture_42_22_3_vftable;
    sFurnitureFactory_pBridge = FurnitureBridgeInstance;
    atexit_atonexit(atexit_sFurnitureFactory);
}
}   // namespace ns_init_sFurnitureFactory

// @f4 0x1429c3d00
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFurniture {
extern "C" float fBS2HkScaleSC_TESFurniture;
extern "C" float vBS2HkScaleSC_TESFurniture;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESFurniture;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESFurniture;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESFurniture()
{
    float v = fBS2HkScaleSC_TESFurniture;
    vBS2HkScaleSC_TESFurniture = v;
    vBS2HkScaleSC_m128_f32_1_TESFurniture = v;
    vBS2HkScaleSC_m128_f32_2_TESFurniture = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESFurniture

// @f4 0x1429c3d30
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESFurniture {
extern "C" float fHk2BSScaleSC_TESFurniture;
extern "C" float vHk2BSScaleSC_TESFurniture;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESFurniture;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESFurniture;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESFurniture()
{
    float v = fHk2BSScaleSC_TESFurniture;
    vHk2BSScaleSC_TESFurniture = v;
    vHk2BSScaleSC_m128_f32_1_TESFurniture = v;
    vHk2BSScaleSC_m128_f32_2_TESFurniture = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESFurniture

// @f4 0x142b63de0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESFurniture

// @f4 0x142b63e40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESFurniture

// @f4 0x142b63e50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_TESFurniture

// @f4 0x142b63e60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESFurniture

// @f4 0x142b63e70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TESFurniture

// @f4 0x142b63e80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_TESFurniture

// @f4 0x142b63e90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESFurniture

// @f4 0x142b63ea0
namespace ns_atexit_AllFurnitureContainersMap {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllFurnitureContainersMap_at_8;
void BSTScatterTableBase_dtor_TESFurniture(void *object);

void atexit_AllFurnitureContainersMap() { BSTScatterTableBase_dtor_TESFurniture(&AllFurnitureContainersMap_at_8); }
}   // namespace ns_atexit_AllFurnitureContainersMap

// @f4 0x142b63eb0
namespace ns_atexit_CantWaitKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CantWaitKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_CantWaitKeyword_DO() { BGSDefaultObject_dtor(&CantWaitKeyword_DO); }
}   // namespace ns_atexit_CantWaitKeyword_DO

// @f4 0x142b63ec0
namespace ns_atexit_DetectWhileSleepingKeywordDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DetectWhileSleepingKeywordDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_DetectWhileSleepingKeywordDO_SC() { BGSDefaultObject_dtor(&DetectWhileSleepingKeywordDO_SC); }
}   // namespace ns_atexit_DetectWhileSleepingKeywordDO_SC

// @f4 0x142b63ed0
namespace ns_atexit_FurnitureAllowPerspectiveSwitchAfterSitting_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureAllowPerspectiveSwitchAfterSitting_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_FurnitureAllowPerspectiveSwitchAfterSitting_DO() { BGSDefaultObject_dtor(&FurnitureAllowPerspectiveSwitchAfterSitting_DO); }
}   // namespace ns_atexit_FurnitureAllowPerspectiveSwitchAfterSitting_DO

// @f4 0x142b63ee0
namespace ns_atexit_FurnitureFullAction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureFullAction;
void BGSDefaultObject_dtor(void *object);

void atexit_FurnitureFullAction() { BGSDefaultObject_dtor(&FurnitureFullAction); }
}   // namespace ns_atexit_FurnitureFullAction

// @f4 0x142b63ef0
namespace ns_atexit_FurnitureNoLongerFullAction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FurnitureNoLongerFullAction;
void BGSDefaultObject_dtor(void *object);

void atexit_FurnitureNoLongerFullAction() { BGSDefaultObject_dtor(&FurnitureNoLongerFullAction); }
}   // namespace ns_atexit_FurnitureNoLongerFullAction

// @f4 0x142b63f00
namespace ns_atexit_IgnoreWorkbenchData_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IgnoreWorkbenchData_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_IgnoreWorkbenchData_DO() { BGSDefaultObject_dtor(&IgnoreWorkbenchData_DO); }
}   // namespace ns_atexit_IgnoreWorkbenchData_DO

// @f4 0x142b63f10
namespace ns_atexit_IsSleepFurnitureKeyword_S {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsSleepFurnitureKeyword_S;
void BGSDefaultObject_dtor(void *object);

void atexit_IsSleepFurnitureKeyword_S() { BGSDefaultObject_dtor(&IsSleepFurnitureKeyword_S); }
}   // namespace ns_atexit_IsSleepFurnitureKeyword_S

// @f4 0x142b63f20
namespace ns_atexit_KeywordCanUseThisFurnitureForCombatDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordCanUseThisFurnitureForCombatDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordCanUseThisFurnitureForCombatDO_SC() { BGSDefaultObject_dtor(&KeywordCanUseThisFurnitureForCombatDO_SC); }
}   // namespace ns_atexit_KeywordCanUseThisFurnitureForCombatDO_SC

// @f4 0x142b63f30
namespace ns_atexit_KeywordFurnitureThirdPersonOnlyDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordFurnitureThirdPersonOnlyDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordFurnitureThirdPersonOnlyDO_SC() { BGSDefaultObject_dtor(&KeywordFurnitureThirdPersonOnlyDO_SC); }
}   // namespace ns_atexit_KeywordFurnitureThirdPersonOnlyDO_SC

// @f4 0x142b63f40
namespace ns_atexit_KeywordPlayerShouldPathToFurnitureDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordPlayerShouldPathToFurnitureDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordPlayerShouldPathToFurnitureDO_SC() { BGSDefaultObject_dtor(&KeywordPlayerShouldPathToFurnitureDO_SC); }
}   // namespace ns_atexit_KeywordPlayerShouldPathToFurnitureDO_SC

// @f4 0x142b63f50
namespace ns_atexit_LinkedWorkbenchContainer_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LinkedWorkbenchContainer_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_LinkedWorkbenchContainer_DO() { BGSDefaultObject_dtor(&LinkedWorkbenchContainer_DO); }
}   // namespace ns_atexit_LinkedWorkbenchContainer_DO

// @f4 0x142b63f60
namespace ns_atexit_WorkbenchChemlabKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchChemlabKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkbenchChemlabKeyword_DO() { BGSDefaultObject_dtor(&WorkbenchChemlabKeyword_DO); }
}   // namespace ns_atexit_WorkbenchChemlabKeyword_DO

// @f4 0x142b63f70
namespace ns_atexit_WorkbenchCookingKeyword_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WorkbenchCookingKeyword_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_WorkbenchCookingKeyword_DO() { BGSDefaultObject_dtor(&WorkbenchCookingKeyword_DO); }
}   // namespace ns_atexit_WorkbenchCookingKeyword_DO
