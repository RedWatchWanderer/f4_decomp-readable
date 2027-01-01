// Functions of shared/formcomponents/TESReactionForm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSSimpleList.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/InstancePool.h"
#include "shared/ListNode.h"
#include "shared/PoolState.h"
#include "shared/ValueChainNode.h"
#include "BaseFormComponent.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "types/TESFaction.h"
#include "types/GROUP_REACTION.h"
#include "enums/FIGHT_REACTION.h"

// @f4 0x140165180  shared/formcomponents/TESReactionForm.cpp:1403
namespace BSStreamer {
struct ScrapStreamer {
    uint64_t BufferA;
    uint64_t unk08;
    const uint8_t* pLoc;
};
}

struct Quad {
    uint8_t b0, b1, b2, b3;
};

struct Record {
    uint64_t pForm;
    Quad iReaction;
    Quad iFightReaction;
};

static inline void ReadQuad(Quad* dst, BSStreamer::ScrapStreamer* stream)
{
    dst->b0 = *stream->pLoc++;
    dst->b1 = *stream->pLoc++;
    dst->b2 = *stream->pLoc++;
    dst->b3 = *stream->pLoc++;
}

void GROUP_REACTION_LoadFrom(Record* out, BSStreamer::ScrapStreamer* stream)
{
    union {
        uint32_t value;
        Quad quad;
    } head;
    head.value = 0;
    ReadQuad(&head.quad, stream);
    ReadQuad(&out->iReaction, stream);
    ReadQuad(&out->iFightReaction, stream);
    out->pForm = head.value;
}

// @f4 0x140165250  shared/formcomponents/TESReactionForm.cpp:49
namespace ns_TESReactionForm_ctor {
// Not a PairOfUInt32: the PDB (PC_PDB_2019) shows TESReactionForm: BSSimpleList<GROUP_REACTION*> m_reactionList at +8 here. A plain pair until the real type is written.
struct PairOfUInt32 {
    uint32_t first;
    uint32_t second;
};

// TESReactionForm: the two spin locks occupy offsets 8 and 0x10 and the
// reaction type byte sits at 0x18; the vftable is installed by the constructor.
class TESReactionForm {
public:
    TESReactionForm() : m_reactionList_m_item(), m_reactionList_m_pkNext(), m_cGroupFormType(14) {}
    virtual void Update();
    PairOfUInt32 m_reactionList_m_item;
    PairOfUInt32 m_reactionList_m_pkNext;
    uint8_t m_cGroupFormType;
};

TESReactionForm* TESReactionForm_ctor(TESReactionForm* p)
{
    p->TESReactionForm::TESReactionForm();
    return p;
}
}   // namespace ns_TESReactionForm_ctor

// @f4 0x140165280  shared/formcomponents/TESReactionForm.cpp:57
namespace ns_TESReactionForm_dtor {
struct Member8
{
	char data[0x8];
};

struct TESReactionForm
{
	void** pVtable;
	Member8 m_reactionList;
};
extern void* TESReactionForm_vftable[];
void TESReactionForm_FreeReactionList(TESReactionForm* apThis);
void BSSimpleList_GROUP_REACTION_dtor(void* apThis);
extern void* BaseFormComponent_vftable[];

void TESReactionForm_dtor(TESReactionForm* apThis)
{
	apThis->pVtable = TESReactionForm_vftable;
	TESReactionForm_FreeReactionList(apThis);
	BSSimpleList_GROUP_REACTION_dtor(&apThis->m_reactionList);
	apThis->pVtable = BaseFormComponent_vftable;
}
}   // namespace ns_TESReactionForm_dtor

// @f4 0x1401652c0  shared/formcomponents/TESReactionForm.cpp:65
struct UnkObject {
    uint64_t unk00;
    uint64_t m_reactionList_m_item;
    uint64_t m_reactionList_m_pkNext;
    uint8_t m_cGroupFormType;
};

void TESReactionForm_InitializeDataComponent(UnkObject* self) {
    self->m_cGroupFormType = 14;
}

// @f4 0x1401652d0  shared/formcomponents/TESReactionForm.cpp:74
namespace ns_TESReactionForm_ClearDataComponent {
class TESReactionForm;
extern "C" void TESReactionForm_FreeReactionList(void* self);
// src: PC_PDB_2019 0x1401652d0
void TESReactionForm_ClearDataComponent(TESReactionForm* self) { TESReactionForm_FreeReactionList(self); }
}   // namespace ns_TESReactionForm_ClearDataComponent

// @f4 0x1401652e0  shared/formcomponents/TESReactionForm.cpp:176
namespace ns_TESReactionForm_CopyComponent {



extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateReactionMemory(size_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
}

struct BSSimpleList_GROUP_REACTION_ptr
{
    GROUP_REACTION* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;

    explicit BSSimpleList_GROUP_REACTION_ptr(GROUP_REACTION* value) : m_item(value), m_pkNext(0) {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    void CopyComponent(BaseFormComponent* component);
    void TESReactionForm_FreeReactionList();

    BSSimpleList_GROUP_REACTION_ptr m_reactionList;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t value)
    {
        previous = etMemContextS;
        etMemContextS = value;
    }

    void Leave() { etMemContextS = previous; }
};

void TESReactionForm::CopyComponent(BaseFormComponent* apCopyFC)
{
    AllocationContextScope allocation;
    allocation.Enter(0x62);

    TESReactionForm* pCopy = dynamic_cast<TESReactionForm*>(apCopyFC);
    if (pCopy)
    {
        TESReactionForm_FreeReactionList();
        BSSimpleList_GROUP_REACTION_ptr* destination = &m_reactionList;
        for (BSSimpleList_GROUP_REACTION_ptr* pCopyReactionList = &pCopy->m_reactionList; pCopyReactionList; pCopyReactionList = pCopyReactionList->m_pkNext)
        {
            GROUP_REACTION* reaction = pCopyReactionList->m_item;
            if (!reaction)
                break;
            GROUP_REACTION* copied = static_cast<GROUP_REACTION*>(AllocateReactionMemory(sizeof(GROUP_REACTION)));
            copied->pForm = reaction->pForm;
            copied->iReaction = reaction->iReaction;
            copied->iFightReaction = reaction->iFightReaction;

            BSSimpleList_GROUP_REACTION_ptr* tail = destination;
            while (tail->m_pkNext)
                tail = tail->m_pkNext;
            if (tail->m_item)
            {
                void* memory = AllocateReactionMemory(sizeof(BSSimpleList_GROUP_REACTION_ptr));
                tail->m_pkNext = memory ? new (memory) BSSimpleList_GROUP_REACTION_ptr(copied) : 0;
            }
            else
            {
                tail->m_item = copied;
            }
            if (destination->m_pkNext)
                destination = destination->m_pkNext;
        }
    }
    allocation.Leave();
}
}   // namespace ns_TESReactionForm_CopyComponent

// @f4 0x140165490  shared/formcomponents/TESReactionForm.cpp:121
namespace ns_TESReactionForm_InitComponent {
// src: PC_PDB_2019 0x140165490

class TESFile;

struct GROUP_REACTION
{
    TESForm* pForm;
    int iReaction;
    int iFightReaction;
};


class TESReactionForm : public BaseFormComponent
{
public:
    virtual void InitComponent(TESForm* apOwner);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    TESFile* TESForm_GetFile(TESForm* apForm, int aiIndex);
    void TESForm_AddCompileIndex(unsigned int* apID, TESFile* apFile);
    TESForm* TESForm_GetFormByNumericID(unsigned int auiID);
    void BSSimpleList_GROUP_REACTION_RemoveAll(BSSimpleList<GROUP_REACTION*>* apNode,
                       void* apCallback, void* apParam);
    void MemoryManager_Deallocate(char* apManager, void* apMemory, bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void FreeMemory(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apMemory, false);
}

void TESReactionForm::InitComponent(TESForm* apOwner)
{
    BSMemoryContext context(0x62);
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    TESFile* pownerFile = apOwner ? TESForm_GetFile(apOwner, -1) : 0;
    while (pList)
    {
        GROUP_REACTION* reaction = pList->m_item;
        if (!reaction)
            break;

        uint32_t tempID = (uint32_t)(uintptr_t)reaction->pForm;
        TESForm_AddCompileIndex(&tempID, pownerFile);
        reaction->pForm = TESForm_GetFormByNumericID(tempID);
        if (reaction->pForm)
        {
            pList = pList->m_pkNext;
            continue;
        }

        BSSimpleList<GROUP_REACTION*>* pNext = pList->m_pkNext;
        if (pNext)
        {
            pList->m_pkNext = pNext->m_pkNext;
            pList->m_item = pNext->m_item;
            pNext->m_pkNext = 0;
            BSSimpleList_GROUP_REACTION_RemoveAll(pNext, 0, 0);
            FreeMemory(pNext);
        }
        else
        {
            pList->m_item = 0;
        }
        FreeMemory(reaction);
    }
}
}   // namespace ns_TESReactionForm_InitComponent

// @f4 0x140165710  shared/formcomponents/TESReactionForm.cpp:1121
namespace ns_TESReactionForm_GetLowestReaction {

// A node of the engine's singly linked list; the head node is stored in the owner.
struct BSSimpleList_GROUP_REACTION_ptr
{
    GROUP_REACTION*     m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

struct TESReactionForm
{
    int32_t TESReactionForm_GetLowestReaction(void** bestObject, bool (*filter)(void* object, void* context), void* context);

    uint64_t       unk00;
    BSSimpleList_GROUP_REACTION_ptr m_reactionList; // 0x08
};

// Finds the lowest rank among the items the filter accepts (all of them without a filter), optionally returning
// the object that has it. Returns 0 when nothing qualifies.
int32_t TESReactionForm::TESReactionForm_GetLowestReaction(void** retForm, bool (*apfnFilter)(void* object, void* aiFilterData), void* aiFilterData)
{
    int32_t retVal = 0x7FFFFFFF;
    for (BSSimpleList_GROUP_REACTION_ptr* pList = &m_reactionList; pList; pList = pList->m_pkNext)
    {
        GROUP_REACTION* fr = pList->m_item;
        if (!fr)
            break;
        if (!apfnFilter || apfnFilter(fr->pForm, aiFilterData))
        {
            if (fr->iReaction < retVal)
            {
                retVal = fr->iReaction;
                if (retForm)
                    *retForm = fr->pForm;
            }
        }
    }
    if (retVal == 0x7FFFFFFF)
        return 0;
    return retVal;
}
}   // namespace ns_TESReactionForm_GetLowestReaction

// @f4 0x1401657b0  shared/formcomponents/TESReactionForm.cpp:1155
namespace ns_TESReactionForm_GetHighestReaction {

struct BSSimpleList_GROUP_REACTION_ptr {
    GROUP_REACTION* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

typedef bool (*PriorityFilter)(void* object, void* context);

struct TESReactionForm {
    int32_t TESReactionForm_GetHighestReaction(void** best, PriorityFilter filter, void* context);

    uint64_t unk00;
    BSSimpleList_GROUP_REACTION_ptr m_reactionList;
};

// Returns the highest priority accepted by the filter (0 when none) and its object.
int32_t TESReactionForm::TESReactionForm_GetHighestReaction(void** retForm, PriorityFilter apfnFilter, void* aiFilterData) {
    int32_t retVal = static_cast<int32_t>(0x80000000);
    for (BSSimpleList_GROUP_REACTION_ptr* pList = &m_reactionList; pList; pList = pList->m_pkNext) {
        GROUP_REACTION* fr = pList->m_item;
        if (!fr) {
            break;
        }
        if (!apfnFilter || apfnFilter(fr->pForm, aiFilterData)) {
            if (fr->iReaction > retVal) {
                retVal = fr->iReaction;
                if (retForm) {
                    *retForm = fr->pForm;
                }
            }
        }
    }
    if (retVal != static_cast<int32_t>(0x80000000)) {
        return retVal;
    }
    return 0;
}
}   // namespace ns_TESReactionForm_GetHighestReaction

// @f4 0x1401659e0  shared/formcomponents/TESReactionForm.cpp:1187
namespace ns_TESReactionForm_GetReaction {

struct BSSimpleList_GROUP_REACTION_ptr
{
    GROUP_REACTION* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

struct TESReactionForm
{
    uint8_t unknown000[8];
    BSSimpleList_GROUP_REACTION_ptr m_reactionList;
    uint32_t GetReaction(TESForm* key);
};

uint32_t TESReactionForm::GetReaction(TESForm* apForm)
{
    if (apForm == nullptr)
        return 0;
    BSSimpleList_GROUP_REACTION_ptr* pList = &m_reactionList;
    while (pList != nullptr)
    {
        GROUP_REACTION* fr = pList->m_item;
        if (fr == nullptr)
            return 0;
        if (fr->pForm == apForm)
            return fr->iReaction;
        pList = pList->m_pkNext;
    }
    return 0;
}
}   // namespace ns_TESReactionForm_GetReaction

// @f4 0x140165a20  shared/formcomponents/TESReactionForm.cpp:1253
namespace ns_TESReactionForm_ModReaction {
// src: PC_PDB_2019 0x140165a20


struct GROUP_REACTION
{
    TESForm* pForm;
    int iReaction;
    int iFightReaction;
};


class TESReactionForm : public BaseFormComponent
{
public:
    void ModReaction(TESForm* apForm, int aiReaction);

private:
    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

extern "C"
{
    void operator_delete_BGSAIWorldLocation(void* apMemory);
    void BSSimpleList_GROUP_REACTION_Remove(BSSimpleList<GROUP_REACTION*>* apList,
                       GROUP_REACTION* const& arReaction,
                       void* apUnused1, void* apUnused2);
    void* MemoryManager_Allocate(char* apManager, uint64_t auiSize, unsigned int auiAlign,
                        bool abUnknown);
    void MemoryManager_UpdateInitState(char* apManager, unsigned int* apInitState);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
}

class BSMemoryContext
{
public:
    BSMemoryContext(uint32_t auiContext) : m_uiPrevious(etMemContextS)
    {
        etMemContextS = auiContext;
    }

    ~BSMemoryContext()
    {
        etMemContextS = m_uiPrevious;
    }

private:
    uint32_t m_uiPrevious;
};

inline void* AllocateMemory(uint64_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, auiSize, 0, false);
}

inline BSSimpleList<GROUP_REACTION*>* NewListNode(GROUP_REACTION* apReaction)
{
    BSSimpleList<GROUP_REACTION*>* pNew =
        (BSSimpleList<GROUP_REACTION*>*)AllocateMemory(0x10);
    if (pNew)
    {
        pNew->m_item = apReaction;
        pNew->m_pkNext = 0;
    }
    else
    {
        return 0;
    }
    return pNew;
}

void TESReactionForm::ModReaction(TESForm* apForm, int aiReaction)
{
    BSMemoryContext context(0x62);
    if (!apForm || !aiReaction)
        return;
    BSSimpleList<GROUP_REACTION*>* pList = &m_reactionList;
    for (BSSimpleList<GROUP_REACTION*>* pNode = pList; pNode;
         pNode = pNode->m_pkNext)
    {
        GROUP_REACTION* pItem = pNode->m_item;
        if (!pItem)
            break;
        GROUP_REACTION* fr = pItem;
        if (pItem->pForm == apForm)
        {
            pItem->iReaction += aiReaction;
            if (!pItem->iReaction)
            {
                BSSimpleList_GROUP_REACTION_Remove(pList, fr, 0, 0);
                operator_delete_BGSAIWorldLocation(pItem);
            }
            return;
        }
    }

    GROUP_REACTION* pReaction = (GROUP_REACTION*)AllocateMemory(0x10);
    pReaction->pForm = apForm;
    pReaction->iReaction = aiReaction;

    BSSimpleList<GROUP_REACTION*>* pTail = pList;
    while (pTail->m_pkNext)
        pTail = pTail->m_pkNext;

    if (pTail->m_item)
        pTail->m_pkNext = NewListNode(pReaction);
    else
        pTail->m_item = pReaction;

}
}   // namespace ns_TESReactionForm_ModReaction

// @f4 0x140165ba0  shared/formcomponents/TESReactionForm.cpp:1297
namespace ns_TESReactionForm_GetFactionCombatRelation {

struct BSSimpleList_GROUP_REACTION_ptr
{
    GROUP_REACTION* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

struct TESReactionForm
{
    uint8_t unknown000[8];
    BSSimpleList_GROUP_REACTION_ptr m_reactionList;
    uint32_t GetFactionCombatRelation(TESForm* key);
};

uint32_t TESReactionForm::GetFactionCombatRelation(TESForm* apForm)
{
    if (apForm == nullptr)
        return FIGHT_REACTION_NEUTRAL;
    BSSimpleList_GROUP_REACTION_ptr* pList = &m_reactionList;
    while (pList != nullptr)
    {
        GROUP_REACTION* fr = pList->m_item;
        if (fr == nullptr)
            return FIGHT_REACTION_NEUTRAL;
        if (fr->pForm == apForm)
            return fr->iFightReaction;
        pList = pList->m_pkNext;
    }
    return FIGHT_REACTION_NEUTRAL;
}
}   // namespace ns_TESReactionForm_GetFactionCombatRelation

// @f4 0x140165d30  shared/formcomponents/TESReactionForm.cpp:1357
namespace ns_TESReactionForm_SaveGame {


struct GROUP_REACTION {
    TESForm* pForm;
    int32_t iReaction;
    int32_t iFightReaction;
};

#pragma pack(push, 1)
struct BGSSaveLoadFormHeader {
    uint8_t FormIDIndex[3];
    uint32_t iChangeFlags;

    bool GetChangeFlag(unsigned int auiBit) const { return ((iChangeFlags >> auiBit) & 1) != 0; }
};
#pragma pack(pop)

class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
    unsigned int StartVariableSizedValue();
    void SaveVariableSizedValue(unsigned int auiValue, unsigned int auiStart);

    template <class T>
    void SaveData(T aValue) {
        unsigned int uiNewPos = uiPosition + sizeof(T);
        if (uiNewPos > uiBufferSize) {
            ExpandBuffer(uiNewPos);
        }
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

protected:
    void ExpandBuffer(unsigned int auiNewSize);

    void* pUnknown;
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiPosition;
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
    BGSSaveLoadFormHeader Header;
};

class TESReactionForm : public BaseFormComponent {
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    BSSimpleList<GROUP_REACTION*> m_reactionList;
    unsigned char m_cGroupFormType;
};

// src: PC_PDB_2019 0x140165d30
void TESReactionForm::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    if (apSaveGameBuffer->Header.GetChangeFlag(2)) {
        unsigned int isaveGameCount = 0;
        unsigned int isaveGameBufferPos = apSaveGameBuffer->StartVariableSizedValue();
        for (BSSimpleList<GROUP_REACTION*>* plist = &m_reactionList; plist; plist = plist->m_pkNext) {
            GROUP_REACTION* preaction = plist->m_item;
            if (preaction) {
                apSaveGameBuffer->SaveFormID(preaction->pForm, 0);
                apSaveGameBuffer->SaveData(preaction->iReaction);
                apSaveGameBuffer->SaveData(preaction->iFightReaction);
                ++isaveGameCount;
            }
        }
        apSaveGameBuffer->SaveVariableSizedValue(isaveGameCount, isaveGameBufferPos);
    }
}
}   // namespace ns_TESReactionForm_SaveGame

// @f4 0x140165e20  shared/formcomponents/TESReactionForm.cpp:1371
namespace ns_TESReactionForm_LoadGame {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;                          // the memory manager
extern int MemoryManager_Instance_uiinitFence;                           // its initialization state (2 = ready)

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
    void Deallocate(void* memory, bool aligned) throw();
};

static inline void* LocalAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
}

static inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct BGSLoadFormBuffer
{
    uint8_t pad00[0x40];
    uint32_t iChangeFlags;             // 0x40

    bool IsFlag2() const { return (iChangeFlags >> 2) & 1; }
};


uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadFormBuffer* file) throw();
bool BGSLoadGameBuffer_LoadFormID(BGSLoadFormBuffer* file, uint32_t* formID) throw();
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadFormBuffer* file, void* data, uint32_t size, uint32_t count) throw();
TESForm* TESForm_GetFormByNumericID(uint32_t formID) throw();

struct GROUP_REACTION
{
    TESForm* pForm;              // 0x00
    uint32_t iReaction;           // 0x08
    uint32_t iFightReaction;           // 0x0C
};

struct BSSimpleList_GROUP_REACTION_ptr
{
    BSSimpleList_GROUP_REACTION_ptr(GROUP_REACTION* i) : m_item(i), m_pkNext(0) {}

    GROUP_REACTION* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

struct TESReactionForm
{
    void TESReactionForm_FreeReactionList() throw();
    void TESReactionForm_LoadGame(BGSLoadFormBuffer* file);

    void* vtable;
    BSSimpleList_GROUP_REACTION_ptr m_reactionList;    // 0x08
};

void TESReactionForm::TESReactionForm_LoadGame(BGSLoadFormBuffer* file)
{
    ScopedMemoryContext scope(0x62);
    if (file->IsFlag2())
    {
        TESReactionForm_FreeReactionList();
        uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(file);
        if (count)
        {
            uint64_t i = count;
            do
            {
                GROUP_REACTION* preaction = (GROUP_REACTION*)LocalAllocate(sizeof(GROUP_REACTION));
                uint32_t formID = 0;
                BGSLoadGameBuffer_LoadFormID(file, &formID);
                preaction->pForm = TESForm_GetFormByNumericID(formID);
                BGSLoadGameBuffer_LoadDataEndian(file, &preaction->iReaction, 4, 4);
                BGSLoadGameBuffer_LoadDataEndian(file, &preaction->iFightReaction, 4, 4);
                if (preaction->pForm)
                {
                    if (m_reactionList.m_item)
                    {
                        void* memory = LocalAllocate(sizeof(BSSimpleList_GROUP_REACTION_ptr));
                        BSSimpleList_GROUP_REACTION_ptr* node = memory ? new (memory) BSSimpleList_GROUP_REACTION_ptr(m_reactionList.m_item) : 0;
                        node->m_pkNext = m_reactionList.m_pkNext;
                        m_reactionList.m_pkNext = node;
                    }
                    m_reactionList.m_item = preaction;
                }
                else
                    Free(preaction);
            } while (--i);
        }
    }
}
}   // namespace ns_TESReactionForm_LoadGame

// @f4 0x140165fd0  shared/formcomponents/TESReactionForm.cpp:290
namespace ns_TESReactionForm_RemoveReactionItem {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class MemoryManager
{
public:
    void Deallocate(void* p, bool aligned) throw();
};

struct BSSimpleList_GROUP_REACTION_ptr
{
    void* m_item;                 // 0x00
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;       // 0x08
};

void BSSimpleList_GROUP_REACTION_RemoveAll(BSSimpleList_GROUP_REACTION_ptr* node, int a, int b) throw();

struct TESReactionForm
{
    char pad00[8];
    BSSimpleList_GROUP_REACTION_ptr m_reactionList;       // 0x08

    void TESReactionForm_RemoveReactionItem(GROUP_REACTION* key);
};

void TESReactionForm::TESReactionForm_RemoveReactionItem(GROUP_REACTION* apRemove)
{
    ScopedMemoryContext scope(0x62);
    for (BSSimpleList_GROUP_REACTION_ptr* pList = &m_reactionList; pList; pList = pList->m_pkNext)
    {
        if (pList->m_item == apRemove)
        {
            BSSimpleList_GROUP_REACTION_ptr* next = pList->m_pkNext;
            if (next)
            {
                pList->m_pkNext = next->m_pkNext;
                pList->m_item = next->m_item;
                next->m_pkNext = 0;
                BSSimpleList_GROUP_REACTION_RemoveAll(next, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(next, false);
            }
            else
            {
                pList->m_item = 0;
            }
            return;
        }
    }
}
}   // namespace ns_TESReactionForm_RemoveReactionItem

// @f4 0x1401660f0  bscore/BSSimpleList.inl:40
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_GROUP_REACTION_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_GROUP_REACTION_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->m_item = 0;
}

// @f4 0x140166190
namespace ns_BSSimpleList_GROUP_REACTION_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_GROUP_REACTION_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* m_item;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_GROUP_REACTION_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_GROUP_REACTION_scalar_deleting_dtor(int flags)
{
    BSSimpleList_GROUP_REACTION_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_scalar_deleting_dtor

// @f4 0x1401661f0
namespace ns_TESReactionForm_scalar_deleting_dtor {
// TESReactionForm_scalar_deleting_dtor: TESReactionForm, virtual function slot 0 (the deleting destructor). Clears
// the reactions, destroys the reaction list, unwinds to BaseFormComponent, then returns the
// object to its pool when bit 0 of a_flags asks for it.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

struct ReactionList;

void BSSimpleList_GROUP_REACTION_dtor(ReactionList* a_list) throw();

struct ReactionList
{
    ~ReactionList() throw()
    {
        BSSimpleList_GROUP_REACTION_dtor(this);
    }

    void* m_item;
    void* m_pkNext;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() throw() {}
};

class TESReactionForm : public BaseFormComponent
{
public:
    virtual ~TESReactionForm() throw()
    {
        FreeReactionList();
    }

    void FreeReactionList() throw();

    TESReactionForm* TESReactionForm_scalar_deleting_dtor(unsigned int a_flags);

    ReactionList m_reactionList;
};

TESReactionForm* TESReactionForm::TESReactionForm_scalar_deleting_dtor(unsigned int a_flags)
{
    this->TESReactionForm::~TESReactionForm();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_TESReactionForm_scalar_deleting_dtor

// @f4 0x140166270  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_GROUP_REACTION_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_GROUP_REACTION_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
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
}   // namespace ns_BSSimpleList_GROUP_REACTION_AddHead

// @f4 0x140166310  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_GROUP_REACTION_AddTail {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// Allocates from the game heap, setting the heap up first if needed.
inline void* GameHeapAlloc(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Singly linked list whose head node is stored inline (BSSimpleList).
struct BSSimpleList_GROUP_REACTION_ptr
{
    void* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;  // 0x08

    BSSimpleList_GROUP_REACTION_ptr(void* newItem) : m_item(newItem), m_pkNext(0) {}
};

typedef BSSimpleList_GROUP_REACTION_ptr* (*NodeFactory)(void* item, void* context);

// Appends item at the end of the list; the factory, when given, makes the new node.
void BSSimpleList_GROUP_REACTION_AddTail(BSSimpleList_GROUP_REACTION_ptr* list, void* const* item, NodeFactory apAllocateFn, void* apArg)
{
    if (*item)
    {
        BSSimpleList_GROUP_REACTION_ptr* pkCur = list;
        while (pkCur->m_pkNext)
            pkCur = pkCur->m_pkNext;

        if (pkCur->m_item)
        {
            if (apAllocateFn)
            {
                pkCur->m_pkNext = apAllocateFn(*item, apArg);
            }
            else
            {
                void* memory = GameHeapAlloc(sizeof(BSSimpleList_GROUP_REACTION_ptr));
                pkCur->m_pkNext = memory ? new (memory) BSSimpleList_GROUP_REACTION_ptr(*item) : 0;
            }
        }
        else
        {
            pkCur->m_item = *item;
        }
    }
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_AddTail

// @f4 0x140166430  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_GROUP_REACTION_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct BSSimpleList_GROUP_REACTION_ptr
{
    void* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

typedef void (*NodeDeleter)(BSSimpleList_GROUP_REACTION_ptr* node, void* context);

void BSSimpleList_GROUP_REACTION_RemoveAll(BSSimpleList_GROUP_REACTION_ptr* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_GROUP_REACTION_Remove(BSSimpleList_GROUP_REACTION_ptr* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    BSSimpleList_GROUP_REACTION_ptr* second = list->m_pkNext;
    if (!second && !list->m_item)
        return;
    BSSimpleList_GROUP_REACTION_ptr* prev = list;
    BSSimpleList_GROUP_REACTION_ptr* pkFirst = list;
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
                BSSimpleList_GROUP_REACTION_RemoveAll(second, 0);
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
            BSSimpleList_GROUP_REACTION_RemoveAll(pkFirst, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkFirst, false);
        }
    }
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_Remove

// @f4 0x140166560  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_GROUP_REACTION_RemoveAll {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Singly linked list node; the list head is a node too.
struct BSSimpleList_GROUP_REACTION_ptr
{
    typedef void (*RemoveCallback)(BSSimpleList_GROUP_REACTION_ptr* node, void* context);

    void* m_item;      // 0x00
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;  // 0x08

    ~BSSimpleList_GROUP_REACTION_ptr() { BSSimpleList_GROUP_REACTION_RemoveAll(0, 0); }
    static void operator delete(void* memory) { GameHeapFree(memory); }

    void BSSimpleList_GROUP_REACTION_RemoveAll(RemoveCallback callback, void* context);
};

// Unlinks every node after this one, handing each to the callback or freeing it (with its own tail), then clears the item.
void BSSimpleList_GROUP_REACTION_ptr::BSSimpleList_GROUP_REACTION_RemoveAll(RemoveCallback apDeallocateFn, void* apArg)
{
    while (m_pkNext)
    {
        BSSimpleList_GROUP_REACTION_ptr* pkSave = m_pkNext->m_pkNext;
        m_pkNext->m_pkNext = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(m_pkNext, apArg);
        }
        else
        {
            delete m_pkNext;
        }
        m_pkNext = pkSave;
    }
    m_item = 0;
}
}   // namespace ns_BSSimpleList_GROUP_REACTION_RemoveAll

// @f4 0x140166630  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_GROUP_REACTION_RemoveHead {
struct BSSimpleList_GROUP_REACTION_ptr
{
    void* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* m_item;
    BSSimpleList_GROUP_REACTION_ptr* m_pkNext;
};

struct NodePool;

typedef void (*NodeCallback)(BSSimpleList_GROUP_REACTION_ptr* node, void* context);

void BSSimpleList_GROUP_REACTION_RemoveAll(BSSimpleList_GROUP_REACTION_ptr* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_GROUP_REACTION_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    BSSimpleList_GROUP_REACTION_ptr* pkNext = list->m_pkNext;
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
            BSSimpleList_GROUP_REACTION_RemoveAll(pkNext, 0, 0);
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
}   // namespace ns_BSSimpleList_GROUP_REACTION_RemoveHead
