// Functions of shared/formcomponents/TESContainer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14014e890
namespace ns_TESContainer_FreeObjectList {
class MemoryManager;
class TESContainer;
class MemoryManager {
    friend class TESContainer;
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};
class TESContainer {
public:
    void FreeObjectList();
};

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS_2;
void ContainerItemExtra_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x14014e890
void TESContainer::FreeObjectList()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v2;
    uint8_t *this_00;
    uint32_t v3;

    MemoryContextScope ctx0(0x62);
    for (v3 = 0; v3 < *(uint32_t *)(self + 0x10); v3 = v3 + 1) {
        v2 = *(uint8_t **)(*(int64_t *)(self + 8) + (uint64_t)v3 * 8);
        if (v2 != (uint8_t *)0x0) {
            this_00 = *(uint8_t **)((int64_t)v2 + 0x10);
            if (this_00 != (uint8_t *)0x0) {
                ContainerItemExtra_dtor(this_00);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
                }
                ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(this_00), false);
            }
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
            }
            ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
        }
    }
    v2 = *(uint8_t **)(self + 8);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState((char *)(&MemoryManager_Instance_cbuffer), (uint32_t *)&MemoryManager_Instance_uiinitFence);
    }
    ((MemoryManager *)((uint8_t *)&MemoryManager_Instance_cbuffer))->Deallocate((void *)(v2), false);
    *(uint64_t *)(self + 8) = 0;
    *(uint32_t *)(self + 0x10) = 0;
    return;
}
}   // namespace ns_TESContainer_FreeObjectList

// @f4 0x14014e9d0
namespace ns_TESContainer_AddObject_TESObject_int_ContainerItemExtra {
extern __declspec(thread) uint32_t etMemContextS_2;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline void* AllocateFromHeap(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct MemoryContextScope {
    uint32_t saved;

    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
};

struct ExtraData {
    void* unk00;
    void* unk08;
    float unk10;

    ExtraData* ContainerItemExtra_ctor();
    bool ContainerItemExtra_Compare(const ExtraData* other) const;
    void ContainerItemExtra_Copy(const ExtraData* other);
    bool ContainerItemExtra_IsEmpty() const;
};

struct CountedEntry {
    uint32_t count;     // +0x00
    const void* key;    // +0x08
    ExtraData* extra;   // +0x10

    CountedEntry() : count(1), key(0), extra(0) {}
};

struct CountedList {
    void* unk00;
    CountedEntry** entries;  // +0x08
    uint32_t size;           // +0x10

    void TESContainer_AddToHead(CountedEntry* entry);
    CountedEntry* TESContainer_AddObject_TESObject_int_ContainerItemExtra(const void* key, uint32_t amount, ExtraData* extra);
};

CountedEntry* CountedList::TESContainer_AddObject_TESObject_int_ContainerItemExtra(const void* key, uint32_t amount, ExtraData* extra)
{
    MemoryContextScope scope(0x62);
    if (!key || !amount)
        return 0;
    if (extra && extra->ContainerItemExtra_IsEmpty())
        extra = 0;
    CountedEntry* entry = 0;
    bool found = false;
    for (uint32_t i = 0; i < size; ++i) {
        entry = entries[i];
        if (entry && entry->key == key) {
            if (entry->extra) {
                if (extra && !entry->extra->ContainerItemExtra_Compare(extra)) {
                    found = true;
                    break;
                }
            } else if (!extra) {
                found = true;
                break;
            }
        }
    }
    if (!found) {
        void* memory = AllocateFromHeap(sizeof(CountedEntry));
        entry = memory ? new (memory) CountedEntry() : 0;
        entry->count = amount;
        entry->key = key;
        if (extra) {
            void* data = AllocateFromHeap(sizeof(ExtraData));
            ExtraData* copy = data ? static_cast<ExtraData*>(data)->ContainerItemExtra_ctor() : 0;
            entry->extra = copy;
            copy->ContainerItemExtra_Copy(extra);
        }
        TESContainer_AddToHead(entry);
    } else {
        entry->count += amount;
    }
    return entry;
}
}   // namespace ns_TESContainer_AddObject_TESObject_int_ContainerItemExtra

// @f4 0x14014ed70
namespace ns_TESContainer_AddDuplicateObject {
extern __declspec(thread) unsigned etMemContextS_2;struct Tag{unsigned old;Tag(unsigned v):old(etMemContextS_2){etMemContextS_2=v;}~Tag(){etMemContextS_2=old;}};extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Heap MemoryManager_Instance_cbuffer;
// src: PC_PDB_2019 0x14014ed70
class TESBoundObject;class ContainerItemExtra;class ContainerObject{public:int i_count;TESBoundObject*pObj;ContainerItemExtra*pItemExtra;ContainerObject():i_count(1),pObj(0),pItemExtra(0){}void Copy(ContainerObject*);};class TESContainer{public:virtual ~TESContainer();ContainerObject**pContainerObjectsA;unsigned uiNumContainerObjects;void AddDuplicateObject(ContainerObject*);protected:void AddToHead(ContainerObject*);};
void TESContainer::AddDuplicateObject(ContainerObject*pCObj){if(pCObj){Tag tag(0x62);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);void*memory=MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(ContainerObject),0,false);ContainerObject*copy=memory?new(memory)ContainerObject:0;copy->Copy(pCObj);AddToHead(copy);}}
}   // namespace ns_TESContainer_AddDuplicateObject
