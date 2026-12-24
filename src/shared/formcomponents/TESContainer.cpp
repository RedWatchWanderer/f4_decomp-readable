// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14014e1a0
namespace ns_lambda_3763db3e_ctor_TESContainer {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_TESContainer(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_TESContainer

// @f4 0x14014e1c0
namespace ns_lambda_3763db3e_operator_call_TESContainer {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_TESContainer(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_TESContainer(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_TESContainer

// @f4 0x14014e200
namespace ns_lambda_3917b636_ctor_TESContainer {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_TESContainer(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_TESContainer

// @f4 0x14014e210
namespace ns_lambda_3917b636_operator_call_TESContainer {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_TESContainer(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_TESContainer

// @f4 0x14014e260
namespace ns_lambda_4b841932_operator_call_TESContainer {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_TESContainer(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_TESContainer

// @f4 0x14014e2b0
namespace ns_ContainerObject_dtor {
struct MemoryManager;
struct OwnedRecord;

struct RecordHolder
{
    void* owner;
    void* context;
    OwnedRecord* record;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void ContainerItemExtra_dtor(OwnedRecord* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

void ContainerObject_dtor(RecordHolder* holder)
{
    OwnedRecord* record = holder->record;
    if (record)
    {
        ContainerItemExtra_dtor(record);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
    }
}
}   // namespace ns_ContainerObject_dtor

// @f4 0x14014e310
namespace ns_ContainerObject_InitItem {
uint64_t TESForm_GetFile(uint64_t, uint32_t);
uint64_t TESForm_AddCompileIndex(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t ContainerItemExtra_InitItem(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_6c)(uint64_t);

extern unsigned char TESBoundObject_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

void ContainerObject_InitItem(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value101 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    outputValue1 = value101;
    const uint64_t callResult291 = TESForm_GetFile(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
    TESForm_AddCompileIndex(reinterpret_cast<uintptr_t>(&outputValue1), callResult291);
    const uint32_t value471 = outputValue1;
    const uint64_t callResult511 = TESForm_GetFormByNumericID(value471);
    const uint64_t callResult831 = RTDynamicCast(callResult511, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(TESBoundObject_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult831;
    if (!(callResult831 != 0)) {
        if (!(arg2 == 0)) {
            const uint64_t value1021 = *reinterpret_cast<const uint64_t*>(arg2);
            (*reinterpret_cast<const MemberCallback_6c*>(value1021 + 0x1c8))(arg2);
        }
    }
    const uint64_t value1141 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1141 == 0)) {
        ContainerItemExtra_InitItem(value1141, arg2);
    }
}
}   // namespace ns_ContainerObject_InitItem

// @f4 0x14014e3b0
namespace ns_ContainerObject_Compare {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned __int64 u10;
};

unsigned char ContainerItemExtra_IsDefault(unsigned __int64);
unsigned char ContainerItemExtra_Compare(unsigned __int64, unsigned __int64);

unsigned char ContainerObject_Compare(Object* apThis, Arg1* apArg1)
{
	if (!apArg1)
	{
	return 1;
	}
	if (apThis->u0 != apArg1->u0)
	{
	return 1;
	}
	if (apThis->u8 != apArg1->u8)
	{
	return 1;
	}
	unsigned __int64 v0 = apThis->u10;
	if (v0)
	{
	unsigned char r0 = ContainerItemExtra_IsDefault(v0);
	if (!(unsigned char)r0)
	{
	if (!apArg1->u10)
	{
	return 1;
	}
	}
	}
	if (!apThis->u10)
	{
	unsigned __int64 v1 = apArg1->u10;
	if (v1)
	{
	unsigned char r1 = ContainerItemExtra_IsDefault(v1);
	if (!(unsigned char)r1)
	{
	return 1;
	}
	}
	}
	unsigned __int64 v2 = apThis->u10;
	if (v2)
	{
	unsigned __int64 v3 = apArg1->u10;
	if (v3)
	{
	unsigned char r2 = ContainerItemExtra_Compare(v2, v3);
	if ((unsigned char)r2)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_ContainerObject_Compare

// @f4 0x14014e520
namespace ns_TESContainer_ctor {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
};
extern void* TESContainer_vftable[];

Object* TESContainer_ctor(Object* apThis)
{
	apThis->pVtable = TESContainer_vftable;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace ns_TESContainer_ctor

// @f4 0x14014e540
namespace ns_TESContainer_dtor {
// TESContainer destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct TESContainer;

void TESContainer_FreeObjectList(TESContainer* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct TESContainer : BaseFormComponent
{
    ~TESContainer();
};

TESContainer::~TESContainer()
{
    TESContainer_FreeObjectList(this);
}
}   // namespace ns_TESContainer_dtor

// @f4 0x14014e570
namespace ns_TESContainer_InitializeDataComponent {
// Does nothing (an empty override or callback).
void TESContainer_InitializeDataComponent()
{
}
}   // namespace ns_TESContainer_InitializeDataComponent

// @f4 0x14014e580
namespace ns_TESContainer_ClearDataComponent {
// src: PC_PDB_2019 0x14014e580
class TESContainer : public BaseFormComponent
{
public:
    virtual void ClearDataComponent() override;
    void FreeObjectList();
};

// src: PC_PDB_2019 0x14014e580
void TESContainer::ClearDataComponent()
{
    FreeObjectList();
}
}   // namespace ns_TESContainer_ClearDataComponent

// @f4 0x14014e700
namespace ns_TESContainer_InitComponent {
// TESContainer::InitComponent  // src: PDB 1.10.155

extern unsigned tls_index;                     // _tls_index
extern "C" __declspec(thread) int etMemContextS_2;   // dynamic-initialization guard
extern "C" unsigned char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern "C" unsigned MemoryManager_Instance_uiinitFence;                 // MemoryManager initFence

extern "C" void ContainerObject_InitItem(void* object, void* owner);                  // ContainerObject::InitItem  // src: PDB 1.10.155
extern "C" void ContainerItemExtra_dtor(void* extra);                                // ContainerItemExtra destructor  // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* fence);                  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* object, int zero);       // MemoryManager::Deallocate  // src: PDB 1.10.155

struct ContainerObject {       // src: PDB 1.10.155
    void* vtable;
    void* pObj;                 // 0x8
    void* pItemExtra;           // 0x10
};

// Saves the thread-local allocation tag when constructed.
struct AllocationTagScope {
    int saved;
    AllocationTagScope(int tag) : saved(etMemContextS_2) { etMemContextS_2 = tag; }
};

struct __declspec(align(8)) TESContainer { // src: PDB 1.10.155
    void* vtable;
    ContainerObject** pContainerObjectsA;  // 0x8
    unsigned int uiNumContainerObjects;    // 0x10
    void InitComponent(void* apOwner);     // TESContainer::InitComponent  // src: PDB 1.10.155
};

void TESContainer::InitComponent(void* apOwner)
{
    AllocationTagScope scope(98);

    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* item = pContainerObjectsA[i];
        if (item != nullptr)
        {
            ContainerObject_InitItem(item, apOwner);
            if (item->pObj != nullptr)
                continue;
        }

        unsigned int slot = i;
        if (i < uiNumContainerObjects - 1)
        {
            do
            {
                unsigned int next = slot + 1;
                pContainerObjectsA[slot] = pContainerObjectsA[next];
                slot = next;
            } while (slot < uiNumContainerObjects - 1);
        }
        --uiNumContainerObjects;
        --i;

        if (item != nullptr)
        {
            void* extra = item->pItemExtra;
            if (extra != nullptr)
            {
                ContainerItemExtra_dtor(extra);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, extra, 0);
            }
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, item, 0);
        }
    }

    if (uiNumContainerObjects == 0)
    {
        ContainerObject** objects = pContainerObjectsA;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, objects, 0);
    }

    etMemContextS_2 = scope.saved;
}
}   // namespace ns_TESContainer_InitComponent

// @f4 0x14014ee70
namespace ns_TESContainer_RemoveContainerObject {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t etMemContextS_2;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = saved; }

    int32_t saved;
};

class ContainerItemExtra;
void ContainerItemExtra_dtor(ContainerItemExtra* extra);

struct ContainerObject {
    int i_count;
    void* pObj;
    ContainerItemExtra* pItemExtra;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
    void RemoveContainerObject(ContainerObject* apCObj);
};

// src: PC_PDB_2019 0x14014ee70
void TESContainer::RemoveContainerObject(ContainerObject* apCObj)
{
    MemoryContextScope scope(0x62);
    if (apCObj) {
        for (unsigned int i = 0; i < uiNumContainerObjects; i++) {
            if (pContainerObjectsA[i] == apCObj) {
                for (; i < uiNumContainerObjects - 1; i++) {
                    pContainerObjectsA[i] = pContainerObjectsA[i + 1];
                }
                unsigned int c = uiNumContainerObjects;
                uiNumContainerObjects = c - 1;
                i = c;
            }
        }
        ContainerItemExtra* extra = apCObj->pItemExtra;
        if (extra) {
            ContainerItemExtra_dtor(extra);
            GetMemoryManager().Deallocate(extra, false);
        }
        GetMemoryManager().Deallocate(apCObj, false);
    }
    scope.Restore();
}
}   // namespace ns_TESContainer_RemoveContainerObject

// @f4 0x14014eff0
namespace ns_TESContainer_HasObject_TESObject {
struct Entry
{
    uint8_t unknown000[0x14];
    uint32_t unknown014;
};

struct Wrapper
{
    uint8_t unknown000[0x8];
    Entry* entry;
};

struct Object
{
    uint8_t unknown000[0x8];
    Wrapper** wrappers;
    uint32_t count;
};

bool TESContainer_HasObject_TESObject(Object* object, Entry* target)
{
    if (target != 0)
    {
        uint32_t count = object->count;
        uint32_t wanted = target->unknown014;
        bool found = false;
        for (uint32_t index = 0; index < count; ++index)
        {
            Wrapper* wrapper = object->wrappers[index];
            if (wrapper->entry->unknown014 == wanted)
            {
                found = true;
                index = count;
            }
        }
        return found;
    }
    return false;
}
}   // namespace ns_TESContainer_HasObject_TESObject

// @f4 0x1429abbf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x1429abc20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESContainer

// @f4 0x1429abc30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESContainer(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer

// @f4 0x1429abc40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2

// @f4 0x1429abc50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3

// @f4 0x1429abc60
namespace ns_init_ClipboardContainer {
void atexit_ClipboardContainer();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object ClipboardContainer is statically initialised with the TESContainer vtable)
// Registers the exit-time destructor of that TESContainer object.
int RegisterExitDestructor_TESContainer()
{
    return atexit_atonexit(atexit_ClipboardContainer);
}
}   // namespace ns_init_ClipboardContainer

// @f4 0x1429abc70
namespace ns_init_DEG_15_TESContainer {
extern float DEG_1_TESContainer;
extern float DEG_15_TESContainer;

// Derives one global setting from another at startup.
void init_DEG_15_TESContainer()
{
    DEG_15_TESContainer = DEG_1_TESContainer * 15.0f;
}
}   // namespace ns_init_DEG_15_TESContainer

// @f4 0x1429abc90
namespace ns_init_DEG_1_TESContainer {
extern float DEG_TO_RAD_TESContainer;
extern float DEG_1_TESContainer;

void init_DEG_1_TESContainer()
{
    DEG_1_TESContainer = DEG_TO_RAD_TESContainer;
}
}   // namespace ns_init_DEG_1_TESContainer

// @f4 0x1429abcb0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer {
extern unsigned char EmptyIdentifierSC_TESContainer[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_TESContainer, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TESContainer

// @f4 0x1429abcc0
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer {
extern float fHk2BSScaleSC_TESContainer;
extern float fBS2HkScaleSC_TESContainer;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_TESContainer()
{
    fBS2HkScaleSC_TESContainer = 1.0f / fHk2BSScaleSC_TESContainer;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESContainer

// @f4 0x1429abce0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer {
extern float DEG_15_TESContainer;
extern float fMaxAngleToConsiderForwardC_TESContainer;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer()
{
    fMaxAngleToConsiderForwardC_TESContainer = DEG_15_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESContainer

// @f4 0x1429abd00
namespace ns_init_Movement_Constants_fSmallAngleS_TESContainer {
extern float DEG_1_TESContainer;
extern float fSmallAngleS_TESContainer;

void init_Movement_Constants_fSmallAngleS_TESContainer()
{
    fSmallAngleS_TESContainer = DEG_1_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESContainer

// @f4 0x1429abd20
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer {
extern float DEG_1_TESContainer;
extern float fSmallAngleSpeedS_TESContainer;

void init_Movement_Constants_fSmallAngleSpeedS_TESContainer()
{
    fSmallAngleSpeedS_TESContainer = DEG_1_TESContainer;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESContainer

// @f4 0x1429abd40
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer {
extern "C" float fBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_1_TESContainer;
extern "C" float vBS2HkScaleSC_m128_f32_2_TESContainer;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_TESContainer()
{
    float v = fBS2HkScaleSC_TESContainer;
    vBS2HkScaleSC_TESContainer = v;
    vBS2HkScaleSC_m128_f32_1_TESContainer = v;
    vBS2HkScaleSC_m128_f32_2_TESContainer = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESContainer

// @f4 0x1429abd70
namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC_TESContainer;
extern Vector3 vHk2BSScaleSC_TESContainer;

void init_bhkConvert_vHk2BSScaleSC_TESContainer()
{
    const float component = fHk2BSScaleSC_TESContainer;
    vHk2BSScaleSC_TESContainer.x = component;
    vHk2BSScaleSC_TESContainer.y = component;
    vHk2BSScaleSC_TESContainer.z = component;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TESContainer

// @f4 0x142b57ab0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESContainer

// @f4 0x142b57b10
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer

// @f4 0x142b57b20
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_2

// @f4 0x142b57b30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_TESContainer_3

// @f4 0x142b57b40
namespace ns_atexit_ClipboardContainer {
extern void* ClipboardContainer;
extern void* TESContainer_vftable[];
extern void* BaseFormComponent_vftable[];
void TESContainer_FreeObjectList(void* apThis);

void atexit_ClipboardContainer()
{
	ClipboardContainer = TESContainer_vftable;
	TESContainer_FreeObjectList(&ClipboardContainer);
	ClipboardContainer = BaseFormComponent_vftable;
}
}   // namespace ns_atexit_ClipboardContainer
