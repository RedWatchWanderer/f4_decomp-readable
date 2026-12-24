// Functions of game/magic/MagicTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140c6ab60
namespace ns_lambda_3917b636_operator_call_MagicTarget {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_MagicTarget(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_MagicTarget

// @f4 0x140c6abb0
namespace ns_lambda_4b841932_operator_call_MagicTarget {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_MagicTarget(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_MagicTarget

// @f4 0x140c6ac00
namespace ns_ActiveEffectFactory_CheckTargetOverride {
class EffectSetting
{
public:
    int GetArchetype() const
    {
        return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0xD0);
    }
};

class EffectItem
{
public:
    float magnitude;
    int area;
    int duration;
    EffectSetting* baseEffect;
};

namespace ActiveEffectFactory
{
struct CheckTargetArgs
{
    unsigned int& FailureReason()
    {
        return *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x2C);
    }
};
typedef bool (*CheckTargetFunction)(CheckTargetArgs&);
extern "C" CheckTargetFunction CheckTargetFunctionsA[];

// src: PC_PDB_2019 0x140c6ac00
bool CheckTargetOverride(EffectItem* effect, CheckTargetArgs& args)
{
    const bool allowed = effect && (!CheckTargetFunctionsA[effect->baseEffect->GetArchetype()] ||
                                    CheckTargetFunctionsA[effect->baseEffect->GetArchetype()](args));
    if (!allowed && !args.FailureReason())
        args.FailureReason() = 1;
    return allowed;
}
}
}   // namespace ns_ActiveEffectFactory_CheckTargetOverride

// @f4 0x140c6ad80
namespace ns_ActiveEffectList_Remove {
struct PointerArray
{
    void** data;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t size;
};

void BSTArray_Remove_MagicTarget(PointerArray* array, uint32_t index, int mode);

void ActiveEffectList_Remove(PointerArray* array, void* value)
{
    uint32_t size = array->size;
    uint32_t found = UINT32_MAX;
    uint32_t index = 0;
    if (size != 0)
    {
        do
        {
            if (found != UINT32_MAX)
                break;
            if (array->data[index] == value)
                found = index;
            ++index;
        } while (index < size);
    }
    if (found != UINT32_MAX)
        BSTArray_Remove_MagicTarget(array, found, 1);
}
}   // namespace ns_ActiveEffectList_Remove

// @f4 0x140c6add0
namespace ns_ActiveEffectList_Save {
class ActiveEffect;
class BGSSaveGameBuffer;

// BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
// src: PDB 1.10.155
struct ActiveEffectArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Active effect array plus the iteration guard.  src: PDB 1.10.155
struct __declspec(align(8)) ActiveEffectList
{
    ActiveEffectArray DataA;
    unsigned __int8 ucIterating;

    void Save(BGSSaveGameBuffer* apSaveGameBuffer);
};

extern "C" void ActiveEffect_SaveActiveEffect(ActiveEffect* apEffect, BGSSaveGameBuffer* apSaveGameBuffer);
extern "C" void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(BGSSaveGameBuffer* apSaveGameBuffer, uint32_t auiValue);

// ActiveEffectList::Save  // src: PDB 1.10.155
void ActiveEffectList::Save(BGSSaveGameBuffer* apSaveGameBuffer)
{
    uint32_t count;
    if (this != nullptr)
        count = DataA.size;
    else
        count = 0;

    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(apSaveGameBuffer, count);

    for (uint32_t i = 0; i < count; ++i)
        ActiveEffect_SaveActiveEffect(static_cast<ActiveEffect**>(DataA.data)[i], apSaveGameBuffer);
}
}   // namespace ns_ActiveEffectList_Save

// @f4 0x140c6ae50
namespace ns_ActiveEffectList_Load {
struct Obj
{
    virtual void Destroy(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Src;

struct Array
{
    Obj** data;
};

void ActiveEffectList_Revert(Array* self);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(Src* src);
void BSTArray_SetSize_MagicTarget(Array* self, uint32_t n);
Obj* ActiveEffect_LoadActiveEffect(Src* src);

void ActiveEffectList_Load(Array* self, Src* src)
{
    ActiveEffectList_Revert(self);
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(src);
    BSTArray_SetSize_MagicTarget(self, count);
    for (uint32_t i = 0; i < count; ++i)
    {
        Obj** slot = &self->data[i];
        Obj* newObj = ActiveEffect_LoadActiveEffect(src);
        Obj* old = *slot;
        if (newObj != old)
        {
            if (newObj)
                _InterlockedIncrement(&newObj->refCount);
            *slot = newObj;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
    }
}
}   // namespace ns_ActiveEffectList_Load

// @f4 0x140c6aef0
namespace ns_ActiveEffectList_FinishLoad {
struct BGSLoadFormBuffer;

struct ActiveEffect
{
    void* vtable;
    void FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

struct ActiveEffectList
{
    BSTPointerArray DataA;
    uint8_t ucIterating;
};

struct Flag
{
    volatile uint32_t value;
};

extern "C" int BSTArray_Remove_MagicTarget(BSTPointerArray* a, uint32_t index, uint32_t count);

void ActiveEffect::FinishLoad(BGSLoadFormBuffer* apLoadGameBuffer)
{
}

void ActiveEffectList_FinishLoad(ActiveEffectList* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t iterating = 0;
    Flag flag;
    flag.value = iterating;

    void** iter = apThis->DataA.size == 0 ? 0 : (void**)apThis->DataA.data;

    while (1)
    {
        uint32_t count = apThis->DataA.size;
        iterating |= 1;
        void** end = count == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)count * 8);
        {
            bool more = iter != end;
            if ((iterating & 1) != 0)
                iterating &= ~1u;
            if (!more)
                return;
        }
        ActiveEffect* effect = (ActiveEffect*)*iter;
        if (effect != 0)
        {
            ((void (__fastcall *)(ActiveEffect*, BGSLoadFormBuffer*))(*(void***)effect)[13])(effect, apLoadGameBuffer);
            iter = (void**)((uint8_t*)iter + 8);
        }
        else
        {
            uint64_t index = ((uint8_t*)iter - (uint8_t*)apThis->DataA.data) >> 3;
            BSTArray_Remove_MagicTarget(&apThis->DataA, (uint32_t)index, 1);
            iter = (&apThis->DataA.size)[0] == 0 ? 0 : (void**)((uint8_t*)apThis->DataA.data + (uint64_t)(uint32_t)index * 8);
        }
    }
}
}   // namespace ns_ActiveEffectList_FinishLoad

// @f4 0x140c6afb0
namespace ns_ActiveEffectList_Revert {
extern "C" void TaskQueueInterface_QueueDeleteActiveEffect(void* self, void* item);
extern "C" void* TaskQueueInterface_pInstance;

struct Cls {
    void** data;
    uint8_t unk08[8];
    uint32_t size;
};

struct RefCounted {
    volatile long refCount;
};

extern "C" void ActiveEffectList_Revert(Cls* self, void* arg)
{
    if (self->size == 0) {
        return;
    }
    do {
        uint32_t idx = self->size - 1;
        void* item = self->data[idx];
        if (item != nullptr && arg != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(item);
            reinterpret_cast<void(*)(void*, void*)>(vtbl[0xe])(item, arg);
        }
        TaskQueueInterface_QueueDeleteActiveEffect(TaskQueueInterface_pInstance, item);

        uint32_t idx2 = self->size - 1;
        void** slot = &self->data[idx2];
        void* p = *slot;
        if (p != nullptr) {
            *slot = nullptr;
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(p) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(p);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p, 1);
            }
        }

        uint32_t idx3 = self->size - 1;
        void* q = self->data[idx3];
        if (q != nullptr) {
            RefCounted* rc = reinterpret_cast<RefCounted*>(reinterpret_cast<uint8_t*>(q) + 8);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(q);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(q, 1);
            }
        }
    } while (--self->size != 0);
}
}   // namespace ns_ActiveEffectList_Revert
