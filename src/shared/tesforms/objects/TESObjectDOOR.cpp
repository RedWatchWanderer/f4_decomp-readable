// Functions of shared/tesforms/objects/TESObjectDOOR in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"

// @f4 0x14033ac40
namespace ns_lambda_3763db3e_ctor_TESObjectDOOR {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_TESObjectDOOR(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_TESObjectDOOR

// @f4 0x14033ac60
namespace ns_lambda_3763db3e_operator_call_TESObjectDOOR {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_TESObjectDOOR(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_TESObjectDOOR(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_TESObjectDOOR

// @f4 0x14033aca0
namespace ns_lambda_3917b636_ctor_TESObjectDOOR {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_TESObjectDOOR(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_TESObjectDOOR

// @f4 0x14033acb0
namespace ns_lambda_3917b636_operator_call_TESObjectDOOR {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_TESObjectDOOR(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESObjectDOOR

// @f4 0x14033ad00
namespace ns_lambda_4b841932_operator_call_TESObjectDOOR {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_TESObjectDOOR(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESObjectDOOR

// @f4 0x14033ad70
namespace ns_lambda_b4f61d57_operator_call_TESObjectDOOR {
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

int lambda_b4f61d57_operator_call_TESObjectDOOR(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace ns_lambda_b4f61d57_operator_call_TESObjectDOOR

// @f4 0x14033add0
namespace ns_lambda_8070c6ed_operator_call_TESObjectDOOR {
struct Item;

// Item test; slot 4 reports whether an item passes.
class ItemCheck
{
public:
    virtual void Function00();
    virtual void Function01();
    virtual void Function02();
    virtual void Function03();
    virtual bool Passes(Item* item);
};

// Visitor that folds an item check over every item into one result.
struct AllItemsPassVisitor
{
    bool* result;      // 0x00
    ItemCheck* check;  // 0x08

    int lambda_8070c6ed_operator_call_TESObjectDOOR(void* unused, Item* item);
};

// Clears the result when an item fails; always continues the visit.
int AllItemsPassVisitor::lambda_8070c6ed_operator_call_TESObjectDOOR(void* unused, Item* item)
{
    if (item)
    {
        *result &= check->Passes(item);
    }
    return 1;
}
}   // namespace ns_lambda_8070c6ed_operator_call_TESObjectDOOR

// @f4 0x14033ae10
namespace ns_DoorLockpick_RegisterSink {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_DoorLockpick_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_RegisterSink(Object* object)
{
    BSTEventSource_DoorLockpick_Event_RegisterSink(DoorLockpick_QEventSource(object), object);
}
}   // namespace ns_DoorLockpick_RegisterSink

// @f4 0x14033ae40
namespace ns_DoorLockpick_UnregisterSink {
struct Object;
struct Owner;
Owner* DoorLockpick_QEventSource(Object* object);
void BSTEventSource_DoorLockpick_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void DoorLockpick_UnregisterSink(Object* object)
{
    BSTEventSource_DoorLockpick_Event_UnregisterSink(DoorLockpick_QEventSource(object), object);
}
}   // namespace ns_DoorLockpick_UnregisterSink

// @f4 0x14033ae70
namespace ns_TESObjectDOOR_ctor {
uint64_t TESBoundAnimObject_ctor();
uint64_t BGSLocalizedString_ctor_void(uint64_t);
uint64_t BGSModelMaterialSwap_ctor(uint64_t);
uint64_t BGSDestructibleObjectForm_ctor(uint64_t);
uint64_t BGSKeywordForm_ctor(uint64_t);
uint64_t BGSNativeTerminalForm_ctor(uint64_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

extern unsigned char TESFullName_vftable_2[];
extern unsigned char BGSOpenCloseForm_vftable[];
extern unsigned char TESObjectDOOR_vftable[];
extern unsigned char TESObjectDOOR_vftable_2[];
extern unsigned char TESObjectDOOR_vftable_3[];
extern unsigned char TESObjectDOOR_vftable_4[];
extern unsigned char TESObjectDOOR_vftable_5[];
extern unsigned char TESObjectDOOR_vftable_6[];
extern unsigned char TESObjectDOOR_vftable_7[];
extern unsigned char TESObjectDOOR_vftable_8[];

uint64_t TESObjectDOOR_ctor(uint64_t arg1)
{
    TESBoundAnimObject_ctor();
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(TESFullName_vftable_2);
    BGSLocalizedString_ctor_void(arg1 + 0x70);
    BGSModelMaterialSwap_ctor(arg1 + 0x78);
    BGSDestructibleObjectForm_ctor(arg1 + 0xb8);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(BGSOpenCloseForm_vftable);
    BGSKeywordForm_ctor(arg1 + 0xd0);
    BGSNativeTerminalForm_ctor(arg1 + 0xf0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x68) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x78) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_3);
    *reinterpret_cast<uint64_t*>(arg1 + 0xb8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_4);
    *reinterpret_cast<uint64_t*>(arg1 + 0xc8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_5);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd0) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_6);
    *reinterpret_cast<uint64_t*>(arg1 + 0xd8) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_7);
    *reinterpret_cast<uint64_t*>(arg1 + 0xf0) = reinterpret_cast<uintptr_t>(TESObjectDOOR_vftable_8);
    BGSLocalizedString_ctor_void(arg1 + 0x108);
    BGSLocalizedString_ctor_void(arg1 + 0x110);
    BSTArrayHeapAllocator_ctor(arg1 + 0x138);
    BSTArrayBase_ctor(arg1 + 0x148);
    *reinterpret_cast<uint64_t*>(arg1 + 0x118) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x120) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x128) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x130) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = 0x20;
    return arg1;
}
}   // namespace ns_TESObjectDOOR_ctor

// @f4 0x14033afc0
namespace ns_TESObjectDOOR_dtor {
extern uint8_t BaseFormComponent_vftable[];
extern uint8_t BGSOpenCloseForm_vftable[];
extern uint8_t TESObjectDOOR_vftable[];
extern uint8_t TESObjectDOOR_vftable_2[];
extern uint8_t TESObjectDOOR_vftable_3[];
extern uint8_t TESObjectDOOR_vftable_4[];
extern uint8_t TESObjectDOOR_vftable_5[];
extern uint8_t TESObjectDOOR_vftable_6[];
extern uint8_t TESObjectDOOR_vftable_7[];
extern uint8_t TESObjectDOOR_vftable_8[];
extern void BGSModelMaterialSwap_dtor(uint64_t);
extern void BGSDestructibleObjectForm_dtor(uint64_t);
extern void BGSKeywordForm_dtor(uint64_t);
extern void TESBoundAnimObject_dtor(uint64_t);
extern void TESObjectDOOR_ClearData(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void BSFixedStringCS_dtor(uint64_t);

void TESObjectDOOR_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable);
  argument1[0xd] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_2);
  argument1[0xf] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_3);
  argument1[0x17] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_4);
  argument1[0x19] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_5);
  argument1[0x1a] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_6);
  argument1[0x1b] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_7);
  argument1[0x1e] = reinterpret_cast<uint64_t>(TESObjectDOOR_vftable_8);
  TESObjectDOOR_ClearData();
  if (argument1[0x27] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x27));
    *(uint32_t *)(argument1 + 0x29) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x29));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x27));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0x22));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0x21));
  argument1[0x1e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSKeywordForm_dtor((uint64_t)(argument1 + 0x1a));
  argument1[0x19] = reinterpret_cast<uint64_t>(BGSOpenCloseForm_vftable);
  BGSDestructibleObjectForm_dtor((uint64_t)(argument1 + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(argument1 + 0xf));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESBoundAnimObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_TESObjectDOOR_dtor

// @f4 0x14033b110
namespace ns_TESObjectDOOR_InitializeData {
// Sets a door form's data to its defaults: no sounds, no flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
class BGSSoundDescriptorForm;

// src: RTTI (TESObjectDOOR)
class TESObjectDOOR
{
public:
    void InitializeData();

    unsigned char unknown000[0x118];
    BGSSoundDescriptorForm* openSound;
    BGSSoundDescriptorForm* closeSound;
    BGSSoundDescriptorForm* loopSound;
    int8_t flags;
};

void TESObjectDOOR::InitializeData()
{
    openSound = 0;
    closeSound = 0;
    loopSound = 0;
    flags = 0;
}
}   // namespace ns_TESObjectDOOR_InitializeData

// @f4 0x14033b250
namespace ns_TESObjectDOOR_Load {
extern void* BSTArrayBase_IAllocatorFunctor_vftable[];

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

struct BoundDoor : ObjectForm { char boundData[0x48]; };
struct Destructible { void** dispatch; void* data; void* flags; };
struct DestinationArray : BSTArrayHeapAllocator, BSTArrayBase
{

};

struct Door : BoundDoor, FullNameComponent, ModelComponent, Destructible
{
    char keywordData[0x28];
    uint64_t terminal;
    uint64_t openingState;
    const char* openText;
    const char* closeText;
    uint64_t openSound, closeSound, loopSound;
    unsigned char flags;
    DestinationArray destinations;
    bool TESObjectDOOR_Load(PluginFile*);
};
extern __declspec(thread) int32_t etMemContextS_2;
unsigned char TESFile_GetTESForm(PluginFile*);
void BGSLocalizedString_LoadChunk(void*,PluginFile*);
void BGSKeywordForm_Load(void*,PluginFile*);
void BGSDestructibleObjectForm_LoadChunk(Destructible*,PluginFile*);
void TESForm_LoadForm(Door*, PluginFile*);
void TESForm_SetInitialized(Door*, bool);
int32_t TESFile_GetTESChunk(PluginFile*);
bool TESFile_NextChunk(PluginFile*);
bool TESFile_GetChunkData_void_u_int(PluginFile*, void*, uint32_t);
void TESForm_LoadVMData(Door*, PluginFile*);
void TESModel_LoadModelChunk(ModelComponent*, PluginFile*);
void MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(ScratchChunk*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(ScratchChunk*);
void TESFullName_LoadFullNameChunk(FullNameComponent*, PluginFile*);
void BGSMod_Template_Items_Load(void*, PluginFile*);
void TESForm_LoadSoundTagComponent(Door*, PluginFile*);
enum SubrecordType
{
    kMODC = 0x43444f4d,
    kMODD = 0x44444f4d,
    kMODL = 0x4c444f4d,
    kMODS = 0x53444f4d,
    kMODT = 0x54444f4d,
    kMOSD = 0x44534f4d,
    kDAMC = 0x434d4144,
    kVMAD = 0x44414d56,
    kEDID = 0x44494445,
    kOBND = 0x444e424f,
    kDSTD = 0x44545344,
    kOBTE = 0x4554424f,
    kFULL = 0x4c4c5546,
    kOBML = 0x4c4d424f,
    kANAM = 0x4d414e41,
    kBNAM = 0x4d414e42,
    kCNAM = 0x4d414e43,
    kFNAM = 0x4d414e46,
    kONAM = 0x4d414e4f,
    kSNAM = 0x4d414e53,
    kTNAM = 0x4d414e54,
    kNTRM = 0x4d52544e,
    kPTRN = 0x4e525450,
    kOBLT = 0x544c424f,
    kSTCP = 0x50435453,
    kDEST = 0x54534544,
    kKSIZ = 0x5a49534b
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

bool Door::TESObjectDOOR_Load(PluginFile* file)
{
    AllocationContext allocation;
    allocation.Enter(98);
    if (TESFile_GetTESForm(file) != 32) {
        allocation.Leave();
        return false;
    }
    TESForm_LoadForm(this, file);
    TESForm_SetInitialized(this, false);

    int32_t chunk = TESFile_GetTESChunk(file);

    typedef void (*ReadComponent)(Door*, PluginFile*);
    typedef void (*SetEditorID)(Door*, const char*);
    typedef void* (*GetObjectTemplate)(Door*);
    while (chunk) {
        switch (chunk) {
        case kVMAD:
            TESForm_LoadVMData(this, file);
            break;
        case kMODC: {
            float colorRemap = 0.0f;
            TESFile_GetChunkData_void_u_int(file, &colorRemap, sizeof(colorRemap));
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
            MemoryManager_AutoScrapBuffer_ctor_u_int64_u_int64(&text, file->chunkSize, 8);
            char* name = static_cast<char*>(text.data);
            TESFile_GetChunkData_void_u_int(file, name, file->chunkSize);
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
            TESFile_GetChunkData_void_u_int(file, &materialSwapID, sizeof(materialSwapID));
            static_cast<ModelComponent*>(this)->colorRemapIndex = materialSwapID;
            break;
        }
        case kSTCP:
            TESForm_LoadSoundTagComponent(this, file);
            break;
        case kPTRN:
            reinterpret_cast<ReadComponent>(ObjectForm::dispatch[45])(this, file);
            break;

        case kANAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_void_u_int(file, &id, sizeof(id));
            closeSound = id;
            break;
        }
        case kBNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_void_u_int(file, &id, sizeof(id));
            loopSound = id;
            break;
        }
        case kSNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_void_u_int(file, &id, sizeof(id));
            openSound = id;
            break;
        }
        case kNTRM: {
            uint32_t id = 0;
            TESFile_GetChunkData_void_u_int(file, &id, sizeof(id));
            terminal = id;
            break;
        }

        case kTNAM: {
            uint32_t id = 0;
            TESFile_GetChunkData_void_u_int(file, &id, sizeof(id));
            uint64_t destination = id;
            DestinationArray& array = destinations;
            uint32_t slot;
            {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
                slot = array.AddUninitialized(allocator, array.capacity, sizeof(destination));
                // Target temporary allocator teardown resets its base dispatch.
                *reinterpret_cast<void***>(&allocator)=BSTArrayBase_IAllocatorFunctor_vftable;
            }
            new (static_cast<uint64_t*>(array.data) + slot) uint64_t(destination);
            break;
        }
        case kFNAM:
            TESFile_GetChunkData_void_u_int(file, &flags, sizeof(flags));
            break;
        case kONAM:
            BGSLocalizedString_LoadChunk(&openText, file);
            break;
        case kCNAM:
            BGSLocalizedString_LoadChunk(&closeText, file);
            break;
        case kDAMC:
        case kDSTD:
        case kDEST:
            BGSDestructibleObjectForm_LoadChunk(static_cast<Destructible*>(this), file);
            break;
        case kKSIZ:
            BGSKeywordForm_Load(keywordData, file);
            break;
        }
        if (!TESFile_NextChunk(file))
            break;
        chunk = TESFile_GetTESChunk(file);
    }

    allocation.Leave();
    return true;
}
}   // namespace ns_TESObjectDOOR_Load

// @f4 0x14033c9b0
namespace ns_TESObjectDOOR_GetActivateText {
struct BSFixedString {
    const char* text;
};

struct BSString {
    uint64_t unk00;
};

struct Door {
    uint8_t unk00[0x108];
    BSFixedString name1;
    BSFixedString name2;
    uint8_t unk118[0x18];
    uint8_t flags;
};

struct Refr {
    uint8_t unk00[0x100];
    void* form;
};

struct DoorTeleport {
    uint64_t unk00;
};

struct LockData {
    uint8_t unk00[0x14];
    uint32_t flag;
    uint8_t unk18[0x58];
    BSFixedString localized;
};

struct Lock {
    uint64_t unk00;
    LockData* data;
    uint8_t flags;
};

struct ExtraLock {
    uint8_t unk00[0x18];
    Lock* lock;
};

struct Actor {
    uint64_t unk00;
};

struct LocalizedName {
    uint64_t unk00;
};

struct BGSLocalizedString {
    uint64_t unk00;
};

struct LockLevelEntry {
    uint64_t unk00;
    const char* label;
};

extern const char* sOpen_uValue_str;
extern const char* sClose_uValue_str;
extern const char* sUnlock_uValue_str;
extern Actor* pPlayer_2;
extern LockLevelEntry* pLockLevelNames[];
extern const char string_150;
extern const char string_151;
extern const char string_145;

bool TESObjectREFR_GetInaccessible(const Refr* refr);
bool BGSLocalizedString_QEmpty(const BSFixedString* str);
const char* BGSLocalizedString_QString(const BSFixedString* str);
DoorTeleport* TESObjectREFR_GetTeleport(const Refr* refr);
ExtraLock* TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(Refr* refr);
Lock* TESObjectREFR_GetLock(const Refr* refr);
bool TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool(Refr* refr, Actor* actor, bool first, bool second);
int REFR_LOCK_GetLockLevel(const Lock* lock, const Refr* refr);
char const* const* ExtraDataList_GetTeleportName(void* form);
void BSFixedStringCS_ctor_BSFixedString(LocalizedName* name, char const* const* strings);
uint32_t BGSLocalizedString_QLength(const LocalizedName* name);
const BGSLocalizedString& DoorTeleportData_GetTeleportCellMapName(const DoorTeleport* teleport);
void BSFixedStringCS_operator_assign_BSFixedString(LocalizedName* name, const BGSLocalizedString& source);
bool REFR_LOCK_IsInaccessible(int level);
bool TESObjectREFR_HasObjectId(Actor* actor, uint32_t flag, bool check);
void BSFixedStringCS_dtor(LocalizedName* name);
uint32_t BGSOpenCloseForm_GetOpenState(Refr* refr);
const char* TESObjectREFR_GetDisplayFullName(Refr* refr);
int BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(BSString* out, const char* format, ...);

bool TESObjectDOOR_GetActivateText(Door* door, Refr* refr, BSString* result)
{
    if (!TESObjectREFR_GetInaccessible(refr)) {
        const char* name1 = BGSLocalizedString_QEmpty(&door->name1)
            ? sOpen_uValue_str
            : BGSLocalizedString_QString(&door->name1);
        const char* name2 = BGSLocalizedString_QEmpty(&door->name2)
            ? sClose_uValue_str
            : BGSLocalizedString_QString(&door->name2);

        DoorTeleport* teleport = TESObjectREFR_GetTeleport(refr);
        ExtraLock* extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(refr);
        Lock* lock;
        if (extraLock) {
            extraLock = TESObjectREFR_GetExtraLock_TESObjectREFR_ExtraData(refr);
            lock = extraLock->lock;
        } else {
            lock = TESObjectREFR_GetLock(refr);
        }

        bool showLock = lock != 0 && (lock->flags & 1) != 0
            && !TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool(refr, pPlayer_2, true, true);
        int lockLevel = lock ? REFR_LOCK_GetLockLevel(lock, refr) : 9;

        if (teleport) {
            if ((door->flags & 0x40) == 0) {
                LocalizedName localizedName;
                BSFixedStringCS_ctor_BSFixedString(&localizedName, ExtraDataList_GetTeleportName(refr->form));
                if (BGSLocalizedString_QLength(&localizedName) == 0)
                    BSFixedStringCS_operator_assign_BSFixedString(&localizedName, DoorTeleportData_GetTeleportCellMapName(teleport));

                if (showLock) {
                    if (REFR_LOCK_IsInaccessible(lockLevel)) {
                        const char* label = pLockLevelNames[lockLevel]->label;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_150,
                            BGSLocalizedString_QString((const BSFixedString *)(&localizedName)), label);
                    } else {
                        const char* lockText;
                        if (lock->data && TESObjectREFR_HasObjectId(pPlayer_2, lock->data->flag, true))
                            lockText = BGSLocalizedString_QString(&lock->data->localized);
                        else
                            lockText = pLockLevelNames[lockLevel]->label;
                        BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_151,
                            BGSLocalizedString_QString((const BSFixedString *)(&localizedName)), sUnlock_uValue_str, lockText);
                    }
                } else {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_145,
                        BGSLocalizedString_QString((const BSFixedString *)(&localizedName)), name1);
                }
                BSFixedStringCS_dtor(&localizedName);
            }
        } else {
            uint32_t kind = BGSOpenCloseForm_GetOpenState(refr);
            if (showLock) {
                if (REFR_LOCK_IsInaccessible(lockLevel)) {
                    const char* label = pLockLevelNames[lockLevel]->label;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_150, TESObjectREFR_GetDisplayFullName(refr), label);
                } else {
                    const char* lockText;
                    if (lock->data && TESObjectREFR_HasObjectId(pPlayer_2, lock->data->flag, true))
                        lockText = BGSLocalizedString_QString(&lock->data->localized);
                    else
                        lockText = pLockLevelNames[lockLevel]->label;
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_151, TESObjectREFR_GetDisplayFullName(refr), sUnlock_uValue_str, lockText);
                }
            } else {
                uint32_t adjustedKind = kind - 1;
                if (adjustedKind > 1) {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_145, TESObjectREFR_GetDisplayFullName(refr), name1);
                } else {
                    BSStringT_char_1_DynamicMemoryManagementPol_SPrintF(result, &string_145, TESObjectREFR_GetDisplayFullName(refr), name2);
                }
            }
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESObjectDOOR_GetActivateText

// @f4 0x14033cd30
#pragma push_macro("ConstructEventSource")
#pragma push_macro("NotifyQuickContainer")
namespace ns_TESObjectDOOR_HandlePlayerTeleport {
class TESObjectREFR;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESObjectDOOR;
class TESWorldSpace {
public:
  bool CantTravelFrom() const;
};
class TESObjectCELL : public TESForm {
public:
  char cellData[0x20];
  unsigned short sCellFlags;
  bool IsInterior() const { return (sCellFlags & 1) != 0; }
};
class DoorTeleportData {
public:
  TESObjectCELL *pTransitionCell;
  unsigned hLinkedDoor;
  NiPoint3 position, rotation;
  unsigned char cFlags;
  TESObjectCELL *GetTeleportCell();
  TESWorldSpace *GetTeleportWorldSpace();
  const NiPoint3 &GetTeleportPosition();
  const NiPoint3 &GetTeleportRotation();
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    long refs = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x88];
  TESObjectCELL *parentCell;
  char transform[0x20];
  TESForm *objectReference;
  bool GetInterior() const;
  TESWorldSpace *GetWorldspace();
  DoorTeleportData *GetTeleport() const;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

extern const NiPoint3 NiPoint3_ZERO_2;
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
struct PLAYER_TARGET_LOC {
  TESWorldSpace *pWorld;
  TESObjectCELL *pInterior;
  DoorTeleportData *pTransitionTel;
  NiPoint3 Location, Angle;
  TESObjectREFR *pWalkThroughDoor;
  void (*pfnArrivalFunc)(__int64);
  __int64 iArrivalFuncData;
  ObjectRefHandle hFurnitureRef, hFastTravelMarker;
  float fFastTravelDist;
  bool bResetWeather, bAllowAutoSave, bPreventLoadMenu, bSkyTransition,
      bIsValid;
  PLAYER_TARGET_LOC() { Reset(); }
  void Reset() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    Location = NiPoint3_ZERO_2;
    Angle = NiPoint3_ZERO_2;
    hFurnitureRef.iBits = BSUntypedPointerHandle_21_5_hNull;
    hFastTravelMarker.iBits = BSUntypedPointerHandle_21_5_hNull;
    fFastTravelDist = 0;
    bResetWeather = false;
    bAllowAutoSave = true;
    bSkyTransition = false;
    bIsValid = false;
    bPreventLoadMenu = false;
  }
};
class AIProcess {
public:
  void SetDoorActivated(ObjectRefHandle, bool);
};
class PlayerCharacter : public TESObjectREFR {
public:
  char actorData[0x218];
  AIProcess *currentProcess;
  char playerData[0xaf4];
  unsigned char bInsideMemoryHUDMode : 1, bXPSyncedWithHUDNotification : 1,
      bTravelUseDoor : 1, bTransporting : 1;
  void HaveFollowersRecheckPackages();
  void RequestPositionPlayer(const PLAYER_TARGET_LOC &);
};
struct ClearQuickContainerEvent {
  bool clear;
};
struct GlobalEvent {
  char singletonBase[16];
  char source;
};
extern GlobalEvent *BSTSingletonSDMBase_pinstanceS_59, BSTSingletonSDMOpStaticBuffer_cBuffer_7;
extern GlobalEvent *BSTSingletonSDMBase_pinstanceS_8;
#define ConstructEventSource BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor
extern GlobalEvent *ConstructEventSource(GlobalEvent *, void *);
#define NotifyQuickContainer BSTEventSource_ClearQuickContainerEvent_Notify
extern void NotifyQuickContainer(void *, const ClearQuickContainerEvent &);
struct WorldState {
  char cellState[0x217];
  bool enteringInterior;
};
extern WorldState *BSTSingletonSDMBase_pinstanceS_15;
extern bool bStaticWasInInterior;
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS_2;

struct AutoMemContext {
  unsigned previous;
  AutoMemContext(unsigned next) : previous(etMemContextS_2) {
    etMemContextS_2 = next;
  }
  ~AutoMemContext() { etMemContextS_2 = previous; }
};
class TESObjectDOOR : public TESForm {
public:
  void HandlePlayerTeleport(ObjectRefHandle) throw();
  static void DoorTeleportPlayerArrivalCallback(__int64);
};

// src: PC_PDB_2019 0x14033cd30
void TESObjectDOOR::HandlePlayerTeleport(
    ObjectRefHandle ahActivatedDoor) throw() {
  AutoMemContext context(102);
  NiPointer<TESObjectREFR> resolved;
  RefrHandles::GetSmartPointer(ahActivatedDoor, resolved);
  TESObjectREFR *spdoorref = resolved.m_pObject;
  if (spdoorref) {
    if (spdoorref->objectReference == this) {
      if (!pPlayer_2->GetInterior() &&
          !pPlayer_2->GetWorldspace()->CantTravelFrom())
        pPlayer_2->currentProcess->SetDoorActivated(ahActivatedDoor, false);
      pPlayer_2->bTransporting = true;
      pPlayer_2->HaveFollowersRecheckPackages();
      ClearQuickContainerEvent event = {};
      if (!BSTSingletonSDMBase_pinstanceS_59)
        BSTSingletonSDMBase_pinstanceS_59 =
            ConstructEventSource(&BSTSingletonSDMOpStaticBuffer_cBuffer_7, &BSTSingletonSDMBase_pinstanceS_8->source);
      NotifyQuickContainer(&BSTSingletonSDMBase_pinstanceS_59->source, event);
      DoorTeleportData *teleport = spdoorref->GetTeleport();
      if (teleport) {
        TESObjectCELL *interior = teleport->GetTeleportCell();
        TESWorldSpace *world = teleport->GetTeleportWorldSpace();
        PLAYER_TARGET_LOC loc;
        loc.bIsValid = true;
        loc.Location = teleport->GetTeleportPosition();
        loc.Angle = teleport->GetTeleportRotation();
        loc.bResetWeather = false;
        loc.pfnArrivalFunc = DoorTeleportPlayerArrivalCallback;
        loc.iArrivalFuncData = reinterpret_cast<__int64>(spdoorref);
        if (interior && interior->IsInterior()) {
          loc.pInterior = interior;
          BSTSingletonSDMBase_pinstanceS_15->enteringInterior = true;
        } else
          loc.pWorld = world;
        unsigned char flags = teleport->cFlags;
        bool prevent = (flags & 2) != 0, sky = (flags & 4) != 0;
        loc.bSkyTransition = sky;
        loc.bPreventLoadMenu = prevent;
        loc.bAllowAutoSave = prevent ^ true;
        pPlayer_2->RequestPositionPlayer(loc);
        bStaticWasInInterior = pPlayer_2->parentCell &&
                        pPlayer_2->parentCell->IsInterior();
      }
      pPlayer_2->bTransporting = false;
    }
  }
}
}   // namespace ns_TESObjectDOOR_HandlePlayerTeleport
#pragma pop_macro("ConstructEventSource")
#pragma pop_macro("NotifyQuickContainer")

// @f4 0x14033d010
namespace ns_TESObjectDOOR_CalculateDoFavor {
class Actor;
class TESBoundObject;
class DoorTeleportData;
class BGSDialogueBranch;
class ActorValueInfo;
enum LOCK_LEVEL : int { KeyRequired = 4 };
enum PACKAGE_OBJECT_TYPE : int { AnyPackageObject };
enum COMMAND_REFUSAL_TYPE : int { CommandAccepted, RefuseTeleport, CannotUseDoor, RefuseCrime };
struct REFR_LOCK;
class TESObjectREFR {
public:
    DoorTeleportData* GetTeleport() const;
    REFR_LOCK* GetLock() const;
    bool IsAnOwner(const Actor*, bool, bool) const;
};
struct REFR_LOCK {
    unsigned char cBaseLevel;
    TESBoundObject* pKey;
    unsigned char cFlags;
    LOCK_LEVEL GetLockLevel(TESObjectREFR*) const;
    int GetLevel(TESObjectREFR*) const;
};
enum DIALOGUE_TYPE { CommandDialogue = 4 };
enum DIALOGUE_SUBTYPE { RefuseAction = 20, RefuseOwned = 22 };
class AIProcess {
public:
    bool ProcessGreet(Actor*, DIALOGUE_TYPE, DIALOGUE_SUBTYPE, TESObjectREFR*, BGSDialogueBranch*, bool, bool, bool, bool);
    void SetPCapLineFired(bool);
};
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
};
class ActorValue {
public:
    char beforeLockpicking[0x138];
    ActorValueInfo* pLOCKPICKING;
};
template<class T> struct BSTSingletonImplicit { static T& QInstance(); };
struct RACE_DATA {
    char attributes[0x20];
    unsigned iFlags;
    bool GetFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
class TESRace {
public:
    char raceForm[0x180];
    RACE_DATA Data;
};
class Actor {
public:
    char referenceBases[0x58];
    ActorValueOwner values;
    char processState[0x300 - 0x60];
    AIProcess* pCurrentProcess;
    char actorData[0x418 - 0x308];
    TESRace* pRace;
    bool HasObjects(TESBoundObject*, PACKAGE_OBJECT_TYPE, int, unsigned, PACKAGE_OBJECT_TYPE&) const;
};
extern const float real_40000000;
extern TESObjectREFR* pPlayer_2;
extern TESBoundObject* pLockpick;

class TESObjectDOOR {
public:
    virtual COMMAND_REFUSAL_TYPE CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                   float afMoralityMult) const;
};

// src: PC_PDB_2019 0x14033d010
COMMAND_REFUSAL_TYPE TESObjectDOOR::CalculateDoFavor(Actor* apActor, bool abOwned, TESObjectREFR* apItemActivated,
                                                       float afMoralityMult) const {
    COMMAND_REFUSAL_TYPE eUseItem = CommandAccepted;
    DoorTeleportData* teleport = apItemActivated->GetTeleport();
    REFR_LOCK* lock = apItemActivated->GetLock();
    if (apActor->pRace->Data.GetFlag(20)) {
        eUseItem = CannotUseDoor;
    } else if (lock && (lock->cFlags & 1)) {
        if (abOwned && afMoralityMult > real_40000000) {
            apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseOwned, pPlayer_2, 0, false, false, true, false);
            eUseItem = RefuseCrime;
            goto done;
        }
        PACKAGE_OBJECT_TYPE matchId = AnyPackageObject;
        if (!lock->pKey || apActor->HasObjects(lock->pKey, AnyPackageObject, 1, 0, matchId) ||
            lock->GetLockLevel(apItemActivated) != KeyRequired) {
            if (apItemActivated->IsAnOwner(apActor, true, true))
                goto done;
            if (apActor->HasObjects(pLockpick, AnyPackageObject, 1, 0, matchId)) {
                const ActorValueInfo& lockpicking = *BSTSingletonImplicit<ActorValue>::QInstance().pLOCKPICKING;
                float skill = apActor->values.GetActorValue(lockpicking);
                if (skill >= lock->GetLevel(apItemActivated))
                    goto done;
            }
        }
        eUseItem = CannotUseDoor;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer_2, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    } else if (teleport) {
        eUseItem = RefuseTeleport;
        apActor->pCurrentProcess->ProcessGreet(apActor, CommandDialogue, RefuseAction, pPlayer_2, 0, false, false, true, false);
        apActor->pCurrentProcess->SetPCapLineFired(false);
    }
done:
    return eUseItem;
}
}   // namespace ns_TESObjectDOOR_CalculateDoFavor

// @f4 0x14033d280
namespace ns_TESObjectDOOR_HandleOpenStart {
class Arg1;
struct Object;
struct Type2_e0;

class Arg1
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual unsigned __int64 V140();
	char pad08[0xc];
	unsigned int u14;
	char pad18[0xc8];
	Type2_e0* pe0;
};

struct Object
{
	char pad00[0x50];
	unsigned __int64 u50;
};

struct Type2_e0
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pPlayer_2;
unsigned __int64 TESObjectREFR_GetTeleport(Arg1*);
unsigned char PlayerCharacter_IsSleepingorResting(unsigned __int64);
void TESObjectREFR_PlayOneShotSoundAtRef(Arg1*, unsigned __int64);
unsigned __int64 BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(unsigned int, unsigned char);

void TESObjectDOOR_HandleOpenStart(Object* apThis, Arg1* apArg1, void*, unsigned char auiArg3)
{
	if (apArg1)
	{
	unsigned __int64 r0 = TESObjectREFR_GetTeleport(apArg1);
	unsigned __int64 v2;
	v2 = r0;
	if (!r0)
	{
	if (!(unsigned char)((unsigned char)auiArg3))
	{
	if (apThis->u50)
	{
	unsigned char r1 = PlayerCharacter_IsSleepingorResting(pPlayer_2);
	if (!(unsigned char)r1)
	{
	TESObjectREFR_PlayOneShotSoundAtRef(apArg1, apThis->u50);
	}
	}
	}
	unsigned __int64 r3 = apArg1->V140();
	unsigned __int64 v1;
	v1 = r3;
	if (r3)
	{
	unsigned __int64 v0;
	v0 = (unsigned __int64)apArg1->pe0;
	if (!((unsigned char)(apArg1->pe0->u10 >> 4) & 1))
	{
	unsigned __int64 r4 = BSPrecomputedVisibility_DoorStateData_SetDoorIDOpen(apArg1->u14, 1);
	v0 = r4;
	}
	v1 = v0;
	}
	v2 = v1;
	}
	}
}
}   // namespace ns_TESObjectDOOR_HandleOpenStart

// @f4 0x14033d4a0
namespace ns_TESObjectDOOR_HandleCloseStart {
extern "C" void* TESObjectREFR_GetTeleport(void* self);
extern "C" bool PlayerCharacter_IsSleepingorResting(void* self);
extern "C" void TESObjectREFR_PlayOneShotSoundAtRef(void* self, void* arg);
extern "C" void* pPlayer_2;

struct Cls_14033d4a0 {
    uint8_t unk00[0x58];
    void* ptr58;
};

extern "C" void TESObjectDOOR_HandleCloseStart(Cls_14033d4a0* self, void* arg, uint8_t flag, uint8_t flag2)
{
    if (flag2 != 0) {
        return;
    }
    if (self->ptr58 != nullptr && arg != nullptr) {
        if (TESObjectREFR_GetTeleport(arg) == nullptr) {
            if (!PlayerCharacter_IsSleepingorResting(pPlayer_2)) {
                TESObjectREFR_PlayOneShotSoundAtRef(arg, self->ptr58);
            }
        }
    }
}
}   // namespace ns_TESObjectDOOR_HandleCloseStart

// @f4 0x14033dee0
namespace ns_TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool {
struct ObjectReference;
struct Actor;
typedef std::aligned_storage<0x40, 8>::type InteractionContext;

void DoorLock_ctor_TESObjectREFR(InteractionContext* context, ObjectReference* object);
bool TESObjectDOOR_CanActorIgnoreLock_DoorLock_Actor_TESObjectREFR_bool_bool(InteractionContext* context, Actor* actor, ObjectReference* object,
                   bool allowInteraction, bool notify);

struct ObjectReference {
    bool TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool(Actor* actor, bool allowInteraction, bool notify);
};

bool ObjectReference::TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool(Actor* actor, bool allowInteraction, bool notify)
{
    InteractionContext context;
    DoorLock_ctor_TESObjectREFR(&context, this);
    return TESObjectDOOR_CanActorIgnoreLock_DoorLock_Actor_TESObjectREFR_bool_bool(&context, actor, this, allowInteraction, notify);
}
}   // namespace ns_TESObjectDOOR_CanActorIgnoreLock_TESObjectREFR_Actor_bool_bool

// @f4 0x14033df70
namespace ns_TESObjectDOOR_CanActorOpenDoor {
extern "C" void DoorLock_ctor_TESObjectREFR(void* self, void* src);
extern "C" void DoorLock_CanActorUnlockDoorLock_Actor_TESObjectREFR_bool(void* self, void* a, void* b, void* c);

extern "C" void TESObjectDOOR_CanActorOpenDoor(void* a, void* b, void* c)
{
    uint8_t buf[0x40];
    DoorLock_ctor_TESObjectREFR(buf, a);
    DoorLock_CanActorUnlockDoorLock_Actor_TESObjectREFR_bool(buf, b, a, c);
}
}   // namespace ns_TESObjectDOOR_CanActorOpenDoor

// @f4 0x14033ecb0
namespace ns_TESObjectDOOR_RequestTransitionCell {
extern uint32_t ExtraDataList_IncTransCellCount(void *data);
extern void TES_PreloadInterior(void *manager, void *object);
extern void *tes_2;
// src: reasoned — sends objects without a data count to the current manager.
void DispatchObjectWithoutData(void *object) {
  void *data =
      *reinterpret_cast<void **>(static_cast<uint8_t *>(object) + 0x48);
  if (!ExtraDataList_IncTransCellCount(data))
    TES_PreloadInterior(tes_2, object);
}
}   // namespace ns_TESObjectDOOR_RequestTransitionCell

// @f4 0x14033ecf0
namespace ns_TESObjectDOOR_ReleaseTransitionCell {
// TESObjectDOOR_ReleaseTransitionCell: unless the object's handle is already in use or the global flags have bit 1
// set, hands the object to the second manager.

struct HandleOwner;

int ExtraDataList_DecTransCellCount(HandleOwner* a_owner);

struct GlobalState
{
    unsigned char pad000[0x360];
    unsigned int flags;
};

extern GlobalState* pSaveLoadGame_2;

struct QueuedObject;

struct ObjectProcessor
{
    void TES_RemoveCellFromInteriorBuffer(QueuedObject* a_object);
};

extern ObjectProcessor* tes_2;

struct QueuedObject
{
    void TESObjectDOOR_ReleaseTransitionCell();

    unsigned char pad00[0x48];
    HandleOwner* owner;
};

void QueuedObject::TESObjectDOOR_ReleaseTransitionCell()
{
    if (ExtraDataList_DecTransCellCount(owner) == 0 && !(static_cast<unsigned char>(pSaveLoadGame_2->flags >> 1) & 1)) {
        tes_2->TES_RemoveCellFromInteriorBuffer(this);
    }
}
}   // namespace ns_TESObjectDOOR_ReleaseTransitionCell

// @f4 0x14033ef30
namespace ns_TESObjectDOOR_IsRandomDoor {
// src: REASONED compares the selected unsigned field with zero.
bool IsDwordAt148Positive(const uint32_t* fields) {
    return fields[82] > 0;
}
}   // namespace ns_TESObjectDOOR_IsRandomDoor

// @f4 0x14033efc0
namespace ns_TESObjectDOOR_AddRandomTeleport {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    uint32_t saved;
    ScopedMemoryContext(uint32_t v) throw() { saved = etMemContextS_2; etMemContextS_2 = v; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }
};

class TESForm
{
public:
    char pad00[0x10];
    char pad10[0xa];
    unsigned char cFormType;        // 0x1a
    char pad1b[0x25];
    unsigned short sCellFlags;      // 0x40 (TESObjectCELL)
};

struct TESFormArray
{
    TESForm** data;
    uint32_t capacity;
    uint32_t size;
};

// AddUnique<TESForm*, BSTArrayHeapAllocator>  // src: PC_PDB_2019 0x1400a3b90
uint32_t AddUnique_TESForm_BSTArrayHeapAllocator(TESFormArray& array, TESForm* const& item) throw();

class TESObjectDOOR
{
public:
    void AddRandomTeleport(TESForm* apSpace);

    char pad00[0x138];
    TESFormArray RandomTeleports;     // 0x138
};

// src: PC_PDB_2019 0x14033efc0
void TESObjectDOOR::AddRandomTeleport(TESForm* apSpace)
{
    ScopedMemoryContext scope(0x62);
    if (apSpace)
    {
        int type = apSpace->cFormType;
        switch (type)
        {
        case 0x3f:
            if (!(apSpace->sCellFlags & 1))
                break;
        case 0x4a:
            AddUnique_TESForm_BSTArrayHeapAllocator(RandomTeleports, apSpace);
            break;
        }
    }
}
}   // namespace ns_TESObjectDOOR_AddRandomTeleport

// @f4 0x1403400a0
namespace ns_lambda_967a3103_operator_call {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;

extern "C" bool ShouldRefMoveWithTransCell_TESObjectREFR(void* ref);
extern "C" void MoveRefToLinkedCell_NiMatrix3_TESObjectREFR_TESObjectREFR_TESObjectREFR(void* a1, void* a2, void* a3, void* a4);
extern "C" void* NiObject_Clone_void(void* obj);
extern "C" unsigned int BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563(void* a1, void* a2);
extern "C" void NiAVObject_Update(void* a1, void* a2);
extern "C" bool bhkWorld_AddObjects(void* world, void* obj, bool a3, bool a4, unsigned int a5, bool a6, void* a7);

struct RefVTable
{
    char pad0[8];
    void (*DeleteThis)(void* self);
    char pad1[0x460 - 0x10];
    void* (*Get3D)(void* self);
};
struct RefObj
{
    RefVTable* vtbl;
    long refCount;
};
struct CallbackVTable
{
    char pad[0x1d0];
    void (*callback)(void* self, void* obj, bool flag);
};
struct CallbackObj
{
    CallbackVTable* vtbl;
};
struct Capture
{
    void* field0;
    void** field8;
    void* field10;
    char* field18;
    CallbackObj** field20;
    void* field28;
    void** field30;
};

// <lambda_967a31034e3e0bb2cabbe4becbf0a191>::operator()  // src: PC_PDB_2019 0x1403400a0
int lambda_967a3103_operator_call(Capture* cap, RefObj* ref)
{
    if ((unsigned __int64)ref == TESObjectREFR_pPlayerRefr)
        return 1;
    if (ShouldRefMoveWithTransCell_TESObjectREFR(ref))
    {
        MoveRefToLinkedCell_NiMatrix3_TESObjectREFR_TESObjectREFR_TESObjectREFR(cap->field0, *cap->field8, cap->field10, ref);
        return 1;
    }
    if (*cap->field18 == 0 || ref == *cap->field8)
        return 1;
    if (ref->vtbl->Get3D(ref) == nullptr)
        return 1;
    void* model = ref->vtbl->Get3D(ref);
    ref = (RefObj*)NiObject_Clone_void(model);
    if (ref != nullptr)
        _InterlockedIncrement(&ref->refCount);
    CallbackObj* cb = *cap->field20;
    cb->vtbl->callback(cb, ref, true);
    struct EmptyFunctor { char unused; } functor = {};
    BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563(*(CallbackObj**)cap->field20, &functor);
    NiAVObject_Update(ref, cap->field28);
    void* world = *cap->field30;
    bhkWorld_AddObjects(world, ref, true, true, 0, true, nullptr);
    if (ref != nullptr && _InterlockedDecrement(&ref->refCount) == 0)
        ref->vtbl->DeleteThis(ref);
    return 1;
}
}   // namespace ns_lambda_967a3103_operator_call

// @f4 0x1403402d0
namespace ns_lambda_fe9cd563_operator_call {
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
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int lambda_fe9cd563_operator_call(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace ns_lambda_fe9cd563_operator_call

// @f4 0x140340300
namespace ns_lambda_fe9cd563_helper_func_cdecl {
struct VirtualObject {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int lambda_fe9cd563_helper_func_cdecl(VirtualObject* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace ns_lambda_fe9cd563_helper_func_cdecl

// @f4 0x140340340
namespace ns_lambda_701ccec3_operator_call {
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
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0(int value);
};

int lambda_701ccec3_operator_call(void* context, Object* object)
{
    if (object != NULL)
    {
        object->unknown1a0(0);
    }
    return 0;
}
}   // namespace ns_lambda_701ccec3_operator_call

// @f4 0x140340370
namespace ns_lambda_701ccec3_helper_func_cdecl {
struct VirtualObject {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual void unk15();
    virtual void unk16();
    virtual void unk17();
    virtual void unk18();
    virtual void unk19();
    virtual void unk20();
    virtual void unk21();
    virtual void unk22();
    virtual void unk23();
    virtual void unk24();
    virtual void unk25();
    virtual void unk26();
    virtual void unk27();
    virtual void unk28();
    virtual void unk29();
    virtual void unk30();
    virtual void unk31();
    virtual void unk32();
    virtual void unk33();
    virtual void unk34();
    virtual void unk35();
    virtual void unk36();
    virtual void unk37();
    virtual void unk38();
    virtual void unk39();
    virtual void unk40();
    virtual void unk41();
    virtual void unk42();
    virtual void unk43();
    virtual void unk44();
    virtual void unk45();
    virtual void unk46();
    virtual void unk47();
    virtual void unk48();
    virtual void unk49();
    virtual void unk50();
    virtual void unk51();
    virtual void unk52(int arg);

    uint64_t data;
};

int lambda_701ccec3_helper_func_cdecl(VirtualObject* object)
{
    if (object != 0)
        object->unk52(0);
    return 0;
}
}   // namespace ns_lambda_701ccec3_helper_func_cdecl

// @f4 0x1403403d0
namespace ns_lambda_789b5c97_operator_call {
extern "C" bool ShouldRefMoveWithTransCell_TESObjectREFR(void* self);
extern "C" bool TESObjectDOOR_IsRefInTransitionCell(void* self, void* a);
extern "C" void MoveRefToLinkedCell_NiMatrix3_TESObjectREFR_TESObjectREFR_TESObjectREFR(void* a, void* b, void* c, void* d);
extern "C" void* TESObjectREFR_pPlayerRefr;

struct Cls {
    void** unk00;
    void* unk08;
    void** unk10;
};

extern "C" int lambda_789b5c97_operator_call(Cls* self, void* arg)
{
    if (arg != nullptr && arg != TESObjectREFR_pPlayerRefr) {
        if (ShouldRefMoveWithTransCell_TESObjectREFR(arg)) {
            if (TESObjectDOOR_IsRefInTransitionCell(arg, *self->unk00)) {
                MoveRefToLinkedCell_NiMatrix3_TESObjectREFR_TESObjectREFR_TESObjectREFR(self->unk08, *self->unk00, *self->unk10, arg);
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_789b5c97_operator_call

// @f4 0x140340450
namespace ns_lambda_7f308c0e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_7f308c0e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_7f308c0e_operator_call

// @f4 0x1403404d0
namespace ns_lambda_aba1be4e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_aba1be4e_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_aba1be4e_operator_call

// @f4 0x140340550
namespace ns_lambda_a79332e9_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_Streamer_RescheduleEntry_ModelLoader(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_a79332e9_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_ModelLoader(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_a79332e9_operator_call

// @f4 0x1403405e0
namespace ns_lambda_f470645c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_f470645c_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f470645c_operator_call

// @f4 0x140340600
namespace ns_lambda_f470645c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f470645c_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f470645c_helper_func_cdecl

// @f4 0x140340690
namespace ns_lambda_52fcf17a_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_52fcf17a_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_52fcf17a_operator_call

// @f4 0x1403406e0
namespace ns_lambda_52fcf17a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_52fcf17a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_52fcf17a_helper_func_cdecl

// @f4 0x140340780
namespace ns_lambda_763898af_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(DispatchSink* sink, Record* record);

bool lambda_763898af_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_28;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_763898af_operator_call

// @f4 0x1403407d0
namespace ns_lambda_763898af_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_28;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_763898af_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_28);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_763898af_helper_func_cdecl

// @f4 0x140340870
namespace ns_lambda_fb76ba1d_operator_call {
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
}   // namespace ns_lambda_fb76ba1d_operator_call

// @f4 0x1403408b0
namespace ns_lambda_4c9845c0_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_4c9845c0_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_4c9845c0_operator_call

// @f4 0x1403408d0
namespace ns_lambda_8cce1953_operator_call {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_void(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_8cce1953_operator_call()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_lambda_8cce1953_operator_call

// @f4 0x140340930
namespace ns_lambda_8cce1953_helper_func_cdecl {
class MemoryManager;
class BSXFlags;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BSXFlags* BSXFlags_ctor_void(void* storage);

// src: RTTI identifies the constructed type.
BSXFlags* lambda_8cce1953_helper_func_cdecl()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x20;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return BSXFlags_ctor_void(storage);
    }
    return nullptr;
}
}   // namespace ns_lambda_8cce1953_helper_func_cdecl

// @f4 0x1403409c0
namespace ns_lambda_f36e3ac5_operator_call {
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
int lambda_f36e3ac5_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_f36e3ac5_operator_call

// @f4 0x1403409f0
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6 {
extern "C" void* TESForm_GetFile(void* obj, int32_t idx);
extern "C" void TESForm_AddCompileIndex(uint32_t* outId, void* res);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);

union Elem { uint32_t id; void* ptr; };
struct Ctx { void* obj; uint32_t* outId; };

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem* Data() const { return static_cast<Elem*>(data); }

    Elem* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(Ctx* ctx, bool fastRemove);
};

struct EndIter {
    Elem* ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Resolves stored handle entries and removes entries that fail to resolve.
// src: PC_PDB_2019 0x1403409f0
void Array::ForEachRemovable(Ctx* ctx, bool fastRemove) {
    Elem* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        uint32_t val = it->id;
        uint32_t* outId = ctx->outId;
        void* obj = ctx->obj;
        *outId = val;
        bool removeItem = false;
        if (val != 0 && obj != 0) {
            void* tmp = TESForm_GetFile(obj, -1);
            TESForm_AddCompileIndex(outId, tmp);
            void* resolved = TESForm_GetFormByNumericID(*outId);
            it->ptr = resolved;
            if (!resolved) {
                removeItem = true;
            }
        }
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_ConditionalRemove_lambda_2be1e6d6

// @f4 0x140340c30
namespace ns_Find_TESObjectDOOR {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESObjectDOOR(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR

// @f4 0x140340c80
namespace ns_Find_TESObjectDOOR_2 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectDOOR_2(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR_2

// @f4 0x140340cd0
namespace ns_Find_TESObjectDOOR_3 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectDOOR_3(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, uint32_t start, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR_3

// @f4 0x140340d20
namespace ns_Find_TESObjectDOOR_4 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectDOOR_4(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR_4

// @f4 0x140340d70
namespace ns_Find_TESObjectDOOR_5 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESObjectDOOR_5(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, uint32_t start, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR_5

// @f4 0x140340dc0
namespace ns_Find_TESObjectDOOR_6 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESObjectDOOR_6(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESObjectDOOR_6

// @f4 0x140340e10
namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944 {
class RefObject
{
public:
    virtual void* Destroy(uint32_t flags);

    long refCount;
};

struct RefPtr
{
    RefObject* object;

    RefPtr(const RefPtr& other)
    {
        RefObject* incoming = other.object;
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        object = incoming;
    }
    ~RefPtr()
    {
        RefObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            current->Destroy(1);
    }
};

struct RefVisitor
{
    int lambda_3b9fe944_operator_call(RefPtr item);
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
    RefPtr* begin()
    {
        RefPtr* first = 0;
        if (size)
            first = static_cast<RefPtr*>(data);
        return first;
    }
    RefPtr* end()
    {
        RefPtr* last = 0;
        if (size)
            last = static_cast<RefPtr*>(data) + size;
        return last;
    }

    int BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944(RefVisitor& visitor);
};

int RefArray::BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944(RefVisitor& visitor)
{
    int result = 1;
    RefPtr* it = begin();
    RefPtr* const& current = it;
    for (RefPtr* last = end(); it != last; ++it)
    {
        result = visitor.lambda_3b9fe944_operator_call(*current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_NiPointer_NiNode_BSTArrayHeapAllocator_ForEach_lambda_3b9fe944

// @f4 0x140340fb0
namespace ns_TESObjectCELL_ForEachReference_lambda_967a3103 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct LockedItemVisitor;

uint32_t lambda_967a3103_operator_call(LockedItemVisitor* visitor, void* item) throw();  // visits one item

struct LockedItemArrayOwner {
    char pad00[0x70];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;

    void* GetItem(int index) const { return static_cast<void**>(allocator.data)[index]; }
    uint32_t VisitItemsReverse(LockedItemVisitor* visitor);
};

// src: reasoned name (visits the items from last to first under the lock until the visitor stops)
uint32_t LockedItemArrayOwner::VisitItemsReverse(LockedItemVisitor* visitor)
{
    BSAutoLock guard(&lock);
    uint32_t result = 1;
    for (int i = base.size - 1; i >= 0 && result == 1; --i) {
        result = lambda_967a3103_operator_call(visitor, GetItem(i));
    }
    return result;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_967a3103

// @f4 0x140341110
namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_8cce1953 {
struct SubMap {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" SubMap* NiExtraDataContainer_ctor(void* ptr, uint32_t arg);
extern "C" void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(SubMap* sub);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NiExtraDataContainer_GetOrCreate_lambda_8cce1953(SubMap* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t etMemContextS_2;

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct AutoWriteLock {
    void* lock;
    AutoWriteLock(void* l) : lock(l) {
        BSReadWriteLock_LockForWrite(l);
    }
    ~AutoWriteLock() {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

struct AutoTag {
    uint32_t prev;
    AutoTag(uint32_t v) {
        prev = etMemContextS_2;
        etMemContextS_2 = v;
    }
    ~AutoTag() {
        etMemContextS_2 = prev;
    }
};

struct Handler {
    uint64_t unk00[4];
    SubMap* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory tag and dispatches to it.
// src: reasoned name
void Handler::Dispatch(void* a2, void* a3) {
    AutoTag tag(0x3c);
    if (!subMap) {
        void* mem = MemoryManager_Allocate(GetMemMgr(), sizeof(SubMap), 0, false);
        SubMap* created = mem ? NiExtraDataContainer_ctor(mem, 1) : NULL;
        if (_InterlockedCompareExchange64(reinterpret_cast<long long*>(&subMap), reinterpret_cast<long long>(created), 0) != 0 && created) {
            {
                AutoWriteLock guard(&created->lock);
            }
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_dtor(created);
            MemoryManager_Deallocate(GetMemMgr(), created, false);
        }
    }
    NiExtraDataContainer_GetOrCreate_lambda_8cce1953(subMap, a2, a3);
}
}   // namespace ns_NiObjectNET_GetOrCreateExtraData_lambda_8cce1953

// @f4 0x140341250
namespace ns_BSTSingletonSDM_InitSDM_TESObjectDOOR {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_8[];
extern void* BSTSingletonSDMBase_pinstanceS_60;
void* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_TESObjectDOOR(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_60 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_60 = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_8, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TESObjectDOOR

// @f4 0x140341280
namespace ns_BSTSingletonSDM_InitSDM_TESObjectDOOR_2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_7[];
extern void* BSTSingletonSDMBase_pinstanceS_59;
void* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void*, void*);

void BSTSingletonSDM_InitSDM_TESObjectDOOR_2(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_59 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_59 = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_7, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TESObjectDOOR_2

// @f4 0x1403412b0
namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectDOOR {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_8[];
extern void* BSTSingletonSDMBase_pinstanceS_60;
void* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_TESObjectDOOR(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_60 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_60 = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_8, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectDOOR

// @f4 0x1403412e0
namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectDOOR_2 {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_7[];
extern void* BSTSingletonSDMBase_pinstanceS_59;
void* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void*, void*);

void BSTSingletonSDMBase_InitSDM_TESObjectDOOR_2(void* apArg1)
{
    if (BSTSingletonSDMBase_pinstanceS_59 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_59 = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_7, apArg1);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TESObjectDOOR_2

// @f4 0x140341310
namespace ns_IsInArray_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTEventSink<AutoLoadDoorRolloverEvent>*>: tells whether two items are the same.
struct BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor {
    bool operator()(const BSTEventSinkAutoLoadDoorRolloverEvent* a, const BSTEventSinkAutoLoadDoorRolloverEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectDOOR(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key, BSTEventSinkAutoLoadDoorRolloverEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR

// @f4 0x140341370
namespace ns_IsInArray_TESObjectDOOR_2 {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectDOOR_2(BSTEventSinkAutoLoadDoorRolloverEventPtrArray& array, BSTEventSinkAutoLoadDoorRolloverEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR_2

// @f4 0x1403413d0
namespace ns_IsInArray_TESObjectDOOR_3 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ClearQuickContainerEvent>*, BSTEventSink<ClearQuickContainerEvent>*>: tells whether two items are the same.
struct BSTEventSinkClearQuickContainerEventEqualFunctor {
    bool operator()(const BSTEventSinkClearQuickContainerEvent* a, const BSTEventSinkClearQuickContainerEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectDOOR_3(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key, BSTEventSinkClearQuickContainerEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR_3

// @f4 0x140341430
namespace ns_IsInArray_TESObjectDOOR_4 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectDOOR_4(BSTEventSinkClearQuickContainerEventPtrArray& array, BSTEventSinkClearQuickContainerEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkClearQuickContainerEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR_4

// @f4 0x140341490
namespace ns_IsInArray_TESObjectDOOR_5 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DoorLockpick::Event>*, BSTEventSink<DoorLockpick::Event>*>: tells whether two items are the same.
struct BSTEventSinkDoorLockpick_EventEqualFunctor {
    bool operator()(const BSTEventSinkDoorLockpick_Event* a, const BSTEventSinkDoorLockpick_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESObjectDOOR_5(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key, BSTEventSinkDoorLockpick_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR_5

// @f4 0x1403414f0
namespace ns_IsInArray_TESObjectDOOR_6 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESObjectDOOR_6(BSTEventSinkDoorLockpick_EventPtrArray& array, BSTEventSinkDoorLockpick_Event*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDoorLockpick_Event**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESObjectDOOR_6

// @f4 0x140341550
namespace ns_BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent {
struct Cache
{
    char pad00[0x10];
    char member[1];             // 0x10
};

extern Cache* BSTSingletonSDMBase_pinstanceS_60;
extern char* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_8;

Cache* BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(void* storage, void* source);
void BSTEventSource_AutoLoadDoorRolloverEvent_Notify(void* member, void* arg);

void BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent(void* arg)
{
    Cache* cache = BSTSingletonSDMBase_pinstanceS_60;
    if (!cache)
    {
        cache = BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_8, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_60 = cache;
    }
    BSTEventSource_AutoLoadDoorRolloverEvent_Notify(cache->member, arg);
}
}   // namespace ns_BSTGlobalEvent_Notify_AutoLoadDoorRolloverEvent

// @f4 0x1403415a0
namespace ns_BSTGlobalEvent_Notify_ClearQuickContainerEvent {
struct Manager {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager* BSTSingletonSDMBase_pinstanceS_59;
extern Source* BSTSingletonSDMBase_pinstanceS_8;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_7[];
Manager* BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(void* storage, void* source);
void BSTEventSource_ClearQuickContainerEvent_Notify(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void BSTGlobalEvent_Notify_ClearQuickContainerEvent(void* item)
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_59;
    if (manager == NULL)
    {
        manager = BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_7, BSTSingletonSDMBase_pinstanceS_8->data);
        BSTSingletonSDMBase_pinstanceS_59 = manager;
    }
    BSTEventSource_ClearQuickContainerEvent_Notify(manager->items, item);
}
}   // namespace ns_BSTGlobalEvent_Notify_ClearQuickContainerEvent

// @f4 0x1403415f0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_701ccec3 {
// addr: 0x1403415f0
// src: public symbol PC_PDB_2019 0x1403415f0

struct NiNode;
struct BSGeometry;

struct NiAVObject {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual NiNode* IsNode();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual BSGeometry* IsGeometry();
};

struct BSGeometry : NiAVObject {
    virtual void v09();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52(bool);
};

struct NiNode : NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t childCount;
};

enum BSVisitControl {
    VisitContinue = 0,
    VisitStop = 1
};

struct Visitor {
    uint8_t dummy;
};

BSVisitControl BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(NiAVObject* apAVObject, const Visitor& visitor)
{
    BSVisitControl result = VisitContinue;
    if (apAVObject) {
        BSGeometry* geom = apAVObject->IsGeometry();
        if (geom) {
            geom->v52(false);
            result = VisitContinue;
        } else {
            NiNode* node = apAVObject->IsNode();
            if (node) {
                uint32_t count = node->childCount;
                for (uint32_t i = 0; i < count; ++i) {
                    if (result == VisitStop) {
                        break;
                    }
                    NiAVObject** children = node->children;
                    NiAVObject* child = children[i];
                    result = BSVisit_TraverseScenegraphGeometries_lambda_701ccec3(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_701ccec3

// @f4 0x1403416b0
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563 {
struct NiNode;
struct BSGeom {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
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
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void VisitAction(uint32_t arg);
};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {

    uint32_t operator()(BSGeom* g) const {
        g->VisitAction(0);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x1403416b0
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_fe9cd563

// @f4 0x140341770
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1c064025 {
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

int lambda_1c064025_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_1c064025_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_1c064025(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_1c064025

// @f4 0x140341850
namespace ns_BSTArray_ctor_TESObjectDOOR {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectDOOR(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectDOOR

// @f4 0x140341870
namespace ns_BSTArray_ctor_TESObjectDOOR_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_TESObjectDOOR_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_TESObjectDOOR_2

// @f4 0x140341890
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_ctor

// @f4 0x140341950
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_AutoLoadDoorRolloverEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x1403419c0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_ClearQuickContainerEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_ClearQuickContainerEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341a30
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_DoorLockpick_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_DoorLockpick_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140341aa0
namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData {
extern "C" {
    void BSFixedStringCS_ctor_BSFixedString(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTOptional_AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_BSFixedString((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData

// @f4 0x140341bc0
namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_ctor {
extern "C" {
    void BSFixedStringCS_ctor_BSFixedString(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* BSTValueEvent_AutoLoadDoorRolloverData_ctor(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_BSFixedString((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_ctor

// @f4 0x140341c00
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_ctor {
class TESForm;
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    RegisterFormFactory(32, this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_ctor

// @f4 0x140341df0
namespace ns_AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData {
void BSFixedStringCS_ctor_BSFixedString(void* apThis, void* apOther);

char* AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData(char* apThis, char* apOther)
{
	*reinterpret_cast<int*>(apThis) = *reinterpret_cast<int*>(apOther);
	BSFixedStringCS_ctor_BSFixedString(apThis + 8, apOther + 8);
	return apThis;
}
}   // namespace ns_AutoLoadDoorRolloverData_ctor_AutoLoadDoorRolloverData

// @f4 0x140341e20
namespace ns_AutoLoadDoorRolloverData_ctor_TESObjectDOOR {
// The head of a record: a 32-bit value followed by an embedded container
// starting at offset 8.
struct RecordHead
{
    int value;
    int unk04;
};

void BSFixedStringCS_ctor_BSFixedString(void* container, void* other);

// src: reasoned name (stores the incoming value, initialises the embedded
// container and returns the record).
RecordHead* AutoLoadDoorRolloverData_ctor_TESObjectDOOR(RecordHead* self, const int* value, void* other)
{
    self->value = *value;
    BSFixedStringCS_ctor_BSFixedString((unsigned char*)self + 8, other);
    return self;
}
}   // namespace ns_AutoLoadDoorRolloverData_ctor_TESObjectDOOR

// @f4 0x140341e50
namespace ns_AutoLoadDoorRolloverEvent_ctor {
extern "C" {
    void BSFixedStringCS_ctor_BSFixedString(void* param1, void* param2);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
    uint8_t pad_0x10;
    uint32_t unk_field_4;
    uint16_t unk_field_5;
    uint8_t unk_field_6;
    uint8_t unk_field_7;
};

TargetObject* AutoLoadDoorRolloverEvent_ctor(TargetObject* self, uint32_t* unk_arg1) {
    ((uint8_t*)self)[0x10] = 0;

    uint32_t val = *unk_arg1;
    self->unk_field_0 = val;

    BSFixedStringCS_ctor_BSFixedString((uint8_t*)self + 8, (uint8_t*)unk_arg1 + 8);

    ((uint8_t*)self)[0x10] = 1;

    return self;
}
}   // namespace ns_AutoLoadDoorRolloverEvent_ctor

// @f4 0x140341f70
namespace ns_BSTArray_dtor_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectDOOR();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_dtor_TESObjectDOOR()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectDOOR

// @f4 0x140341fb0
namespace ns_BSTArray_dtor_TESObjectDOOR_2 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectDOOR_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_dtor_TESObjectDOOR_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectDOOR_2

// @f4 0x140341ff0
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_dtor

// @f4 0x1403420b0
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_dtor {
struct AutoLoadDoorRolloverEventSink;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct AutoLoadDoorRolloverEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<AutoLoadDoorRolloverEvent>
struct AutoLoadDoorRolloverEventSource {
    BSSpinLock lock;
    AutoLoadDoorRolloverEventSinkPtrArray sinks;
    AutoLoadDoorRolloverEventSinkPtrArray pendingRegisters;
    AutoLoadDoorRolloverEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_AutoLoadDoorRolloverEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void AutoLoadDoorRolloverEventSource::BSTEventSource_AutoLoadDoorRolloverEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_dtor

// @f4 0x140342150
namespace ns_BSTEventSource_ClearQuickContainerEvent_dtor {
struct ClearQuickContainerEventSink;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct ClearQuickContainerEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<ClearQuickContainerEvent>
struct ClearQuickContainerEventSource {
    BSSpinLock lock;
    ClearQuickContainerEventSinkPtrArray sinks;
    ClearQuickContainerEventSinkPtrArray pendingRegisters;
    ClearQuickContainerEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_ClearQuickContainerEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void ClearQuickContainerEventSource::BSTEventSource_ClearQuickContainerEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_dtor

// @f4 0x1403421f0
namespace ns_BSTEventSource_DoorLockpick_Event_dtor {
struct DoorLockpick_EventSink;  // BSTEventSink<DoorLockpick::Event>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct DoorLockpick_EventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<DoorLockpick::Event>
struct DoorLockpick_EventSource {
    BSSpinLock lock;
    DoorLockpick_EventSinkPtrArray sinks;
    DoorLockpick_EventSinkPtrArray pendingRegisters;
    DoorLockpick_EventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_DoorLockpick_Event_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void DoorLockpick_EventSource::BSTEventSource_DoorLockpick_Event_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_dtor

// @f4 0x140342290
namespace ns_BSTOptional_AutoLoadDoorRolloverData_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_AutoLoadDoorRolloverData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_dtor

// @f4 0x140342320
namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTValueEvent_AutoLoadDoorRolloverData_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTValueEvent_AutoLoadDoorRolloverData_dtor

// @f4 0x140342350
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_dtor {
class TESForm;
class TESObjectDOOR;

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
ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(32);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_dtor

// @f4 0x1403423b0
namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_AutoLoadDoorRolloverEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_60;

void BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_AutoLoadDoorRolloverEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_60 = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_dtor

// @f4 0x1403423e0
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_dtor {
struct RegisteredObject { const void* dispatch; void* state; unsigned char cleanupMember; };
void BSTEventSource_ClearQuickContainerEvent_dtor(void* member);
extern const char BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_59;

void BSTGlobalEvent_EventSource_ClearQuickContainerEvent_dtor(RegisteredObject* self)
{
    BSTEventSource_ClearQuickContainerEvent_dtor(&self->cleanupMember);
    self->dispatch = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_59 = nullptr;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_dtor

// @f4 0x140342430
namespace ns_AutoLoadDoorRolloverEvent_dtor {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void AutoLoadDoorRolloverEvent_dtor(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_AutoLoadDoorRolloverEvent_dtor

// @f4 0x1403425bc
namespace ns_TESObjectDOOR_vector_deleting_dtor {
struct TESObjectDOORPrimaryBase {
    virtual ~TESObjectDOORPrimaryBase();
    char pad[0x60];
};

struct TESObjectDOORSecondaryBase {
    virtual ~TESObjectDOORSecondaryBase();
};

class TESObjectDOOR : public TESObjectDOORPrimaryBase, public TESObjectDOORSecondaryBase {
public:
    // src: RTTI 0x1403425bc
    virtual ~TESObjectDOOR();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<TESObjectDOOR>();
}   // namespace ns_TESObjectDOOR_vector_deleting_dtor

// @f4 0x1403425c8
namespace ns_TESObjectDOOR_vector_deleting_dtor_2 {
// src: modding community, bound object components
class BGSPreviewTransform : public BaseFormComponent
{
public:
    TESForm* transform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
    TESForm* soundTag;
};

namespace BGSMod { namespace Template { class Item; }}

class TESBoundObject : public TESForm
{
public:
    virtual ~TESBoundObject();

    struct Bound
    {
        short x, y, z;
    };

    Bound boundMin;
    Bound boundMax;
    BSTArray<BGSMod::Template::Item*, BSTArrayHeapAllocator> objectTemplates;
    BGSPreviewTransform previewTransform;
    BGSSoundTagComponent soundTagComponent;
};

class TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName();
    BSFixedString fullName;
};

class TESModelTextureSwap : public BaseFormComponent
{
public:
    virtual ~TESModelTextureSwap();
};

// src: reasoned, the components preceding the model in TESObjectDOOR
class DoorForm : public TESBoundObject
{
public:
    TESFullName name;
};

static_assert(sizeof(DoorForm) == 0x78, "Door model offset");

// src: RTTI, TESObjectDOOR model component destructor
class TESObjectDOOR : public DoorForm, public TESModelTextureSwap
{
public:
    virtual ~TESObjectDOOR();
};

TESObjectDOOR::~TESObjectDOOR()
{
}
}   // namespace ns_TESObjectDOOR_vector_deleting_dtor_2

// @f4 0x140342610
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x140342680
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectDOOR;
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

ConcreteFormFactory<TESObjectDOOR, 32>* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor(ConcreteFormFactory<TESObjectDOOR, 32>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectDOOR, 32>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403426f0
namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_TESObjectDOOR {
extern void* BSTSingletonSDMBase_pinstanceS_60;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_AutoLoadDoorRolloverEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfAutoLoadDoorRolloverEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfAutoLoadDoorRolloverEvent(void* object, uint32_t flags) {
    BSTEventSource_AutoLoadDoorRolloverEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_60 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_scalar_deleting_dtor_TESObjectDOOR

// @f4 0x140342760
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_59;
extern const void* const BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable[];
void BSTEventSource_ClearQuickContainerEvent_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfClearQuickContainerEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfClearQuickContainerEvent(void* object, uint32_t flags) {
    BSTEventSource_ClearQuickContainerEvent_dtor(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = BSTEventSink_BSTGlobalEvent_KillSDMEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_59 = nullptr;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_scalar_deleting_dtor

// @f4 0x1403427d0
namespace ns_AutoDoorFadeCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoDoorFadeCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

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
}   // namespace ns_AutoDoorFadeCallback_scalar_deleting_dtor

// @f4 0x140342820
namespace ns_AutoLoadDoorRolloverData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* AutoLoadDoorRolloverData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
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
}   // namespace ns_AutoLoadDoorRolloverData_scalar_deleting_dtor

// @f4 0x140342880
namespace ns_IFadeDoneCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IFadeDoneCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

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
}   // namespace ns_IFadeDoneCallback_scalar_deleting_dtor

// @f4 0x1403428d0
namespace ns_NormalDoorFadeCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IFadeDoneCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* NormalDoorFadeCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IFadeDoneCallback_vftable;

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
}   // namespace ns_NormalDoorFadeCallback_scalar_deleting_dtor

// @f4 0x140342920
namespace ns_TESObjectDOOR_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void TESObjectDOOR_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectDOOR_scalar_deleting_dtor(void* object, uint32_t flags)
{
    TESObjectDOOR_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_TESObjectDOOR_scalar_deleting_dtor

// @f4 0x140342980
namespace ns_BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent(BSTEventSinkAutoLoadDoorRolloverEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAutoLoadDoorRolloverEvent**>(data)[index]) BSTEventSinkAutoLoadDoorRolloverEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_AutoLoadDoorRolloverEvent

// @f4 0x1403429e0
namespace ns_BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkClearQuickContainerEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add(BSTEventSinkClearQuickContainerEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkClearQuickContainerEvent**>(data)[index]) BSTEventSinkClearQuickContainerEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ClearQuickContainerEvent_BSTArrayHeapAllocator_Add

// @f4 0x140342a40
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add(BSTEventSinkDoorLockpick_Event* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add(BSTEventSinkDoorLockpick_Event* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkDoorLockpick_Event*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkDoorLockpick_Event**>(data)[index]) BSTEventSinkDoorLockpick_Event*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Add

// @f4 0x140342aa0
namespace ns_BSTArray_AddUninitialized_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAutoLoadDoorRolloverEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectDOOR

// @f4 0x140342ae0
namespace ns_BSTArray_AddUninitialized_TESObjectDOOR_2 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkClearQuickContainerEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectDOOR_2

// @f4 0x140342b20
namespace ns_BSTArray_AddUninitialized_TESObjectDOOR_3 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDoorLockpick_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESObjectDOOR_3

// @f4 0x140342b60
namespace ns_BSTArray_Clear_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectDOOR

// @f4 0x140342b90
namespace ns_BSTArray_Clear_TESObjectDOOR_2 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkClearQuickContainerEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESObjectDOOR_2

// @f4 0x140342bc0
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDoorLockpick_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140342bf0
namespace ns_BSTOptional_AutoLoadDoorRolloverData_ClearValue {
extern "C" {
    void BSFixedStringCS_dtor(void* param);
}

struct TargetObject {
    uint64_t unk_field_00;
    uint64_t unk_field_08;
    uint8_t flag_10;
};

void BSTOptional_AutoLoadDoorRolloverData_ClearValue(TargetObject* self) {
    if (self->flag_10 != 0) {
        BSFixedStringCS_dtor((uint8_t*)self + 8);
        self->flag_10 = 0;
    }
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_ClearValue

// @f4 0x140342c60
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_Create {
class MemoryManager;
class TESObjectDOOR;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectDOOR* TESObjectDOOR_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectDOOR* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectDOOR* ConcreteFormFactory<TESObjectDOOR, static_cast<ENUM_FORM_ID>(32)>::DoCreate()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x150;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return TESObjectDOOR_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_Create

// @f4 0x140342cf0
namespace ns_BSTArray_DestructItems_TESObjectDOOR {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESObjectDOOR()
{
}
}   // namespace ns_BSTArray_DestructItems_TESObjectDOOR

// @f4 0x140342d00
namespace ns_BSTOptional_AutoLoadDoorRolloverData_DestructValue {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void BSFixedStringCS_dtor(void* apThis);

void BSTOptional_AutoLoadDoorRolloverData_DestructValue(Object* apThis)
{
	BSFixedStringCS_dtor(&apThis->k8);
	apThis->u10 = 0;
}
}   // namespace ns_BSTOptional_AutoLoadDoorRolloverData_DestructValue

// @f4 0x140342d30
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectDOORFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x20);
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormID

// @f4 0x140342d40
namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_TESObjectDOOR_32_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteFormFactory_TESObjectDOOR_32_GetFormName

// @f4 0x140342d50
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_TESForm_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_GetIndex

// @f4 0x140342d60
namespace ns_DoorTeleportData_GetInstant {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 1;
	unsigned char ucField : 1;
};

bool DoorTeleportData_GetInstant(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_DoorTeleportData_GetInstant

// @f4 0x140342d70
namespace ns_TESForm_GetNonOccluder {
// src: reasoned - flag bit 4 of the word at +0x10.
struct FlaggedObject
{
	bool TESForm_GetNonOccluder() const;

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint32_t flags;  // 10
};

bool FlaggedObject::TESForm_GetNonOccluder() const
{
	return (flags >> 4) & 1 ? true : false;
}
}   // namespace ns_TESForm_GetNonOccluder

// @f4 0x140342d80
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectDOORFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x3);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectCategory

// @f4 0x140342d90
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectName

// @f4 0x140342da0
namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectDOOR factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectDOORFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x4);
}
}   // namespace ns_ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_GetObjectType

// @f4 0x140342db0
namespace ns_DoorTeleportData_GetRelativePosition {
struct Flags
{
	char pad00[0x24];
	unsigned char ucLow : 2;
	unsigned char ucField : 1;
};

bool DoorTeleportData_GetRelativePosition(const Flags* apThis)
{
	return apThis->ucField;
}
}   // namespace ns_DoorTeleportData_GetRelativePosition

// @f4 0x140342dc0
namespace ns_ProcessLists_GetUpdateInPlayerCell {
// movzx eax, byte ptr [rcx + 0x217]. // src: reasoned name

unsigned char ProcessLists_GetUpdateInPlayerCell(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x217);
}
}   // namespace ns_ProcessLists_GetUpdateInPlayerCell

// @f4 0x140342dd0
namespace ns_BSTSingletonSDM_KillSDM_TESObjectDOOR {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_60_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_60_global) {
        BSTSingletonSDMBase_pinstanceS_60_global->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_60_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TESObjectDOOR

// @f4 0x140342e00
namespace ns_BSTSingletonSDM_KillSDM_TESObjectDOOR_2 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* BSTSingletonSDMBase_pinstanceS_59_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_59_global) {
        BSTSingletonSDMBase_pinstanceS_59_global->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        BSTSingletonSDMBase_pinstanceS_59_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TESObjectDOOR_2

// @f4 0x140342e30
namespace ns_BSTSingletonSDMBase_KillSDM_TESObjectDOOR {
// BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
};

extern BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent* BSTSingletonSDMBase_pinstanceS_60_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent>>>>
struct BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_60_global) {
        BSTSingletonSDMBase_pinstanceS_60_global->~BSTGlobalEvent_EventSourceAutoLoadDoorRolloverEvent();
        BSTSingletonSDMBase_pinstanceS_60_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TESObjectDOOR

// @f4 0x140342e60
namespace ns_BSTSingletonSDMBase_KillSDM_TESObjectDOOR_2 {
// BSTGlobalEvent::EventSource<ClearQuickContainerEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceClearQuickContainerEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
};

extern BSTGlobalEvent_EventSourceClearQuickContainerEvent* BSTSingletonSDMBase_pinstanceS_59_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ClearQuickContainerEvent>>>>
struct BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceClearQuickContainerEventSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_59_global) {
        BSTSingletonSDMBase_pinstanceS_59_global->~BSTGlobalEvent_EventSourceClearQuickContainerEvent();
        BSTSingletonSDMBase_pinstanceS_59_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TESObjectDOOR_2

// @f4 0x140342e90
namespace ns_BSTArray_MoveItems_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectDOOR

// @f4 0x140342ec0
namespace ns_BSTArray_MoveItems_TESObjectDOOR_2 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkClearQuickContainerEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkClearQuickContainerEvent*));
}
}   // namespace ns_BSTArray_MoveItems_TESObjectDOOR_2

// @f4 0x140342ef0
namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDoorLockpick_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDoorLockpick_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_DoorLockpick_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140342f20
namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AutoLoadDoorRolloverEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AutoLoadDoorRolloverEvent_Notify

// @f4 0x140343220
namespace ns_BSTEventSource_ClearQuickContainerEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ClearQuickContainerEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ClearQuickContainerEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ClearQuickContainerEvent_Notify

// @f4 0x140343520
namespace ns_BSTEventSource_DoorLockpick_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DoorLockpick_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DoorLockpick_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_Notify

// @f4 0x140343950
namespace ns_NormalDoorFadeCallback_OnFadeComplete {
extern void TESObjectDOOR_HandlePlayerTeleport(void *object, const uint32_t *handle);
// src: RTTI for NormalDoorFadeCallback, reasoned forwarding of the stored
// handle.
void InvokeDoorFadeCallback(const void *callback) {
  const uint8_t *data = static_cast<const uint8_t *>(callback);
  void *object = *reinterpret_cast<void *const *>(data + 0x10);
  if (object) {
    uint32_t handle = *reinterpret_cast<const uint32_t *>(data + 0x18);
    TESObjectDOOR_HandlePlayerTeleport(object, &handle);
  }
}
}   // namespace ns_NormalDoorFadeCallback_OnFadeComplete

// @f4 0x140343980
namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct AutoLoadDoorRolloverEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >* BSTSingletonSDMBase_pinstanceS_60;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<AutoLoadDoorRolloverEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_60) {
        BSTSingletonSDMBase_pinstanceS_60->~EventSource();
        BSTSingletonSDMBase_pinstanceS_60 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_AutoLoadDoorRolloverEvent_ProcessEvent

// @f4 0x1403439c0
namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct ClearQuickContainerEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<ClearQuickContainerEvent >* BSTSingletonSDMBase_pinstanceS_59;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ClearQuickContainerEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->UnregisterSink(this);
    if (BSTSingletonSDMBase_pinstanceS_59) {
        BSTSingletonSDMBase_pinstanceS_59->~EventSource();
        BSTSingletonSDMBase_pinstanceS_59 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace ns_BSTGlobalEvent_EventSource_ClearQuickContainerEvent_ProcessEvent

// @f4 0x140343b10
namespace ns_ActorValue_QLOCKPICKING {
// ActorValue_QLOCKPICKING: the pointer at +0x138 of the object BSTSingletonImplicit_ActorValue_QInstance returns.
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
    void*    value;  // 138
};

Inner* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QLOCKPICKING()
{
    return BSTSingletonImplicit_ActorValue_QInstance()->value;
}
}   // namespace ns_ActorValue_QLOCKPICKING

// @f4 0x140343b60
namespace ns_BSTEventSource_DoorLockpick_Event_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_DoorLockpick_Event_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_DoorLockpick_Event_RegisterSink

// @f4 0x140343d10
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140343db0
namespace ns_BSTArray_RemoveFast_TESObjectDOOR {
struct BSTEventSinkAutoLoadDoorRolloverEvent;  // BSTEventSink<AutoLoadDoorRolloverEvent>

// BSTArray<BSTEventSink<AutoLoadDoorRolloverEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAutoLoadDoorRolloverEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectDOOR(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkAutoLoadDoorRolloverEventPtrArray::BSTArray_RemoveFast_TESObjectDOOR(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkAutoLoadDoorRolloverEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectDOOR

// @f4 0x140343e10
namespace ns_BSTArray_RemoveFast_TESObjectDOOR_2 {
struct BSTEventSinkClearQuickContainerEvent;  // BSTEventSink<ClearQuickContainerEvent>

// BSTArray<BSTEventSink<ClearQuickContainerEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkClearQuickContainerEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectDOOR_2(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkClearQuickContainerEventPtrArray::BSTArray_RemoveFast_TESObjectDOOR_2(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkClearQuickContainerEvent*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectDOOR_2

// @f4 0x140343e70
namespace ns_BSTArray_RemoveFast_TESObjectDOOR_3 {
struct BSTEventSinkDoorLockpick_Event;  // BSTEventSink<DoorLockpick::Event>

// BSTArray<BSTEventSink<DoorLockpick::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDoorLockpick_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast_TESObjectDOOR_3(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkDoorLockpick_EventPtrArray::BSTArray_RemoveFast_TESObjectDOOR_3(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkDoorLockpick_Event*));
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_TESObjectDOOR_3

// @f4 0x140343ed0
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESForm {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESForm(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESForm(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_TESForm

// @f4 0x140343f60
namespace ns_PlayerCharacter_SetForceActivateRef {
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Target {
    uint8_t unk00[0xa58];
    uint32_t unk0a58;
};

struct Source {
    uint8_t unk00[0x28];
    uint32_t unk28;
};

extern "C" void PlayerCharacter_SetForceActivateRef(Target* self, Source* src)
{
    uint32_t value;
    if (src != nullptr && (src->unk28 & 0x3ff) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value);
    }
    self->unk0a58 = value;
}
}   // namespace ns_PlayerCharacter_SetForceActivateRef

// @f4 0x1429c5d40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR

// @f4 0x1429c5d70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectDOOR {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectDOOR(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESObjectDOOR

// @f4 0x1429c5d80
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESObjectDOOR {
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
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_TESObjectDOOR

// @f4 0x1429c5dd0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR

// @f4 0x1429c5de0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2

// @f4 0x1429c5df0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3

// @f4 0x1429c5e00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4

// @f4 0x1429c5e10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5

// @f4 0x1429c5e20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6

// @f4 0x1429c5e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7

// @f4 0x1429c5e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8

// @f4 0x1429c5e50
namespace ns_init_DEG_15_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float real_41700000;
extern float DEG_15_TESObjectDOOR;

void init_DEG_15_TESObjectDOOR()
{
	DEG_15_TESObjectDOOR = real_41700000 * DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_DEG_15_TESObjectDOOR

// @f4 0x1429c5e70
namespace ns_init_DEG_1_TESObjectDOOR {
extern float DEG_TO_RAD_TESObjectDOOR;
extern float DEG_1_TESObjectDOOR;

void init_DEG_1_TESObjectDOOR()
{
    DEG_1_TESObjectDOOR = DEG_TO_RAD_TESObjectDOOR;
}
}   // namespace ns_init_DEG_1_TESObjectDOOR

// @f4 0x1429c5e90
namespace ns_init_DOORregister {
extern unsigned char DOORregister[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsDOOR();

void init_DOORregister()
{
    RegisterComponentAccessFunction_ctor(DOORregister, 0x20, GetComponentsDOOR);
}
}   // namespace ns_init_DOORregister

// @f4 0x1429c5eb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectDOOR {
extern unsigned char EmptyIdentifierSC_TESObjectDOOR[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectDOOR()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESObjectDOOR, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESObjectDOOR

// @f4 0x1429c5ec0
namespace ns_init_KeywordNoPackageLockUnlockDO_SC {
struct Setting;
extern Setting KeywordNoPackageLockUnlockDO_SC;
extern const char string_166[];

void BGSDefaultObject_ctor(Setting* setting, const char* name, uint8_t kind, const char* description);
void atexit_KeywordNoPackageLockUnlockDO_SC();
void atexit_atonexit(void (*cleanup)());

void init_KeywordNoPackageLockUnlockDO_SC()
{
    BGSDefaultObject_ctor(&KeywordNoPackageLockUnlockDO_SC, "KeywordNoPackageLockUnlock_DO", 4, string_166);
    atexit_atonexit(atexit_KeywordNoPackageLockUnlockDO_SC);
}
}   // namespace ns_init_KeywordNoPackageLockUnlockDO_SC

// @f4 0x1429c5f00
namespace ns_init_TransitionCellBoundObject {
struct Setting;
struct Default;

extern Setting TransitionCellBoundObject;
extern Default string_165;

void BGSDefaultObject_ctor(Setting* object, const char* name, uint8_t formType, Default* defaults);
void atexit_TransitionCellBoundObject();                   // exit-time clean-up for this initialiser
int  atexit_atonexit(void (*function)()); // atexit

// Start-up initialiser for the "TransitionCellBoundObject_DO" default object.
void init_TransitionCellBoundObject()
{
    BGSDefaultObject_ctor(&TransitionCellBoundObject, "TransitionCellBoundObject_DO", 0x1B, &string_165);
    atexit_atonexit(atexit_TransitionCellBoundObject);
}
}   // namespace ns_init_TransitionCellBoundObject

// @f4 0x1429c5f40
namespace ns_init_TransitionCellEnterEffect {
extern unsigned char TransitionCellEnterEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_TransitionCellEnterEffect();

void init_TransitionCellEnterEffect()
{
    BGSDefaultObject_ctor(TransitionCellEnterEffect, "TransitionCellEnterEffect_DO", 0x5d, "This image space effect is played on entering an transition cell.");
    atexit_atonexit(atexit_TransitionCellEnterEffect);
}
}   // namespace ns_init_TransitionCellEnterEffect

// @f4 0x1429c5f80
namespace ns_init_TransitionCellExitEffect {
extern unsigned char TransitionCellExitEffect[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_TransitionCellExitEffect();

void init_TransitionCellExitEffect()
{
    BGSDefaultObject_ctor(TransitionCellExitEffect, "TransitionCellExitEffect_DO", 0x5d, "This image space effect is played on exiting an transition cell.");
    atexit_atonexit(atexit_TransitionCellExitEffect);
}
}   // namespace ns_init_TransitionCellExitEffect

// @f4 0x1429c6110
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR {
extern float fHk2BSScaleSC_TESObjectDOOR;
extern float fBS2HkScaleSC_TESObjectDOOR;

float init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR()
{
    fBS2HkScaleSC_TESObjectDOOR = 1.0f / fHk2BSScaleSC_TESObjectDOOR;
    return 1.0f / fHk2BSScaleSC_TESObjectDOOR;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESObjectDOOR

// @f4 0x1429c6130
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR {
extern float DEG_15_TESObjectDOOR;
extern float fMaxAngleToConsiderForwardC_TESObjectDOOR;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR()
{
    fMaxAngleToConsiderForwardC_TESObjectDOOR = DEG_15_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESObjectDOOR

// @f4 0x1429c6150
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR {
extern float DEG_15_TESObjectDOOR;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR = DEG_15_TESObjectDOOR;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TESObjectDOOR

// @f4 0x1429c61e0
namespace ns_init_fNormalDoorFadeWait {
class Setting;

extern __declspec(thread) unsigned int etMemContextS_2;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS_2;
    etMemContextS_2 = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS_2 = uiSaved;
}

extern Setting fNormalDoorFadeWait_2;
void DestroyINISetting_fNormalDoorFadeWait_General();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fNormalDoorFadeWait:General"
void InitINISetting_fNormalDoorFadeWait_General()
{
    INISettingCollection::Register(&fNormalDoorFadeWait_2, 0.01f);
    atexit_atonexit(DestroyINISetting_fNormalDoorFadeWait_General);
}
}   // namespace ns_init_fNormalDoorFadeWait

// @f4 0x1429c62c0
namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float fSmallAngleS_TESObjectDOOR;

void init_Movement_Constants_fSmallAngleS_TESObjectDOOR()
{
    fSmallAngleS_TESObjectDOOR = DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESObjectDOOR

// @f4 0x1429c62e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR {
extern float DEG_1_TESObjectDOOR;
extern float fSmallAngleSpeedS_TESObjectDOOR;

void init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR()
{
    fSmallAngleSpeedS_TESObjectDOOR = DEG_1_TESObjectDOOR;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESObjectDOOR

// @f4 0x1429c6300
namespace ns_init_sDoorFactory {
extern void* sDoorFactory;
extern void* ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sDoorFactory();
int atexit_atonexit(void (*apFunc)());

void init_sDoorFactory()
{
	IFormFactory_RegisterFormFactory(0x20, &sDoorFactory);
	sDoorFactory = ConcreteObjectFormFactory_TESObjectDOOR_32_4_3_vftable;
	atexit_atonexit(atexit_sDoorFactory);
}
}   // namespace ns_init_sDoorFactory

// @f4 0x1429c6390
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR {
extern "C" float fBS2HkScaleSC_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESObjectDOOR;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESObjectDOOR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR()
{
    float v = fBS2HkScaleSC_TESObjectDOOR;
    vBS2HkScaleSC_TESObjectDOOR = v;
    vBS2HkScaleSC_m128_f32_1_TESObjectDOOR = v;
    vBS2HkScaleSC_m128_f32_2_TESObjectDOOR = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESObjectDOOR

// @f4 0x1429c63c0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR {
extern "C" float fHk2BSScaleSC_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_m128_f32_1_TESObjectDOOR;
extern "C" float vHk2BSScaleSC_m128_f32_2_TESObjectDOOR;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR()
{
    float v = fHk2BSScaleSC_TESObjectDOOR;
    vHk2BSScaleSC_TESObjectDOOR = v;
    vHk2BSScaleSC_m128_f32_1_TESObjectDOOR = v;
    vHk2BSScaleSC_m128_f32_2_TESObjectDOOR = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESObjectDOOR

// @f4 0x142b65150
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESObjectDOOR

// @f4 0x142b651b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR

// @f4 0x142b651c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_2

// @f4 0x142b651d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_3

// @f4 0x142b651e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_4

// @f4 0x142b651f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_5

// @f4 0x142b65200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_6

// @f4 0x142b65210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_7

// @f4 0x142b65220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESObjectDOOR_8

// @f4 0x142b65230
namespace ns_atexit_KeywordNoPackageLockUnlockDO_SC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KeywordNoPackageLockUnlockDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_KeywordNoPackageLockUnlockDO_SC() { BGSDefaultObject_dtor(&KeywordNoPackageLockUnlockDO_SC); }
}   // namespace ns_atexit_KeywordNoPackageLockUnlockDO_SC

// @f4 0x142b65240
namespace ns_atexit_TransitionCellBoundObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellBoundObject;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellBoundObject() { BGSDefaultObject_dtor(&TransitionCellBoundObject); }
}   // namespace ns_atexit_TransitionCellBoundObject

// @f4 0x142b65250
namespace ns_atexit_TransitionCellEnterEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellEnterEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellEnterEffect() { BGSDefaultObject_dtor(&TransitionCellEnterEffect); }
}   // namespace ns_atexit_TransitionCellEnterEffect

// @f4 0x142b65260
namespace ns_atexit_TransitionCellExitEffect {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TransitionCellExitEffect;
void BGSDefaultObject_dtor(void *object);

void atexit_TransitionCellExitEffect() { BGSDefaultObject_dtor(&TransitionCellExitEffect); }
}   // namespace ns_atexit_TransitionCellExitEffect

// @f4 0x142b65270
namespace ns_atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_TESObjectDOOR(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_TESObjectDOOR;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_TESObjectDOOR;
extern ElementArray evtSource_pSinksA_pBuffer_TESObjectDOOR;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_TESObjectDOOR(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_TESObjectDOOR);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_TESObjectDOOR);
    DestroyArray(&evtSource_pSinksA_pBuffer_TESObjectDOOR);
}
}   // namespace ns_atexit_DoorLockpick_anonymous_namespace_QEventSource_evtSource

// @f4 0x142b65460
namespace ns_atexit_fNormalDoorFadeWait {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fNormalDoorFadeWait:General".
extern SettingT<INISettingCollection> fNormalDoorFadeWait_2;

// Exit-time destructor of the INI setting "fNormalDoorFadeWait:General".  src: STRING "fNormalDoorFadeWait:General" (the setting's key)
void DestroyINISetting_fNormalDoorFadeWait_General()
{
    fNormalDoorFadeWait_2.~SettingT();
}
}   // namespace ns_atexit_fNormalDoorFadeWait
