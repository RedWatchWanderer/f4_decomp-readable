// Functions of shared/formcomponents/BGSDestructibleObjectForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"

// @f4 0x140139240
namespace ns_DestructibleObjectStage_dtor {
uint64_t BSFixedString_dtor(uint64_t);
class DispatchInterface_1a {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t DestructibleObjectStage_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 == 0) {
        return BSFixedString_dtor(arg1 + 0x28);
    }
    reinterpret_cast<DispatchInterface_1a*>(value1)->Invoke(1);
    return BSFixedString_dtor(arg1 + 0x28);
}
}   // namespace ns_DestructibleObjectStage_dtor

// @f4 0x1401392e0
namespace ns_DestructibleObjectStage_Copy {
// Copy-assignment of a polymorphic record with a smart pointer and an owned array.
// src: reasoned name

extern "C" {
    void MemoryManager_UpdateInitState(void* manager, void* state);
    void* MemoryManager_Allocate(void* manager, uint32_t size, uint32_t count, uint32_t flags);
    void* BGSModelMaterialSwap_ctor(void* block);
    void BSFixedString_operator_assign_BSFixedString(void* dst, void* src);
}

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

struct Clonable {
    virtual void Release(uint32_t amount) = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void CopyFrom(void* other) = 0;
};

struct OwnedArray {
    uint32_t size;
};

struct Record {
    uint8_t f00;
    uint8_t f01;
    uint8_t f02;
    uint8_t pad03;
    uint32_t f04;
    uint64_t f08;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad1c;
    Clonable* ptr20;
    OwnedArray arr28;
};

void DestructibleObjectStage_Copy(Record* self, Record* src)
{
    if (!src) return;

    self->f01 = src->f01;
    self->f04 = src->f04;
    self->f00 = src->f00;
    self->f02 = src->f02;
    self->f08 = src->f08;
    self->f10 = src->f10;
    self->f18 = src->f18;

    if (self->ptr20) {
        self->ptr20->Release(1);
        self->ptr20 = nullptr;
    }

    if (src->ptr20) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* block = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x40, 0, 0);
        Clonable* clone = nullptr;
        if (block)
            clone = static_cast<Clonable*>(BGSModelMaterialSwap_ctor(block));
        self->ptr20 = clone;
        Clonable*& target = self->ptr20;
        target->CopyFrom(src->ptr20);
    }

    BSFixedString_operator_assign_BSFixedString(&self->arr28, &src->arr28);
}
}   // namespace ns_DestructibleObjectStage_Copy

// @f4 0x1401393d0
namespace ns_DestructibleObjectStage_CheckReplacementModel {
int BSFixedString_QLength(const void* holder);

// Block a reference holder points at; only its first field matters to the callers here.
struct RefHolder
{
    void* block;
};

class RefTarget
{
public:
    virtual void Release(int mode);
    RefHolder holder;
};

// Stand-in layout: only the target pointer at 0x20 is used by this function.
class Wrapper
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    RefTarget* target;
};

void DestructibleObjectStage_CheckReplacementModel(Wrapper* self)
{
    if (!self->target)
        return;
    if (BSFixedString_QLength(&self->target->holder) != 0)
        return;
    if (self->target)
        self->target->Release(1);
    self->target = 0;
}
}   // namespace ns_DestructibleObjectStage_CheckReplacementModel

// @f4 0x140139450
namespace ns_DestructibleObjectData_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    void* data;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

class Releasable {
public:
    virtual void Destroy(uint32_t flags);
};

struct Counted {
    virtual void Destroy(uint32_t flags);
    uint8_t unk08[0x28];
    int32_t refCount;
};

struct Node {
    uint8_t unk00[0x20];
    Releasable* owner;
    BSFixedString name;
};

class NodeTable_DestructibleObjectData_dtor {
public:
    void DestructibleObjectData_dtor();
    uint8_t unk00[4];
    uint8_t count;
    uint8_t unk05[3];
    Node** nodes;
    uint8_t unk10[0x10];
    Counted* shared;
};

void NodeTable_DestructibleObjectData_dtor::DestructibleObjectData_dtor()
{
    for (uint32_t i = 0; i < count; ++i) {
        Node* node = nodes[i];
        if (node) {
            if (node->owner)
                node->owner->Destroy(1);
            node->name.~BSFixedString();
            HeapFree(node);
        }
    }
    HeapFree(nodes);
    Counted* old = shared;
    if (old) {
        uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
        if (remaining == 0)
            old->Destroy(1);
    }
}
}   // namespace ns_DestructibleObjectData_dtor

// @f4 0x140139540
namespace ns_DestructibleObjectMapManager_KillSDM {
class PointerMap
{
public:
	void RemoveAll();
};
PointerMap* Destructible_QDestructibleObjects();

void DestructibleObjectMapManager_KillSDM()
{
	Destructible_QDestructibleObjects()->RemoveAll();
}
}   // namespace ns_DestructibleObjectMapManager_KillSDM

// @f4 0x140139560
namespace ns_BGSDestructibleObjectForm_ctor {
struct BGSDestructibleObjectForm
{
    virtual void unknown000();
    uint64_t unknown008;

    BGSDestructibleObjectForm()
    {
        unknown008 = 0;
    }
};

BGSDestructibleObjectForm* BGSDestructibleObjectForm_ctor(BGSDestructibleObjectForm* object)
{
    object->BGSDestructibleObjectForm::BGSDestructibleObjectForm();
    return object;
}
}   // namespace ns_BGSDestructibleObjectForm_ctor

// @f4 0x140139580
namespace ns_BGSDestructibleObjectForm_dtor {
// BGSDestructibleObjectForm destructor: 40 bytes.
// Class and base names are the game's own (src: RTTI): the destructor
// installs this class's vtable, runs its cleanup call, and the base
// destructor then installs BaseFormComponent's vtable. The shared
// headers do not define either class yet, so only what this function
// needs is declared here.

struct BGSDestructibleObjectForm;

void BGSDestructibleObjectForm_ClearDataComponent(BGSDestructibleObjectForm* self) throw();

struct BaseFormComponent
{
    virtual ~BaseFormComponent() {}
};

struct BGSDestructibleObjectForm : BaseFormComponent
{
    ~BGSDestructibleObjectForm();
};

BGSDestructibleObjectForm::~BGSDestructibleObjectForm()
{
    BGSDestructibleObjectForm_ClearDataComponent(this);
}
}   // namespace ns_BGSDestructibleObjectForm_dtor

// @f4 0x1401395b0
namespace ns_BGSDestructibleObjectForm_KillSDM {
// Does nothing (an empty override or callback).
void BGSDestructibleObjectForm_KillSDM()
{
}
}   // namespace ns_BGSDestructibleObjectForm_KillSDM

// @f4 0x1401395c0
namespace ns_BGSDestructibleObjectForm_InitializeDataComponent {
struct Self {
    long long unk00;
    long long field08;
};

// src: reasoned — clear a qword field at offset 8
void BGSDestructibleObjectForm_InitializeDataComponent(Self* self)
{
    self->field08 = 0;
}
}   // namespace ns_BGSDestructibleObjectForm_InitializeDataComponent

// @f4 0x1401395d0
namespace ns_BGSDestructibleObjectForm_ClearDataComponent {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void DestructibleObjectData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BGSDestructibleObjectForm_ClearDataComponent(void** self) {
    uint8_t* ptr = static_cast<uint8_t*>(self[1]);
    if (ptr != nullptr) {
        DestructibleObjectData_dtor(ptr);
        HeapFree(ptr);
        self[1] = nullptr;
        return;
    }
    self[1] = nullptr;
}
}   // namespace ns_BGSDestructibleObjectForm_ClearDataComponent

// @f4 0x140139950
namespace ns_BGSDestructibleObjectForm_CopyComponent {
// MemoryManager bootstrap state and the shared allocator buffer.  src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* pBuffer, unsigned int* pFence);                       // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* pBuffer, size_t uiSize, unsigned int uiAlign, bool bZeroed); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* pBuffer, void* pBlock, bool bAligned);                // MemoryManager::Deallocate
void BSFixedString_dtor(void* pSelf);                                              // BSFixedString::~BSFixedString
void DestructibleObjectData_dtor(void* pSelf);                                              // DestructibleObjectData::~DestructibleObjectData
void** BGSDestructibleObjectForm_AllocateStages(void* pSelf, unsigned __int8 ucCount);                   // BGSDestructibleObjectForm::AllocateStages
void DestructibleObjectStage_Copy(void* pDest, void* pSource);                                // DestructibleObjectStage::Copy
void BGSTypedFormValuePair_Copy(void** ppDest, void* pSource);                              // BSTArray copy of damage types
void BGSTypedFormValuePair_Clear(void* pDest);                                              // BSTArray clear of damage types

// src: PDB 1.10.155
class BGSModelMaterialSwap
{
public:
    virtual ~BGSModelMaterialSwap();
};

// src: PDB 1.10.155
class DestructibleObjectStage
{
public:
    unsigned __int8 cModelDamageStage;
    unsigned __int8 cHealthPercentage;
    unsigned __int8 cFlags;
    unsigned int iSelfDamagePerSecond;
    void* pExplosion;
    void* pDebris;
    unsigned int iDebrisCount;
    BGSModelMaterialSwap* pReplacementModel;
    BSFixedString cSequenceName;
};

// src: PDB 1.10.155
struct DestructibleObjectData
{
    unsigned int iHealth;
    unsigned __int8 cNumStages;
    unsigned __int8 cFlags;
    DestructibleObjectStage** pStagesArray;
    void* pDamageTypesA;
    int iReplacementModelRefCount;
    void* spPreloadedReplacementModels;
};

// src: PC_PDB_2019 0x140139950
class BaseFormComponent
{
public:
    virtual void BaseFormComponent_CopyComponent_BaseFormComponent_TESForm(BaseFormComponent* apFetch);
};

class BGSDestructibleObjectForm;

// src: PC_PDB_2019 0x140139950
class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* apCopyFC);

    DestructibleObjectData* pData;
};

// src: PC_PDB_2019 0x140139950
void BGSDestructibleObjectForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    BGSDestructibleObjectForm* pCopy = dynamic_cast<BGSDestructibleObjectForm*>(apCopyFC);
    if (pCopy == nullptr)
        return;

    DestructibleObjectData* pCopyData = pCopy->pData;
    if (pCopyData != nullptr)
    {
        if (this->pData == nullptr)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            DestructibleObjectData* pData = (DestructibleObjectData*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, false);
            if (pData != nullptr)
            {
                pData->iHealth = 0;
                pData->cNumStages = 0;
                pData->cFlags = 0;
                pData->pStagesArray = nullptr;
                pData->pDamageTypesA = nullptr;
                pData->iReplacementModelRefCount = 0;
                pData->spPreloadedReplacementModels = nullptr;
            }
            else
            {
                pData = nullptr;
            }
            this->pData = pData;
        }
        else
        {
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
            {
                DestructibleObjectStage* pStage = this->pData->pStagesArray[i];
                if (pStage != nullptr)
                {
                    if (pStage->pReplacementModel != nullptr)
                        delete pStage->pReplacementModel;
                    BSFixedString_dtor(&pStage->cSequenceName);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pStage, false);
                }
            }
            DestructibleObjectStage** ppStages = this->pData->pStagesArray;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ppStages, false);
            this->pData->pStagesArray = nullptr;
        }

        this->pData->cFlags = pCopyData->cFlags;
        this->pData->iHealth = pCopyData->iHealth;
        this->pData->cNumStages = pCopyData->cNumStages;
        if (this->pData->cNumStages != 0)
        {
            this->pData->pStagesArray = (DestructibleObjectStage**)BGSDestructibleObjectForm_AllocateStages(this, this->pData->cNumStages);
            for (unsigned int i = 0; i < this->pData->cNumStages; ++i)
                DestructibleObjectStage_Copy(this->pData->pStagesArray[i], pCopyData->pStagesArray[i]);
        }

        if (pCopyData->pDamageTypesA != nullptr)
            BGSTypedFormValuePair_Copy(&this->pData->pDamageTypesA, pCopyData->pDamageTypesA);
        else
            BGSTypedFormValuePair_Clear(&this->pData->pDamageTypesA);
    }
    else
    {
        DestructibleObjectData* pOldData = this->pData;
        if (pOldData != nullptr)
        {
            DestructibleObjectData_dtor(pOldData);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pOldData, false);
        }
        this->pData = nullptr;
    }
}
}   // namespace ns_BGSDestructibleObjectForm_CopyComponent

// @f4 0x140139e00
namespace ns_BGSDestructibleObjectForm_InitHealthFromOwner {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct Cls {
    uint8_t unk00[8];
    int* ptr08;
};

struct Cls_arg {
    uint8_t unk00[0x1a];
    uint8_t b1a;
};

struct Cls_vt {
    uint8_t unk00[8];
    float (*fn08)(void*, void*);
};

struct Cls_130 {
    Cls_vt* vt;
};

extern "C" void BGSDestructibleObjectForm_InitHealthFromOwner(Cls* self, Cls_arg* arg)
{
    if (self->ptr08 == nullptr) {
        return;
    }
    if (arg == nullptr) {
        return;
    }
    if (arg->b1a != 0x2d) {
        return;
    }
    void* rax = BSTSingletonImplicit_ActorValue_QInstance();
    Cls_130* p130 = reinterpret_cast<Cls_130*>(reinterpret_cast<uint8_t*>(arg) + 0x130);
    Cls_vt* vt = p130->vt;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd8);
    float result = vt->fn08(p130, rdx);
    int* out = self->ptr08;
    *out = static_cast<int>(result);
}
}   // namespace ns_BGSDestructibleObjectForm_InitHealthFromOwner

// @f4 0x140139f90
namespace ns_BGSDestructibleObjectForm_SortStages {
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class DestructionStageData
{
public:
    uint8_t cHealthPercent;   // 0x00
    uint8_t cIndex;           // 0x01
};

class DestructibleObjectData
{
public:
    uint32_t uiHealth;                  // 0x00
    uint8_t cNumStages;                 // 0x04
    DestructionStageData** ppStages;    // 0x08
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    void SortStages();

    DestructibleObjectData* pData;   // 0x08
};

// Orders the destruction stages by their stage index.
// src: PC_PDB_2019 0x140139f90
void BGSDestructibleObjectForm::SortStages()
{
    if (pData && pData->cNumStages)
    {
        for (uint32_t i = 0; i < pData->cNumStages - 1u; ++i)
        {
            uint32_t uiFound = i;
            for (uint32_t j = i + 1; j < pData->cNumStages; ++j)
            {
                if (pData->ppStages[j]->cIndex > pData->ppStages[uiFound]->cIndex)
                    uiFound = j;
            }
            DestructionStageData* pStage = pData->ppStages[uiFound];
            for (uint32_t k = uiFound; k > i; --k)
                pData->ppStages[k] = pData->ppStages[k - 1];
            pData->ppStages[i] = pStage;
        }
    }
}
}   // namespace ns_BGSDestructibleObjectForm_SortStages

// @f4 0x14013a090
namespace ns_BGSDestructibleObjectForm_AddStage {
// Engine heap; the state word reaches 2 once it is set up.
struct MemoryManager
{
    void UpdateInitState(int* initState);              // finishes setting the heap up
    void Deallocate(void* block, bool aligned);  // frees a block
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int           MemoryManager_Instance_uiinitFence;

struct PrioritizedEntry
{
    uint8_t unk00;
    uint8_t priority;  // 01: higher sorts first
};

// Entry list kept sorted by descending priority.
struct PrioritizedEntryList
{
    uint32_t           unk00;
    uint8_t            count;  // 04
    PrioritizedEntry** items;  // 08
};

struct PrioritizedEntryOwner
{
    PrioritizedEntry** BGSDestructibleObjectForm_AllocateStages(uint8_t capacity);  // allocates an item array
    void BGSDestructibleObjectForm_AddStage(PrioritizedEntry* entry);

    void*                 unk00;
    PrioritizedEntryList* entries;  // 08
};

// Inserts entry ahead of the first item with a lower priority, reallocating the item array.
void PrioritizedEntryOwner::BGSDestructibleObjectForm_AddStage(PrioritizedEntry* entry)
{
    uint8_t newCount = entries->count + 1;
    PrioritizedEntry** newItems = BGSDestructibleObjectForm_AllocateStages(newCount);

    uint32_t written = 0;
    bool inserted = false;
    for (uint32_t index = 0; index < entries->count; ++index) {
        if (entry->priority > entries->items[index]->priority && !inserted) {
            newItems[written++] = entry;
            inserted = true;
        }
        newItems[written++] = entries->items[index];
    }
    if (!inserted) {
        newItems[written] = entry;
    }

    PrioritizedEntry** oldItems = entries->items;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_Instance_cbuffer.UpdateInitState(&MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(oldItems, false);
    entries->count = newCount;
    entries->items = newItems;
}
}   // namespace ns_BGSDestructibleObjectForm_AddStage

// @f4 0x14013a1a0
namespace ns_BGSDestructibleObjectForm_RemoveStage {
// src: PC_PDB_2019 0x14013a1a0

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class StageObject
{
public:
    virtual void Destroy(int aFlags);
};

class BSFixedString
{
public:
    ~BSFixedString();

private:
    void* m_data;
};

class DestructibleObjectStage
{
public:
    uint16_t unk00;                        // 0x00
    uint8_t unk02;                         // 0x02
    uint8_t unk03;                         // 0x03
    uint32_t unk04;                        // 0x04
    void* unk08;                           // 0x08
    void* unk10;                           // 0x10
    uint32_t unk18;                        // 0x18
    uint32_t unk1C;                        // 0x1c
    StageObject* pObject;                  // 0x20
    BSFixedString name;                    // 0x28
};

class DestructibleObjectData
{
public:
    uint32_t unk00;                        // 0x00
    uint8_t numStages;                     // 0x04
    uint8_t unk05;                         // 0x05
    uint8_t unk06;                         // 0x06
    uint8_t unk07;                         // 0x07
    DestructibleObjectStage** stages;      // 0x08
};

extern "C"
{
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class MemoryManager
{
public:
    static MemoryManager* GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* apMemory, bool abUnk);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apuiFence);
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectStage** AllocateStages(unsigned char auiCount);
    void RemoveStage(unsigned int aiIndex);

    DestructibleObjectData* pData;         // 0x08
};

void BGSDestructibleObjectForm::RemoveStage(unsigned int aiIndex)
{
    unsigned char count = this->pData->numStages;
    if (count == 0)
        return;
    if (aiIndex >= count)
        return;

    unsigned char newCount = count - 1;
    DestructibleObjectStage** ppNewStages = this->AllocateStages(newCount);

    unsigned int uiDest = 0;
    for (unsigned int i = 0; i < this->pData->numStages; ++i)
    {
        if (i != aiIndex)
        {
            ppNewStages[uiDest++] = this->pData->stages[i];
        }
        else
        {
            DestructibleObjectStage* pStage = this->pData->stages[i];
            if (pStage)
            {
                if (pStage->pObject)
                    pStage->pObject->Destroy(1);
                pStage->name.~BSFixedString();
                MemoryManager::GetSingleton()->Deallocate(pStage, false);
            }
        }
    }

    DestructibleObjectStage** ppOldStages = this->pData->stages;
    MemoryManager::GetSingleton()->Deallocate(ppOldStages, false);
    this->pData->numStages = newCount;
    this->pData->stages = ppNewStages;
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveStage

// @f4 0x14013a2f0
namespace ns_BGSDestructibleObjectForm_IsDestructible {
struct Data { char pad00[4]; uint8_t count; };
struct Entry { char pad00[8]; Data* data; };

Entry* BGSDestructibleObjectForm_GetDestructionForm();

bool BGSDestructibleObjectForm_IsDestructible()
{
    Entry* entry = BGSDestructibleObjectForm_GetDestructionForm();
    if (!entry)
        return false;
    Data* data = entry->data;
    return data && data->count > 0;
}
}   // namespace ns_BGSDestructibleObjectForm_IsDestructible

// @f4 0x14013a330
namespace ns_BGSDestructibleObjectForm_GetObjectHealth {
uint64_t BGSDestructibleObjectForm_GetDestructionForm();

uint32_t BGSDestructibleObjectForm_GetObjectHealth()
{
    const uint64_t callResult1 = BGSDestructibleObjectForm_GetDestructionForm();
    if (!(callResult1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x8);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2);
            return value3;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BGSDestructibleObjectForm_GetObjectHealth

// @f4 0x14013a360
namespace ns_BGSDestructibleObjectForm_GetDestructionForm {
struct Form {
    char unk00[0x1a];
    unsigned char formType;
};

// src: PC_PDB_2019 0x14013a360
void* fn_14013a360(Form* f) {
    void* res = 0;
    if (f) {
        switch (f->formType) {
        case 0x21:
            res = (char*)f + 0x140;
            break;
        case 0x30:
            res = (char*)f + 0x158;
            break;
        case 0x1f:
        case 0x2b:
            res = (char*)f + 0xe0;
            break;
        case 0x23:
        case 0x26:
        case 0x2f:
        case 0x8f:
            res = (char*)f + 0xe8;
            break;
        case 0x1e:
            res = (char*)f + 0x100;
            break;
        case 0x1d:
            res = (char*)f + 0xa0;
            break;
        case 0x22:
        case 0x2c:
            res = (char*)f + 0xf0;
            break;
        case 0x1b:
        case 0x1c:
        case 0x20:
        case 0x29:
        case 0x2a:
        case 0x37:
            res = (char*)f + 0xb8;
            break;
        case 0x33:
            res = (char*)f + 0xb0;
            break;
        case 0x2d:
            res = (char*)f + 0x138;
            break;
        default:
            break;
        }
    }
    return res;
}
}   // namespace ns_BGSDestructibleObjectForm_GetDestructionForm

// @f4 0x14013a4c0
namespace ns_BGSDestructibleObjectForm_GetModelSwapIndex {
// An element of the pointer array: the compared key sits at offset 0x20.
struct ArrayEntry14013A4C0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    void* key;
};

// The array object reached through the sub-object returned by BGSDestructibleObjectForm_GetDestructionForm.
struct PointerArray14013A4C0 {
    uint32_t size;
    uint8_t count;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    ArrayEntry14013A4C0** data;
};

struct SubObject14013A4C0 {
    void* unk00;
    PointerArray14013A4C0* array;
};

extern "C" SubObject14013A4C0* BGSDestructibleObjectForm_GetDestructionForm(void* a1);

int BGSDestructibleObjectForm_GetModelSwapIndex(void* a1, void* a2)
{
    SubObject14013A4C0* sub = BGSDestructibleObjectForm_GetDestructionForm(a1);
    if (!sub)
        return -1;

    PointerArray14013A4C0* array = sub->array;
    if (!array)
        return -1;

    uint32_t count = array->count;
    uint32_t index = 0;
    if (!count)
        return -1;

    ArrayEntry14013A4C0** data = array->data;
    for (; index < count; ++index) {
        ArrayEntry14013A4C0* entry = data[index];
        if (entry->key == a2)
            return index;
    }
    return -1;
}
}   // namespace ns_BGSDestructibleObjectForm_GetModelSwapIndex

// @f4 0x14013a520
namespace ns_BGSDestructibleObjectForm_GetModelSwap {
struct ItemEntry {
    uint8_t unk00[0x20];
    void* value;
};

struct ItemList {
    uint8_t unk00[4];
    uint8_t count;
    uint8_t unk05[3];
    ItemEntry** items;
};

struct ItemHolder {
    uint8_t unk00[8];
    ItemList* list;
};

ItemHolder* BGSDestructibleObjectForm_GetDestructionForm(void* owner);

void* BGSDestructibleObjectForm_GetModelSwap(void* owner, int index)
{
    ItemHolder* holder = BGSDestructibleObjectForm_GetDestructionForm(owner);
    if (holder == 0 || index == -1)
        return 0;

    ItemList* list = holder->list;
    if (list == 0)
        return 0;

    if (index >= list->count)
        return 0;

    ItemEntry* entry = list->items[index];
    return entry->value;
}
}   // namespace ns_BGSDestructibleObjectForm_GetModelSwap

// @f4 0x14013a590
namespace ns_BGSDestructibleObjectForm_GetMaxHealth {
struct Context
{
    void* unknown000;
    uint32_t* value;
};

class Interface
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual float unknown018(uint64_t value);
};

struct Object
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
    uint8_t unknown01b[0x3d];
    Interface unknown058;
};

struct Manager
{
    uint8_t unknown000[0xd8];
    uint64_t unknown0d8;
};

Manager* BSTSingletonImplicit_ActorValue_QInstance();

int64_t BGSDestructibleObjectForm_GetMaxHealth(Context* context, Object* object)
{
    if (object != NULL)
    {
        Object* selected = (object->unknown01a == 0x41) ? object : NULL;
        if (selected != NULL)
        {
            Manager* manager = BSTSingletonImplicit_ActorValue_QInstance();
            return (int64_t)selected->unknown058.unknown018(manager->unknown0d8);
        }
    }
    return *context->value;
}
}   // namespace ns_BGSDestructibleObjectForm_GetMaxHealth

// @f4 0x14013b930
namespace ns_BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes {
struct NiType {
  const char *name;
  const NiType *base;
};
extern const NiType BSBlastNode_ms_RTTI;
extern const char *FixedStrings_strRefAttachNode;
struct SceneObject;
struct SceneNode;
struct ObjectMethods {
  void *lifetime[2];
  const NiType *(*type)(SceneObject *);
  void *asObject;
  SceneNode *(*asNode)(SceneObject *);
};
struct Point3 {
  float x, y, z;
};
struct Rotation {
  float row[3][4];
  void assign(const Rotation &other) {
    for (unsigned i = 0; i < 3; ++i)
      for (unsigned j = 0; j < 4; ++j)
        row[i][j] = other.row[i][j];
  }
};
struct SceneObject {
  ObjectMethods *methods;
  unsigned __int64 references;
  const char *name;
  char localTransform[0x58];
  Rotation worldRotation;
  Point3 worldPosition;
  bool BSRangeNode_SetCurrent(unsigned char stage);
};
struct SceneNode : SceneObject {
  char sceneState[0x78];
  SceneObject **children;
  unsigned short capacity, count;
  SceneObject *child(unsigned i) { return children[i]; }
};
struct WorldReference;
struct ReferenceMethods {
  void *baseMethods[182];
  void *(*getWorldSpace)(WorldReference *);
};
struct WorldReference {
  ReferenceMethods *methods;
  char formState[0xb0];
  void *cell;
};
struct ExplosionPlacement {
  void *explosion;
  void *cell;
  WorldReference *source, *owner;
  void *world, *cause, *target, *effect;
  Point3 position;
  float positionAlignment;
  Rotation rotation;
  float scale;
  ExplosionPlacement(void *form, WorldReference *reference)
      : explosion(form), cell(0), source(0), owner(0), world(0), cause(0),
        target(0), effect(0), scale(1.0f) {}
};
extern void Explosion_SpawnExplosion(ExplosionPlacement *);
unsigned BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(void *visitor, SceneObject *object, void *form,
                       unsigned stage, WorldReference *reference) {
  if (!object)
    return 0;
  unsigned total = 0;
  const NiType *type = object->methods->type(object);
  bool matched = false;
  for (; type; type = type->base)
    if (type == &BSBlastNode_ms_RTTI) {
      matched = true;
      break;
    }
  if (matched && object->BSRangeNode_SetCurrent(static_cast<unsigned char>(stage))) {
    ExplosionPlacement placement(form, reference);
    placement.source = reference;
    placement.world = reference->methods->getWorldSpace(reference);
    placement.cell = reference->cell;
    placement.owner = reference;
    placement.position = object->worldPosition;
    placement.rotation.assign(object->worldRotation);
    Explosion_SpawnExplosion(&placement);
    total = 1;
  }
  SceneNode *node = object->methods->asNode(object);
  if (node && node->name != FixedStrings_strRefAttachNode) {
    for (unsigned i = 0; i < node->count; ++i)
      total += BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes(visitor, node->child(i), form, stage, reference);
  }
  return total;
}
}   // namespace ns_BGSDestructibleObjectForm_SpawnExplosionsAtBlastNodes

// @f4 0x14013bb60
namespace ns_BGSDestructibleObjectForm_FindBlastNodes {
struct Type{const char* name;Type* parent;};extern Type BSBlastNode_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(Object*);};
struct Walker{void BGSDestructibleObjectForm_FindBlastNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSBlastNode_ms_RTTI)return o;type=type->parent;}return 0;}
void Walker::BGSDestructibleObjectForm_FindBlastNodes(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindBlastNodes(node->children[i],level,result);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindBlastNodes

// @f4 0x14013bc50
namespace ns_BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes {
typedef __int64 (*Callback)(__int64);
extern unsigned char FixedStrings_strRefAttachNode[];
extern unsigned char BSDebrisNode_ms_RTTI[];
int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64, __int64, __int64, int, __int64, int);
void BGSDebris_SpawnDebris(__int64, __int64, __int64, int, float, __int64);
float TESObjectREFR_GetScale(__int64);
unsigned char BSRangeNode_SetCurrent(__int64, int);

int BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(__int64 value, __int64 obj, __int64 value2, int value3, __int64 obj2, int value4)
{
    __int64 ptr;
    __int64 value5;
    unsigned int result;
    __int64 ptr2;
    __int64 value6;
    __int64 ptr3;
    __int64 value7;
    unsigned int value8;
    unsigned int value9;
    if (obj == 0) {
        return 0;
    }
    ptr = *(__int64*)obj;
    value5 = 0;
    result = (unsigned int)value5;
    ptr2 = ((Callback)*(__int64*)((char*)ptr + 0x10))(obj);
    if (ptr2 != 0) {
        again:
        if (ptr2 != (__int64)BSDebrisNode_ms_RTTI) {
            ptr2 = *(__int64*)((char*)ptr2 + 8);
            if (ptr2 != 0) goto again;
            goto done;
        }
        if (BSRangeNode_SetCurrent(obj, (unsigned int)(unsigned char)(unsigned int)value3) != 0) {
            value6 = *(__int64*)((char*)obj2 + 0xb8);
            BGSDebris_SpawnDebris(value2, value6, obj + 160, (unsigned int)value4, TESObjectREFR_GetScale(obj2), value5);
            result = 1;
        }
    }
    done:
    ptr3 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x20))(obj);
    if (ptr3 != 0) {
        if (*(__int64*)((char*)ptr3 + 0x10) != *(__int64*)FixedStrings_strRefAttachNode) {
            if ((unsigned short)value5 < *(unsigned short*)((char*)ptr3 + 0x132)) {
                do {
                    value7 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x128) + (__int64)(unsigned int)value5 * 8);
                    value8 = BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes(value, value7, value2, (unsigned int)value3, obj2, (unsigned int)value4);
                    value9 = *(unsigned short*)((char*)ptr3 + 0x132);
                    value5 = (unsigned int)value5 + 1;
                    result = result + value8;
                } while ((unsigned int)value5 < value9);
            }
        }
    }
    return result;
}
}   // namespace ns_BGSDestructibleObjectForm_SpawnDebrisAtDebrisNodes

// @f4 0x14013bd90
namespace ns_BGSDestructibleObjectForm_FindDebrisNodes {
// Reference: FNV bhkrigidbody.cpp recursive traversal; target RTTI and filtered callback from disassembly.
struct Type {const char* name;const Type* base;};
extern const Type BSDebrisNode_ms_RTTI;
extern void* FixedStrings_strRefAttachNode;
struct Node {virtual void slot0();virtual void slot1();virtual const Type* GetType();virtual void slot3();virtual Node* GetNode();
void* field008;
void* name;
void* field018;
void* field020;
void* field028;
void* field030;
void* field038;
void* field040;
void* field048;
void* field050;
void* field058;
void* field060;
void* field068;
void* field070;
void* field078;
void* field080;
void* field088;
void* field090;
void* field098;
void* field0a0;
void* field0a8;
void* field0b0;
void* field0b8;
void* field0c0;
void* field0c8;
void* field0d0;
void* field0d8;
void* field0e0;
void* field0e8;
void* field0f0;
void* field0f8;
void* field100;
void* field108;
void* field110;
void* field118;
void* field120;
Node** children;unsigned short capacity,count;unsigned int field134;void* field138;unsigned short field140;unsigned char first,last;bool IsKindOf(const Type* wanted){const Type* type=GetType();while(type){if(type==wanted)return true;type=type->base;}return false;}};
struct Context {void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(Node*);};
struct Visitor {void BGSDestructibleObjectForm_FindDebrisNodes(Node*,unsigned int,Context*);};
void Visitor::BGSDestructibleObjectForm_FindDebrisNodes(Node* object,unsigned int range,Context* context){if(object){if(object->IsKindOf(&BSDebrisNode_ms_RTTI)&&range>=object->first&&range<=object->last)context->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(object);Node* node=object->GetNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned int i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDebrisNodes(node->children[i],range,context);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindDebrisNodes

// @f4 0x14013be80
namespace ns_BGSDestructibleObjectForm_UpdateDamageStageNodes {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();void BSRangeNode_SetCurrent(unsigned char);};
struct Node{unsigned long long unk00,unk08;void* name;unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088; unsigned long long unk090; unsigned long long unk098; unsigned long long unk0a0; unsigned long long unk0a8; unsigned long long unk0b0; unsigned long long unk0b8; unsigned long long unk0c0; unsigned long long unk0c8; unsigned long long unk0d0; unsigned long long unk0d8; unsigned long long unk0e0; unsigned long long unk0e8; unsigned long long unk0f0; unsigned long long unk0f8; unsigned long long unk100; unsigned long long unk108; unsigned long long unk110; unsigned long long unk118; unsigned long long unk120;Object** children;unsigned short capacity,count;};
inline Object* AsTarget(Object* object){Type* type=object->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return object;type=type->parent;}return 0;}
void BGSDestructibleObjectForm_UpdateDamageStageNodes(Object* object,unsigned value){if(object){Object* target=AsTarget(object);if(target)target->BSRangeNode_SetCurrent((unsigned char)value);Node* node=object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_UpdateDamageStageNodes(node->children[i],value);}}}
}   // namespace ns_BGSDestructibleObjectForm_UpdateDamageStageNodes

// @f4 0x14013bf40
namespace ns_BGSDestructibleObjectForm_FindDamageStageNodes {
struct Type{const char* name;Type* parent;};extern Type BSDamageStage_ms_RTTI;extern void* FixedStrings_strRefAttachNode;
struct Node;
struct Object{virtual void slot0();virtual void slot1();virtual Type* GetType();virtual void slot3();virtual Node* AsNode();unsigned char base[0x13a];unsigned char low,high;};
struct Node:Object{};
struct NodeView{unsigned char base[0x10];void* name;unsigned char middle[0x110];Object** children;unsigned short capacity,count;};
struct Result{void BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(Object*);};
struct Walker{void BGSDestructibleObjectForm_FindDamageStageNodes(Object*,unsigned,Result*);};
inline Object* AsRangeObject(Object* o){Type* type=o->GetType();while(type){if(type==&BSDamageStage_ms_RTTI)return o;type=type->parent;}return 0;}
void Walker::BGSDestructibleObjectForm_FindDamageStageNodes(Object* object,unsigned level,Result* result){if(object){Object* ranged=AsRangeObject(object);if(ranged&&level>=ranged->low&&level<=ranged->high)result->BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(ranged);NodeView* node=(NodeView*)object->AsNode();if(node&&node->name!=FixedStrings_strRefAttachNode){for(unsigned i=0;i<node->count;++i)BGSDestructibleObjectForm_FindDamageStageNodes(node->children[i],level,result);}}}
}   // namespace ns_BGSDestructibleObjectForm_FindDamageStageNodes

// @f4 0x14013c2e0
namespace ns_BGSDestructibleObjectForm_FindModelSwapNodes {
struct NiNode;

extern BSFixedString FixedStrings_strRefAttachNode;
extern BSFixedString FixedStrings_strModelSwapNode;

const char* BSFixedString_QString(const BSFixedString* string);

// Scene-graph object.
struct NiAVObject
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual NiNode* GetAsNiNode();  // slot 4
};

// Scene-graph node with a name and children.
struct NiNode : NiAVObject
{
    uint8_t pad08[0x10 - 0x08];
    BSFixedString name;             // 0x10
    uint8_t pad18[0x128 - 0x18];
    NiAVObject** children;          // 0x128
    uint16_t childCapacity;         // 0x130
    uint16_t childCount;            // 0x132
};

// BSTArray<NiNode*>: the shared heap block followed by the element count.
struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase
{
    NiNode** items() const { return static_cast<NiNode**>(data); }

};

// Walks a scene graph collecting nodes with a given name.
struct NodeCollector
{
    void BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* object, NodeArray& nodes);
};

// Collects every node under object named FixedStrings_strModelSwapNode, skipping subtrees named FixedStrings_strRefAttachNode.
void NodeCollector::BGSDestructibleObjectForm_FindModelSwapNodes(NiAVObject* object, NodeArray& nodes)
{
    if (!object)
        return;
    NiNode* node = object->GetAsNiNode();
    if (node && node->name.pData != FixedStrings_strRefAttachNode.pData)
    {
        if (BSFixedString_QString(&node->name) && node->name.pData == FixedStrings_strModelSwapNode.pData)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&nodes);
            uint32_t index = nodes.AddUninitialized(allocator, nodes.capacity, sizeof(NiNode*));
            if (index != (uint32_t)-1)
                new (&nodes.items()[index]) NiNode*(node);
        }
        for (uint32_t i = 0; i < node->childCount; ++i)
            BGSDestructibleObjectForm_FindModelSwapNodes(node->children[i], nodes);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_FindModelSwapNodes

// @f4 0x14013c560
namespace ns_BGSDestructibleObjectForm_RemoveDestructibleObject {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(void* out, void* obj);
extern "C" void* Destructible_QDestructibleObjects();
extern "C" void NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* self, void* arg);

struct Obj {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void BGSDestructibleObjectForm_RemoveDestructibleObject(Obj* obj)
{
    uint32_t value;
    if (obj != nullptr && (obj->flags & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_21_5_hNull;
    } else {
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&value, obj);
    }
    void* mgr = Destructible_QDestructibleObjects();
    NiTMapBase_RemoveAt_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(mgr, &value);
}
}   // namespace ns_BGSDestructibleObjectForm_RemoveDestructibleObject

// @f4 0x14013c6d0
namespace ns_BGSDestructibleObjectForm_HideSmallDebris {
void BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(void* apThis, bool** appResult);

bool BGSDestructibleObjectForm_HideSmallDebris(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(apThis, &pResult);
	return bResult;
}
}   // namespace ns_BGSDestructibleObjectForm_HideSmallDebris

// @f4 0x14013c950
namespace ns_BGSDestructibleObjectForm_PreloadReplacementModels {
struct BGSDestructibleObjectForm;
struct Object2;
struct Object3;
struct Object4;

struct BGSDestructibleObjectForm
{
    uint8_t pad0[0x8];
    Object2* pData; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object4* m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object4
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char Destructible_PreloadedModelLock[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BGSDestructibleObjectForm_QueueFiles(BGSDestructibleObjectForm*, void*, int, void*);
void* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_UpdateInitState(void*, void*);
Object3* QueuedFile_ctor(void*, int, int, unsigned char);
int QueuedFile_GetChildCount(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

void BGSDestructibleObjectForm_PreloadReplacementModels(BGSDestructibleObjectForm* apThis, void* apObject)
{
    if (apThis->pData != 0)
    {
        EnterCriticalSection(Destructible_PreloadedModelLock);
        if (apThis->pData->m20 == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0 + 0x60, 0, 0);
            Object3* value5 = (Object3*)result3;
            if (result3 != 0)
            {
                Object3* result4 = (Object3*)(QueuedFile_ctor(result3, 0 + 5, 0, 1));
                value5 = result4;
            }
            if ((void*)apThis->pData->m20 != (void*)value5)
            {
                Object2* value8 = apThis->pData;
                Object4* value9 = apThis->pData->m20;
                if (value5 != 0)
                {
                    void* value6 = apThis->pData;
                    void* value7 = apThis->pData->m20;
                    _InterlockedIncrement((long*)&value5->m30);
                    value8 = (Object2*)value6;
                    value9 = (Object4*)value7;
                }
                value8->m20 = (Object4*)value5;
                if (value9 != 0)
                {
                    long count0 = _InterlockedDecrement((long*)&value9->m30);
                    if (count0 == 0)
                    {
                        value9->vf0(1);
                    }
                }
            }
            BGSDestructibleObjectForm_QueueFiles(apThis, apObject, 5, apThis->pData->m20);
            if (apThis->pData->m20 != 0)
            {
                int result7 = QueuedFile_GetChildCount(apThis->pData->m20);
                if (result7 == 0 && apThis->pData->m20 != 0)
                {
                    Object4* value14 = apThis->pData->m20;
                    apThis->pData->m20 = 0;
                    if (_InterlockedDecrement((long*)&value14->m30) == 0)
                    {
                        value14->vf0(1);
                    }
                }
            }
        }
        if (apThis->pData->m20 != 0)
        {
            _InterlockedIncrement((long*)&apThis->pData->m18);
        }
        LeaveCriticalSection(Destructible_PreloadedModelLock);
    }
}
}   // namespace ns_BGSDestructibleObjectForm_PreloadReplacementModels

// @f4 0x14013ca90
namespace ns_BGSDestructibleObjectForm_UnloadReplacementModels {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* cs);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* cs);
extern "C" char Destructible_PreloadedModelLock;

struct Cls {
    uint8_t unk00[8];
    uint8_t* unk08;
};

struct Inner {
    uint8_t unk00[0x18];
    volatile long refCount18;
    uint8_t unk1c[4];
    void* ptr20;
};

struct Ref {
    void** vtable;
    uint8_t unk08[0x28];
    volatile long refCount30;
};

extern "C" void BGSDestructibleObjectForm_UnloadReplacementModels(Cls* self)
{
    if (self->unk08 == nullptr) {
        return;
    }
    EnterCriticalSection(&Destructible_PreloadedModelLock);
    Inner* inner = reinterpret_cast<Inner*>(self->unk08);
    if (inner->ptr20 != nullptr) {
        _InterlockedDecrement(&inner->refCount18);
        Inner* inner2 = reinterpret_cast<Inner*>(self->unk08);
        if (inner2->refCount18 <= 0) {
            Inner* inner3 = reinterpret_cast<Inner*>(self->unk08);
            Ref* ref = static_cast<Ref*>(inner3->ptr20);
            if (ref != nullptr) {
                inner3->ptr20 = nullptr;
                if (_InterlockedDecrement(&ref->refCount30) == 0) {
                    void** vtbl = ref->vtable;
                    reinterpret_cast<void(*)(void*, int)>(vtbl[0])(ref, 1);
                }
            }
        }
    }
    LeaveCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace ns_BGSDestructibleObjectForm_UnloadReplacementModels

// @f4 0x14013ccc0
namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_u_char_float_float_BGSExplosion {
extern const float real_7f7fffff;
extern const float real_3c23d70a;

struct Item {
    uint8_t pad0[0x120];
    float minValue;
    uint8_t pad124[0x4];
    float maxValue;
};

struct Slot {
    uint8_t pad0;
    uint8_t level;
    uint8_t pad2[0x6];
    Item* item;
};

struct Table {
    uint32_t base;
    uint8_t count;
    uint8_t pad5[0x3];
    Slot** entries;
};

struct Holder {
    uint64_t unk0;
    Table* table;
};

float BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_u_char_float_float_BGSExplosion(Holder* holder, uint8_t level, float maxV, float minV, void** outItem)
{
    Table* table = holder->table;
    float result = real_7f7fffff;
    uint32_t i = 0;
    uint32_t count = table->count;
    if (count != 0) {
        Slot** p = table->entries;
        do {
            Slot* slot = *p;
            if (slot->level < level) {
                Item* item = slot->item;
                if (item && !(maxV > item->maxValue) && !(minV > item->minValue)) {
                    result = (float)(int)(level - slot->level) * real_3c23d70a * (float)table->base;
                    if (outItem)
                        *outItem = slot->item;
                    break;
                }
            }
            i++;
            p++;
        } while (i < count);
    }
    return result;
}
}   // namespace ns_BGSDestructibleObjectForm_CalculateDangerousExplosionDamage_u_char_float_float_BGSExplosion

// @f4 0x14013d530
namespace ns_BGSDestructibleObjectForm_ClearStages {
// The manager's singleton storage and its initialisation state.
// src: reasoned name (the object passed to every allocation in this unit)
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" int32_t MemoryManager_Instance_uiinitFence;

// Finishes the manager's one-time initialisation.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);

// A pooled block header: a flag byte, then the payload pointer.  src: reasoned name
struct PooledBlock {
    char pad00[4];
    uint8_t flag;     // +0x04
    char pad05[3];
    void* payload;    // +0x08
};

// The object whose pool block is released here.  src: reasoned name
struct PooledObject {
    char pad00[8];
    PooledBlock* block;   // +0x08
};

// Clears the block's flag, returns its payload to the heap manager and drops
// the block pointer.  src: reasoned name
void BGSDestructibleObjectForm_ClearStages(PooledObject* self)
{
    if (self->block == NULL)
        return;

    self->block->flag = 0;
    void* payload = self->block->payload;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(payload, false);
    self->block->payload = NULL;
}
}   // namespace ns_BGSDestructibleObjectForm_ClearStages

// @f4 0x14013d5b0
namespace ns_lambda_3917b636_operator_call_BGSDestructibleObjectForm {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSDestructibleObjectForm(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSDestructibleObjectForm

// @f4 0x14013d600
namespace ns_lambda_4b841932_operator_call_BGSDestructibleObjectForm {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSDestructibleObjectForm(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSDestructibleObjectForm

// @f4 0x14013d650
namespace ns_Destructible_QDestructibleObjects {
// Lazily constructed global NiTMap of TESObjectREFR handles.  The thread-local
// slot guards against re-entrant initialization; the global flag records that
// the one-time setup has already run.  src: RTTI (NiTMap vtables)

extern __declspec(thread) int etMemContextS_2;     // thread-local initialization guard

extern int S19_BGSDestructibleObjectForm;                        // one-time initialization flag
extern unsigned int DestructibleObjects_m_uiHashSize;               // bucket count
extern void* DestructibleObjects;                      // vtable slot of the static map
extern void* DestructibleObjects_m_ppkHashTable;                      // bucket array
extern int DestructibleObjects_at_18;                        // map field

extern char NiTMapBase_vftable_2[];                     // NiTMapBase vtable
extern char NiTMap_vftable[];                     // NiTMap vtable

void* NiMalloc_u_int64(unsigned __int64 size);
void atexit_atonexit(void (*callback)());
void atexit_Destructible_QDestructibleObjects_DestructibleObjects();

struct TlsSave { int value; };

void* Destructible_QDestructibleObjects()
{
    TlsSave saved;
    saved.value = etMemContextS_2;
    etMemContextS_2 = 0x56;
    int flags = S19_BGSDestructibleObjectForm;
    if (!(flags & 1)) {
        DestructibleObjects_m_uiHashSize = 37;
        S19_BGSDestructibleObjectForm = flags | 1;
        DestructibleObjects = NiTMapBase_vftable_2;
        DestructibleObjects_at_18 = 0;
        void* buckets = NiMalloc_u_int64(0x128);
        DestructibleObjects_m_ppkHashTable = buckets;
        memset(buckets, 0, (unsigned __int64)DestructibleObjects_m_uiHashSize * 8);
        DestructibleObjects = NiTMap_vftable;
        atexit_atonexit(&atexit_Destructible_QDestructibleObjects_DestructibleObjects);
    }
    etMemContextS_2 = saved.value;
    return &DestructibleObjects;
}
}   // namespace ns_Destructible_QDestructibleObjects

// @f4 0x14013d7a0
namespace ns_lambda_f9d1a160_operator_call {
struct Local18;
struct Result0;
struct Object;
struct Type3_0;
struct Arg1;
class Type5_10;

struct Local18
{
	char pad00[0x8];
};

struct Result0
{
	unsigned int u0;
};

struct Object
{
	Type3_0* p0;
};

struct Type3_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	Type5_10* p10;
};

class Type5_10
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
	virtual void V45(unsigned char, unsigned int);
};

Result0* bhkNPCollisionObject_GetCollisionFilterInfo(Arg1*, void*);

unsigned int lambda_f9d1a160_operator_call(Object* apThis, Arg1* apArg1)
{
	Local18 kLocal18;
	Result0* r0 = bhkNPCollisionObject_GetCollisionFilterInfo(apArg1, &kLocal18);
	unsigned int v0 = r0->u0 & 0x7f;
	if ((unsigned char)(v0) == 0x13)
	{
	apThis->p0->u0 = 1;
	apArg1->p10->V45(1, v0);
	}
	return 0;
}
}   // namespace ns_lambda_f9d1a160_operator_call

// @f4 0x14013d810
namespace ns_lambda_18d63374_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_18d63374_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_18d63374_operator_call

// @f4 0x14013d890
namespace ns_lambda_beba0da3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_beba0da3_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_beba0da3_operator_call

// @f4 0x14013d910
namespace ns_lambda_995df958_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_995df958_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_995df958_operator_call

// @f4 0x14013d9a0
namespace ns_lambda_0e225c59_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e225c59_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_0e225c59_operator_call

// @f4 0x14013d9f0
namespace ns_lambda_0e225c59_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0e225c59_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_0e225c59_helper_func_cdecl

// @f4 0x14013da70
namespace ns_lambda_36de2614_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_36de2614_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_36de2614_operator_call

// @f4 0x14013da90
namespace ns_lambda_36de2614_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_36de2614_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_36de2614_helper_func_cdecl

// @f4 0x14013dac0
namespace ns_lambda_671860a5_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_671860a5_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_671860a5_operator_call

// @f4 0x14013db10
namespace ns_lambda_671860a5_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_671860a5_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_671860a5_helper_func_cdecl

// @f4 0x14013dbb0
namespace ns_BSTArray_Add_BGSExplosion_float {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte entry: an object pointer and a float weight.
struct WeightedEntry {
    void* m_object;
    float m_weight;

    WeightedEntry(void* a_object, float a_weight) :
        m_object(a_object),
        m_weight(a_weight)
    {}
};

// A scrap array of such entries.
struct WeightedEntryArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSExplosion_float(void* a_object, float a_weight);
};

// Appends an entry built from a_object and a_weight (the array grows through the scrap allocator's functor) and
// returns its index; nothing is built when the array could not grow (index -1).
uint32_t WeightedEntryArray::BSTArray_Add_BGSExplosion_float(void* a_object, float a_weight)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(WeightedEntry));
    if (index != 0xFFFFFFFF)
        new (&static_cast<WeightedEntry*>(data)[index]) WeightedEntry(a_object, a_weight);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSExplosion_float

// @f4 0x14013dc20
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSBlastNode

// @f4 0x14013dc80
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDamageStage

// @f4 0x14013dce0
namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_NiNode_BSTArrayHeapAllocator_Add_BSDebrisNode

// @f4 0x14013de50
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3 {
extern float real_3f800000;
extern const float real_3c23d70a;

class ActorValueInfo;

struct BGSdamageType : public TESForm {
    ActorValueInfo* pResistance;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSTArrayConstIterator {
    const T* item;
public:
    BSTArrayConstIterator() : item(0) {}
    explicit BSTArrayConstIterator(const T* p) : item(p) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* last) const { return item != last; }
    BSTArrayConstIterator& operator++() { ++item; return *this; }
};

template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0) return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }
    const T* end() const {
        if (size == 0) return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

namespace BGSTypedFormValuePair {
    union SharedVal {
        unsigned int i;
        float f;
    };
}

struct ApplyDamageResistance {
    ActorValueInfo* const& pResistance;
    float& fDamage;
};

void BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3(const ApplyDamageResistance& arFunc, const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* apPairs)
{
    if (apPairs) {
        BSTArrayConstIterator<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > current = apPairs->begin();
        const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = apPairs->end();
        if (current != end) {
            float fScale = real_3c23d70a;
            float fMax = real_3f800000;
            do {
                const BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>& pair = *current;
                TESForm* form = pair.first;
                int64_t value = pair.second.i;
                if (form != 0 && form->cFormType == 0x0c && (int)value != 0 &&
                    static_cast<BGSdamageType*>(form)->pResistance == arFunc.pResistance) {
                    float fPercent = (float)value * fScale;
                    if (fPercent > fMax)
                        fPercent = fMax;
                    arFunc.fDamage = (fMax - fPercent) * arFunc.fDamage;
                }
                ++current;
            } while (current != end);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_e2f88da3

// @f4 0x14013def0
namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSDestructibleObjectForm

// @f4 0x14013df60
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160 {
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

int lambda_f9d1a160_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f9d1a160_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f9d1a160

// @f4 0x1429aa960
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm

// @f4 0x1429aa990
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDestructibleObjectForm

// @f4 0x1429aa9a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm

// @f4 0x1429aa9b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2

// @f4 0x1429aa9c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3

// @f4 0x1429aa9d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4

// @f4 0x1429aa9e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5

// @f4 0x1429aa9f0
namespace ns_init_DEG_15_BGSDestructibleObjectForm {
extern float DEG_1_BGSDestructibleObjectForm;
extern float DEG_15_BGSDestructibleObjectForm;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDestructibleObjectForm()
{
    DEG_15_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDestructibleObjectForm

// @f4 0x1429aaa10
namespace ns_init_DEG_1_BGSDestructibleObjectForm {
extern float DEG_TO_RAD_BGSDestructibleObjectForm;
extern float DEG_1_BGSDestructibleObjectForm;

void init_DEG_1_BGSDestructibleObjectForm()
{
    DEG_1_BGSDestructibleObjectForm = DEG_TO_RAD_BGSDestructibleObjectForm;
}
}   // namespace ns_init_DEG_1_BGSDestructibleObjectForm

// @f4 0x1429aaa30
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm {
extern unsigned char EmptyIdentifierSC_BGSDestructibleObjectForm[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSDestructibleObjectForm, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDestructibleObjectForm

// @f4 0x1429aaa40
namespace ns_init_Destructible_PreloadedModelLock {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* lpCriticalSection);

void atexit_atonexit(void* destructor);

extern unsigned char Destructible_PreloadedModelLock[];
extern unsigned char atexit_Destructible_PreloadedModelLock[];

void init_Destructible_PreloadedModelLock()
{
    InitializeCriticalSection(Destructible_PreloadedModelLock);
    atexit_atonexit(atexit_Destructible_PreloadedModelLock);
}
}   // namespace ns_init_Destructible_PreloadedModelLock

// @f4 0x1429aaa70
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDestructibleObjectForm {
extern float fHk2BSScaleSC_BGSDestructibleObjectForm;
extern float fBS2HkScaleSC_BGSDestructibleObjectForm;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDestructibleObjectForm()
{
    fBS2HkScaleSC_BGSDestructibleObjectForm = 1.0f / fHk2BSScaleSC_BGSDestructibleObjectForm;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDestructibleObjectForm

// @f4 0x1429aaa90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm {
extern float DEG_15_BGSDestructibleObjectForm;
extern float fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm()
{
    fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm = DEG_15_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDestructibleObjectForm

// @f4 0x1429aaab0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm {
extern float DEG_1_BGSDestructibleObjectForm;
extern float fSmallAngleS_BGSDestructibleObjectForm;

void init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm()
{
    fSmallAngleS_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDestructibleObjectForm

// @f4 0x1429aaad0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm {
extern float DEG_1_BGSDestructibleObjectForm;
extern float fSmallAngleSpeedS_BGSDestructibleObjectForm;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm()
{
    fSmallAngleSpeedS_BGSDestructibleObjectForm = DEG_1_BGSDestructibleObjectForm;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDestructibleObjectForm

// @f4 0x1429aaaf0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDestructibleObjectForm {
extern "C" float fBS2HkScaleSC_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDestructibleObjectForm;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDestructibleObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDestructibleObjectForm()
{
    float v = fBS2HkScaleSC_BGSDestructibleObjectForm;
    vBS2HkScaleSC_BGSDestructibleObjectForm = v;
    vBS2HkScaleSC_m128_f32_1_BGSDestructibleObjectForm = v;
    vBS2HkScaleSC_m128_f32_2_BGSDestructibleObjectForm = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDestructibleObjectForm

// @f4 0x1429aab20
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm {
extern "C" float fHk2BSScaleSC_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_1_BGSDestructibleObjectForm;
extern "C" float vHk2BSScaleSC_m128_f32_2_BGSDestructibleObjectForm;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm()
{
    float v = fHk2BSScaleSC_BGSDestructibleObjectForm;
    vHk2BSScaleSC_BGSDestructibleObjectForm = v;
    vHk2BSScaleSC_m128_f32_1_BGSDestructibleObjectForm = v;
    vHk2BSScaleSC_m128_f32_2_BGSDestructibleObjectForm = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDestructibleObjectForm

// @f4 0x142b571a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDestructibleObjectForm

// @f4 0x142b57200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm

// @f4 0x142b57210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_2

// @f4 0x142b57220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_3

// @f4 0x142b57230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_4

// @f4 0x142b57240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDestructibleObjectForm_5

// @f4 0x142b57250
namespace ns_atexit_Destructible_QDestructibleObjects_DestructibleObjects {
// The map class's two vtables, kept as data because the template classes are
// not re-created here.  src: RTTI (NiTMap and NiTMapBase vtables)
extern char NiTMap_vftable[];
extern char NiTMapBase_vftable_2[];

// Walks the bucket chains of a map and releases every entry through the
// key and value cleanup slots, then clears the item count.
// src: reasoned name (NiTMapBase entry clearing)
void NiTMapBase_RemoveAll_BGSDestructibleObjectForm(void* map);

// Returns a block to the engine heap.  src: reasoned name
void NiFree_void(void* block);

// The storage of one global handle map: vtable, bucket count, bucket array and
// item count.  src: reasoned name (layout read from the code)
struct HandleMapStorage {
    void* vftable;          // +0x00
    uint32_t bucketCount;   // +0x08
    uint32_t unk0c;         // +0x0c
    void* buckets;          // +0x10
    uint32_t itemCount;     // +0x18
};

extern HandleMapStorage DestructibleObjects;  // src: reasoned name (global handle map)

// Tears the global handle map down: clears the entries at both class levels and
// frees the bucket array.
void atexit_Destructible_QDestructibleObjects_DestructibleObjects()
{
    DestructibleObjects.vftable = &NiTMap_vftable;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(&DestructibleObjects);
    DestructibleObjects.vftable = &NiTMapBase_vftable_2;
    NiTMapBase_RemoveAll_BGSDestructibleObjectForm(&DestructibleObjects);
    NiFree_void(DestructibleObjects.buckets);
}
}   // namespace ns_atexit_Destructible_QDestructibleObjects_DestructibleObjects

// @f4 0x142b572a0
namespace ns_atexit_Destructible_PreloadedModelLock {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION Destructible_PreloadedModelLock;

void atexit_Destructible_PreloadedModelLock()
{
    DeleteCriticalSection(&Destructible_PreloadedModelLock);
}
}   // namespace ns_atexit_Destructible_PreloadedModelLock
