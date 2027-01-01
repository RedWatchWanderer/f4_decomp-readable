// Functions of shared/tesforms/character/BGSLocAlias in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/OwnedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TESCondition.h"
#include "types/BGSKeyword.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSLocation.h"
#include "types/TESConditionItem.h"
#include "enums/BSContainer.h"
#include "BSTArray.inl"
#include "BSTArray_inst.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x14056a660  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_BGSLocAlias_lambda_95457f20_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSLocAlias_lambda_95457f20_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSLocAlias_lambda_95457f20_operator_call

// @f4 0x14056a690  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSLocAlias_lambda_95457f20_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x14056a6c0  shared/tesforms/character/BGSLocAlias.cpp:45
namespace ns_BGSLocAlias_ctor {
extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const BGSBaseAlias_vftable[];
extern const void* const BGSLocAlias_vftable[];

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void* MemoryManager_Allocate(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);

struct AliasData;
AliasData* TESCondition_ctor(void* memory);


BSFixedString* BSFixedString_ctor_char(BSFixedString* name, const char* text);

// A location alias being constructed: the base alias fields followed by the location ones.
struct BGSLocAlias {
    const void* dispatch;           // 0x00
    BSFixedString AliasName;       // 0x08
    uint64_t pOwningQuest;                 // 0x10
    int32_t uiAliasID;                  // 0x18
    uint32_t uiFlags;                 // 0x1c
    uint16_t eFillType;                 // 0x20
    uint64_t pForcedLoc;                 // 0x28
    uint64_t pForcedFromAliasFilter;                 // 0x30
    uint64_t pExternalQuest;                 // 0x38
    AliasData* pConditions;      // 0x40
    int64_t unk48;                  // 0x48
    int64_t unk50;                  // 0x50
    int32_t uiClosestToAlias;                  // 0x58
};

BGSLocAlias* BGSLocAlias_ctor(BGSLocAlias* alias)
{
    alias->dispatch = BGSBaseAlias_vftable;
    BSFixedString_ctor_char(&alias->AliasName, 0);
    alias->pOwningQuest = 0;
    alias->uiAliasID = -1;
    alias->uiFlags = 0;
    alias->dispatch = BGSLocAlias_vftable;
    alias->eFillType = 0;
    alias->pForcedLoc = 0;
    alias->pForcedFromAliasFilter = 0;
    alias->pExternalQuest = 0;
    alias->unk48 = -1;
    alias->unk50 = -1;
    alias->uiClosestToAlias = -1;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 8, 0, false);
    alias->pConditions = memory ? TESCondition_ctor(memory) : 0;
    return alias;
}
}   // namespace ns_BGSLocAlias_ctor

// @f4 0x14056a790  shared/tesforms/character/BGSLocAlias.cpp:60
namespace ns_BGSLocAlias_ctor_TESQuest_uint {
// External data declarations  // src: DECLS.txt
extern const unsigned char BGSBaseAlias_vftable[]; // BGSBaseAlias::`vftable'  src: PDB 1.10.155
extern const unsigned char BGSLocAlias_vftable[]; // BGSLocAlias::`vftable'   src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;          // MemoryManager fence      src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];       // MemoryManager instance   src: PDB 1.10.155

// Forward declarations
struct TESQuest;


// Callee declarations
extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_init); // BSFixedString::BSFixedString  src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void* a_buffer, unsigned int* a_fence);                 // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern "C" void* MemoryManager_Allocate(void* a_mgr, size_t a_size, unsigned int a_align, bool a_alignReq); // MemoryManager::Allocate  src: PDB 1.10.155
extern "C" TESCondition* TESCondition_ctor(TESCondition* a_cond);                         // TESCondition::TESCondition  src: PDB 1.10.155

// BGSBaseAlias  // src: PDB 1.10.155
struct BGSBaseAlias {
    const void* vftable;      // +0x00
    BSFixedString AliasName;  // +0x08
    TESQuest* pOwningQuest;   // +0x10
    uint32_t uiAliasID;       // +0x18
    uint32_t uiFlags;         // +0x1C
    uint16_t eFillType;       // +0x20
    uint16_t pad22;           // +0x22
    uint32_t pad24;           // +0x24
};

// BGSLocAlias  // src: PDB 1.10.155
struct BGSLocAlias : BGSBaseAlias {
    BGSLocation* pForcedLoc;            // +0x28
    BGSKeyword* pForcedFromAliasFilter; // +0x30
    TESQuest* pExternalQuest;           // +0x38
    TESCondition* pConditions;          // +0x40
    uint32_t uiForcedFromAlias;         // +0x48
    uint32_t uiForcedFromEvent;         // +0x4C
    uint32_t uiForcedEventData;         // +0x50
    uint32_t uiExternalAlias;           // +0x54
    uint32_t uiClosestToAlias;          // +0x58
    uint32_t pad5C;                     // +0x5C

    BGSLocAlias(TESQuest* apQuest, uint32_t aiID);
};

// BGSLocAlias::BGSLocAlias  // src: PDB 1.10.155
BGSLocAlias::BGSLocAlias(TESQuest* apQuest, uint32_t aiID)
{
    this->vftable = BGSBaseAlias_vftable;
    BSFixedString_ctor_char(&this->AliasName, nullptr);
    this->pOwningQuest = apQuest;
    this->uiAliasID = aiID;
    this->uiForcedFromAlias = 0xFFFFFFFF;
    this->uiForcedFromEvent = 0xFFFFFFFF;
    this->uiForcedEventData = 0xFFFFFFFF;
    this->uiExternalAlias = 0xFFFFFFFF;
    this->uiClosestToAlias = 0xFFFFFFFF;
    this->vftable = BGSLocAlias_vftable;
    this->uiFlags = 0;
    this->eFillType = 0;
    this->pForcedLoc = nullptr;
    this->pForcedFromAliasFilter = nullptr;
    this->pExternalQuest = nullptr;

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 8, 0, false);
    if (mem != nullptr) {
        this->pConditions = TESCondition_ctor((TESCondition*)mem);
    } else {
        this->pConditions = nullptr;
    }
}
}   // namespace ns_BGSLocAlias_ctor_TESQuest_uint

// @f4 0x14056a870  shared/tesforms/character/BGSLocAlias.cpp:74
namespace ns_BGSLocAlias_ctor_BSFixedString {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source);

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_2(this, &other); }

    void* pData;
};

class TESQuest;

// The base of a quest's aliases.  src: RTTI
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t id, const BSFixedString& name)
        : aliasName(name), owningQuest(quest), aliasID(id), flags(0), fillType(0)
    {
    }

    virtual void Unknown0();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// The conditions an alias is filled by; an 8-byte object built on raw memory by TESCondition_ctor.
struct AliasConditions;
AliasConditions* TESCondition_ctor(AliasConditions* memory);

// A quest alias that stands for a location.  src: RTTI
class BGSLocation;
class BGSKeyword;
class BGSLocAlias : public BGSBaseAlias {
public:
    BGSLocAlias(TESQuest* quest, uint32_t id, const BSFixedString& name);

    virtual void Unknown0();

    BGSLocation* pForcedLoc;
    BGSKeyword* pForcedFromAliasFilter;
    TESQuest* pExternalQuest;
    AliasConditions* pConditions;
    int64_t unk48;
    int64_t unk50;
    int32_t uiClosestToAlias;
};

// src: RTTI (the two vtables this constructor installs)
BGSLocAlias::BGSLocAlias(TESQuest* apQuest, uint32_t aiID, const BSFixedString& aName)
    : BGSBaseAlias(apQuest, aiID, aName), pForcedLoc(0), pForcedFromAliasFilter(0), pExternalQuest(0), unk48(-1), unk50(-1), uiClosestToAlias(-1)
{
    void* memory = MemoryManager_Allocate(GetMemoryManager(), 8, 0, false);
    pConditions = memory ? TESCondition_ctor(static_cast<AliasConditions*>(memory)) : 0;
}
}   // namespace ns_BGSLocAlias_ctor_BSFixedString

// @f4 0x14056aa90  shared/tesforms/character/BGSLocAlias.cpp:115
namespace ns_BGSLocAlias_Load {
// Loads one quest alias from the plugin file, from its ALST chunk up to ALED:
// fill type, flags, forced and linked references, and the editor name.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t m_actualChunkSize;          // +0x2b8
};

struct WorldCellSecondaryMapTag;

template <class Key, class Value, class Tag>
struct BSTScatterTable
{
    void Grow();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    void*    chainEnd;
    uint64_t unk18;
    void*    entries;            // +0x20
};

typedef BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag> AliasRefTable;


class BGSLocAlias
{
public:
    bool BGSLocAlias_Load(TESFile* file);

    void*            vtable;
    uint64_t         AliasName;           // +0x08
    uint64_t         pOwningQuest;
    uint32_t         uiAliasID;
    uint32_t         uiFlags;          // +0x1c
    uint16_t         fillType;       // +0x20
    uint16_t         unk22;
    uint32_t         unk24;
    uint64_t         pForcedLoc;     // +0x28
    uint64_t         pForcedFromAliasFilter;      // +0x30
    uint64_t         pExternalQuest;        // +0x38
    TESCondition* pConditions;     // +0x40
    uint32_t         uiForcedFromAlias;      // +0x48
    uint32_t         uiForcedFromEvent;       // +0x4c
    uint32_t         uiForcedEventData;      // +0x50
    uint32_t         uiExternalAlias;    // +0x54
    uint32_t         uiClosestToAlias;      // +0x58
};

int32_t  TESFile_GetTESChunk(TESFile* file);
bool     TESFile_NextChunk(TESFile* file);
bool     TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void     TESCondition_Load(TESCondition* conditions, TESFile* file);
void*    BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_GetEventIndex(void* quests, uint32_t id);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* quests, uint32_t id, uint32_t link);
void     BSFixedString_operator_shl(uint64_t* name, const char* text);
void     BSCRC32_GenerateCRC_uint64(uint32_t* result, void* key, uint32_t seed);
bool     BSTScatterTableKernel_SetAt_BGSBaseAlias_NoOpPreviousValueFunctor(AliasRefTable* table, void* entries, uint32_t hash, void** key, uint32_t* value, uint32_t* added);
extern AliasRefTable BGSBaseAlias_AllForceIntoMap_at_8;

inline uint32_t AliasHash(void* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

bool BGSLocAlias::BGSLocAlias_Load(TESFile* file)
{
    if (!file || TESFile_GetTESChunk(file) != ALLS_ID)
        return false;
    if (!TESFile_NextChunk(file))
        return false;
    uint32_t value;
    fillType = 0;
    int32_t chunkid = TESFile_GetTESChunk(file);
    while (chunkid != 0x44454c41) {
        switch (chunkid) {
        case 0x41464c41:
            TESFile_GetChunkData_uint(file, &uiForcedFromAlias, 4);
            fillType = 2;
            break;
        case 0x41454c41:
            TESFile_GetChunkData_uint(file, &uiExternalAlias, 4);
            break;
        case 0x41445443:
            TESCondition_Load(pConditions, file);
            break;
        case 0x43434c41:
            TESFile_GetChunkData_uint(file, &uiClosestToAlias, 4);
            break;
        case 0x44464c41:
            {
                TESFile_GetChunkData_uint(file, &uiForcedEventData, 4);
                uint32_t id = uiForcedFromEvent;
                if (id != 0xffffffff)
                    uiForcedEventData = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), id, uiForcedEventData);
                else
                    uiForcedEventData = 0xffffffff;
            }
            break;
        case 0x44494c41:
            {
                char ptemp[0x104];
                TESFile_GetChunkData_uint(file, ptemp, 0x104);
                BSFixedString_operator_shl(&AliasName, ptemp);
            }
            break;
        case 0x45464c41:
            TESFile_GetChunkData_uint(file, &uiForcedFromEvent, 4);
            fillType = 3;
            uiForcedFromEvent = BGSStoryEventManager_GetEventIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), uiForcedFromEvent);
            break;
        case 0x49464c41:
            {
                uint32_t uiforceinto = 0xffffffff;
                TESFile_GetChunkData_uint(file, &uiforceinto, 4);
                if (uiforceinto != 0xffffffff) {
                    void* key = this;
                    uint32_t hash = AliasHash(key);
                    while (!BSTScatterTableKernel_SetAt_BGSBaseAlias_NoOpPreviousValueFunctor(&BGSBaseAlias_AllForceIntoMap_at_8, BGSBaseAlias_AllForceIntoMap_at_8.entries, hash, &key, &uiforceinto, &value))
                        BGSBaseAlias_AllForceIntoMap_at_8.Grow();
                }
            }
            break;
        case 0x4c464c41:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                pForcedLoc = value;
                fillType = 1;
            }
            break;
        case 0x4d414e42:
            uiFlags |= 1;
            break;
        case 0x4d414e46:
            if (file->m_actualChunkSize == 4) {
                TESFile_GetChunkData_uint(file, &uiFlags, 4);
            } else {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                uiFlags = (uint16_t)value;
            }
            break;
        case 0x4d414e4b:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                pForcedFromAliasFilter = value;
            }
            break;
        case 0x4d414e4f:
            uiFlags |= 2;
            break;
        case 0x51454c41:
            {
                value = 0;
                TESFile_GetChunkData_uint(file, &value, 4);
                pExternalQuest = value;
                fillType = 4;
            }
            break;
        }
        if (!TESFile_NextChunk(file))
            return false;
        chunkid = TESFile_GetTESChunk(file);
    }
    if (fillType == 0 && !pConditions->pHead)
        fillType = 1;
    return true;
}
}   // namespace ns_BGSLocAlias_Load

// @f4 0x14056aec0  shared/tesforms/character/BGSLocAlias.cpp:273
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BGSLocAlias;

struct BGSLocAlias
{
    void InitItem(void* apOwner);
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
    uint8_t pad3c[0x4];
    TESCondition* pConditions; // +0x40
};

extern unsigned char TESForm_RTTI_Type_Descriptor[];
extern unsigned char BGSKeyword_RTTI_Type_Descriptor[];
extern unsigned char BGSLocation_RTTI_Type_Descriptor[];
extern unsigned char TESQuest_RTTI_Type_Descriptor[];
void* TESForm_GetFormByNumericID(int);
void* TESForm_GetFile(void*, int);
void* TESForm_AddCompileIndex(void*, void*);
void* TESCondition_InitItem(void*, void*);
void* RTDynamicCast(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x14056aec0
void BGSLocAlias::InitItem(void* apOwner)
{
    int tmp;
    TESCondition_InitItem(this->pConditions, apOwner);
    tmp = this->m28;
    if (this->m28 != 0 && apOwner != 0)
    {
        void* result2 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result2);
        void* result4 = TESForm_GetFormByNumericID(tmp);
        void* result5 = RTDynamicCast(result4, 0, TESForm_RTTI_Type_Descriptor, BGSLocation_RTTI_Type_Descriptor, 0);
        (*(void**)&this->m28) = result5;
    }
    tmp = this->m30;
    if (this->m30 != 0 && apOwner != 0)
    {
        void* result6 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result6);
        void* result8 = TESForm_GetFormByNumericID(tmp);
        void* result9 = RTDynamicCast(result8, 0, TESForm_RTTI_Type_Descriptor, BGSKeyword_RTTI_Type_Descriptor, 0);
        (*(void**)&this->m30) = result9;
    }
    tmp = this->m38;
    if (this->m38 != 0 && apOwner != 0)
    {
        void* result10 = TESForm_GetFile(apOwner, -1);
        TESForm_AddCompileIndex(&tmp, result10);
        void* result12 = TESForm_GetFormByNumericID(tmp);
        void* result13 = RTDynamicCast(result12, 0, TESForm_RTTI_Type_Descriptor, TESQuest_RTTI_Type_Descriptor, 0);
        (*(void**)&this->m38) = result13;
    }
}

// @f4 0x14056aff0  shared/tesforms/character/BGSLocAlias.cpp:354
namespace ns_BGSLocAlias_UpdateFromExternalAlias {
extern "C" void* TESQuest_GetAliasedLoc(void* self, uint32_t a);
extern "C" void TESQuest_ForceLocIntoAlias(void* self, uint32_t a, void* b);
extern "C" void TESQuest_ClearLocAlias(void* self, void* b);

class TESQuest;
struct BGSLocAlias {
    void** vtbl;
    uint8_t unk08[8];
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint8_t unk1c[0x38];
    uint32_t uiExternalAlias;
};

struct Sub {
    uint8_t unk00[0xf4];
    uint8_t unk_f4;
};

extern "C" void BGSLocAlias_UpdateFromExternalAlias(BGSLocAlias* self)
{
    void* p = self->pOwningQuest;
    if (p == nullptr) {
        return;
    }
    if ((static_cast<Sub*>(p)->unk_f4 & 1) == 0) {
        return;
    }
    void* ptargetquest = reinterpret_cast<void*(*)(void*)>(self->vtbl[4])(self);
    if (ptargetquest == nullptr) {
        return;
    }
    void* rdi = nullptr;
    if ((static_cast<Sub*>(ptargetquest)->unk_f4 & 1) != 0) {
        rdi = TESQuest_GetAliasedLoc(ptargetquest, self->uiExternalAlias);
    }
    void* pcurrloc = TESQuest_GetAliasedLoc(self->pOwningQuest, self->uiAliasID);
    if (pcurrloc == rdi) {
        return;
    }
    if (rdi != nullptr) {
        TESQuest_ForceLocIntoAlias(self->pOwningQuest, self->uiAliasID, rdi);
        return;
    }
    if (pcurrloc != nullptr) {
        TESQuest_ClearLocAlias(self->pOwningQuest, self);
    }
}
}   // namespace ns_BGSLocAlias_UpdateFromExternalAlias

// @f4 0x14056b090  shared/tesforms/character/BGSLocAlias.cpp:342
// src: PDB 1.10.155 name BGSLocAlias::GetLinkedAlias.
extern void *TESQuest_GetAlias_uint(void *owner, uint32_t identifier);
// src: RTTI for BGSLocAlias, reasoned resolution through the alias owner.
void *BGSLocAlias_GetLinkedAlias(void *alias) {
  TESQuest *ptargetquest = ((BGSBaseAlias *)alias)->QExternalQuest();
  if (ptargetquest)
    return TESQuest_GetAlias_uint(ptargetquest,
                         *reinterpret_cast<const uint32_t *>(
                             static_cast<const uint8_t *>(alias) + 0x54));
  return 0;
}

// @f4 0x14056b0d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSLocAlias_lambda_a5f71077_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSLocAlias_lambda_a5f71077_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSLocAlias_lambda_a5f71077_operator_call

// @f4 0x14056b160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocAlias_lambda_4129046f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSLocAlias_lambda_4129046f_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLocAlias_lambda_4129046f_operator_call

// @f4 0x14056b180  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSLocAlias_lambda_4129046f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSLocAlias_lambda_4129046f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSLocAlias_lambda_4129046f_helper_func_cdecl

// @f4 0x14056b1b0  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSBaseAlias_BGSLocAlias: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSBaseAlias_BGSLocAlias(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x14056b1d0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSBaseAlias_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSBaseAlias_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSBaseAlias_BSIntToType

// @f4 0x14056b1f0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, unsigned int, const BGSBaseAlias* const&, BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14056b2c0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSBaseAlias* const&, BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14056b390  bscore/bstarrayalg.h:197
namespace ns_Find_BGSBaseAlias {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSBaseAlias(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BGSBaseAlias*,BGSBaseAlias*>& arFunctor) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSBaseAlias

// @f4 0x14056b3e0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSBaseAlias* const&, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*&) const;

// @f4 0x14056b450  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BGSBaseAlias {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    bool Remove(void* const& item, const ArrayEqualFunctor<BGSBaseAlias*,BGSBaseAlias*>& arFunctor);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: reasoned name (BSTArray remove of the first element equal to item)
bool BSTPointerArray::Remove(void* const& arValue, const ArrayEqualFunctor<BGSBaseAlias*,BGSBaseAlias*>& arFunctor)
{
    uint32_t index = 0xffffffff;
    for (int i = 0; (uint32_t)i < base.size && index == 0xffffffff; ++i) {
        if (((void**)allocator.data)[i] == arValue)
            index = i;
    }
    if (index != 0xffffffff) {
        if (base.size == 1) {
            if (allocator.data)
                base.size = 0;
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, 8);
            --base.size;
        }
    }
    return index != 0xffffffff;
}
}   // namespace ns_RemoveFirstEqual_BGSBaseAlias

// @f4 0x14056b4f0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias

// @f4 0x14056b590  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, unsigned int, const BGSBaseAlias* const&, const unsigned int&, BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14056b700  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::SetAtImpl(const BGSBaseAlias* const&, const unsigned int&, BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x14056b810  shared/tesforms/character/BGSBaseAlias.h:59
namespace ns_BGSBaseAlias_ctor_BSFixedString {
// Constructor of a small alias record: vtable pointer, a BSFixedString name, an owner pointer, an id and two zeroed fields.
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

extern char BGSBaseAlias_vftable;

class BGSBaseAlias {
public:
    BGSBaseAlias(void* owner_, int id_, const BSFixedString& name_);

    void* vtable;         // +0x00
    BSFixedString AliasName;   // +0x08
    void* pOwningQuest;          // +0x10
    int uiAliasID;               // +0x18
    int uiFlags;            // +0x1C
    uint16_t eFillType;       // +0x20
};

BGSBaseAlias::BGSBaseAlias(void* apQuest, int aiID, const BSFixedString& aName)
    : vtable(&BGSBaseAlias_vftable), AliasName(aName), pOwningQuest(apQuest), uiAliasID(aiID), uiFlags(0), eFillType(0)
{
}
}   // namespace ns_BGSBaseAlias_ctor_BSFixedString

// @f4 0x14056b870  shared/tesforms/character/BGSBaseAlias.h:45
namespace ns_BGSBaseAlias_ctor_BGSLocAlias {
uint64_t BSFixedString_ctor_char(uint64_t, uint32_t);

extern unsigned char BGSBaseAlias_vftable[];

uint64_t BGSBaseAlias_ctor_BGSLocAlias(BGSBaseAlias* self)
{
    *reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(self)) = reinterpret_cast<uintptr_t>(BGSBaseAlias_vftable);
    BSFixedString_ctor_char((reinterpret_cast<uint64_t>(self) + 8), 0);
    self->uiAliasID = 0xffffffffu;
    self->pOwningQuest = 0;
    self->uiFlags = 0;
    self->eFillType = static_cast<uint16_t>(0);
    return reinterpret_cast<uint64_t>(self);
}
}   // namespace ns_BGSBaseAlias_ctor_BGSLocAlias

// @f4 0x14056b8b0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_dtor {
struct BGSBaseAlias;  // BGSBaseAlias
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>
struct BGSBaseAliasPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSBaseAliasPtrArray::BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_dtor

// @f4 0x14056b970
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_BGSBaseAlias_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_BGSBaseAlias_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x14056b9f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSBaseAlias_BSTScatterTableDefaultKVStorage {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(unsigned char* cbuffer, void* block, bool aligned);

class BGSBaseAlias;

struct BSTScatterTableEntry_BGSBaseAlias_ptr_unsigned_int
{
    const BGSBaseAlias* Key;   // 0x00
    unsigned int Value;        // 0x08
    BSTScatterTableEntry_BGSBaseAlias_ptr_unsigned_int* pNext;         // 0x10
};

// BSTScatterTableEntry<BGSBaseAlias const *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'  // src: PDB 1.10.155
BSTScatterTableEntry_BGSBaseAlias_ptr_unsigned_int* BSTScatterTableEntry_scalar_deleting_dtor_BGSBaseAlias_BSTScatterTableDefaultKVStorage(BSTScatterTableEntry_BGSBaseAlias_ptr_unsigned_int* entry, int flags)
{
    entry->pNext = nullptr;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entry, false);
    }
    return entry;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSBaseAlias_BSTScatterTableDefaultKVStorage

// @f4 0x14056ba40
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSBaseAlias_BSTArray(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}

// @f4 0x14056ba90
namespace ns_BGSBaseAlias_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14056ba90
// BGSBaseAlias::`scalar deleting destructor'

extern "C" {
    extern char BGSBaseAlias_vftable[];
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    void MemoryManager_UpdateInitState(char*, unsigned int*);
    void Deallocate(void*, bool);
    void BSFixedString_dtor(void*);
}


// src: PC_PDB_2019 0x14056ba90
void* BGSBaseAlias_scalar_deleting_dtor(BGSBaseAlias* p, unsigned int flags)
{
    char* base = (char*)p;
    *(void**)p = BGSBaseAlias_vftable;
    BSFixedString_dtor(base + 8);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
    return p;
}
}   // namespace ns_BGSBaseAlias_scalar_deleting_dtor

// @f4 0x14056bb00
namespace ns_BGSLocAlias_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void ReleaseMemory(void* allocation)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, allocation, false);
}

class BGSLocAlias;
void BGSLocAlias_dtor(BGSLocAlias* alias);

BGSLocAlias* BGSLocAlias_scalar_deleting_dtor(BGSLocAlias* alias, uint32_t flags)
{
    BGSLocAlias_dtor(alias);
    if (flags & 1)
        ReleaseMemory(alias);
    return alias;
}
}   // namespace ns_BGSLocAlias_scalar_deleting_dtor

// @f4 0x14056bb60  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x14056bbb0  bscore/BSTArray.inl:1188
template void BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x14056bbe0  shared/tesforms/character/BGSLocAlias.h:88
// BGSLocAlias_ClearExternalQuest: clears the pointer at +0x38.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t AliasName;  // 08
    uint64_t pOwningQuest;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t pForcedLoc;  // 28
    uint64_t pForcedFromAliasFilter;  // 30
    void*    pExternalQuest;  // 38

    void BGSLocAlias_ClearExternalQuest();
};

void Object::BGSLocAlias_ClearExternalQuest()
{
    pExternalQuest = 0;
}

// @f4 0x14056bbf0  bscore/BSTScatterTable.h:209
template void BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::ConstructEntry(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, const BGSBaseAlias* const&, const unsigned int&);

// @f4 0x14056bc10  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x14056bc80  shared/tesforms/character/BGSBaseAlias.h:202

// Array of alias pointers stored per key (size at +0x10).
struct AliasArray {
    BGSBaseAlias** pBuffer;
    uint64_t capacity;
    uint32_t iSize;
};

struct AliasMapEntry {
    BGSBaseAlias* key;
    AliasArray* value;
    AliasMapEntry* next;
};

extern AliasMapEntry* BGSBaseAlias_AllLinkedExternalMap_pTable;
extern uint32_t BGSBaseAlias_AllLinkedExternalMap_uiSize;
extern uint32_t BGSBaseAlias_AllLinkedExternalMap_uiFree;
extern AliasMapEntry* BGSBaseAlias_AllLinkedExternalMap_pTerminator;

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);
}
bool RemoveFirstEqual_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias(AliasArray& arr, BGSBaseAlias* const& value);
void* BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_scalar_deleting_dtor(AliasArray* arr, uint32_t flags);


// src: PC_PDB_2019 0x14056bc80
void BGSBaseAlias::DetachFromAlias(BGSBaseAlias* apAlias)
{
    if (!apAlias)
        return;
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, (uint64_t)apAlias, 0);
    AliasMapEntry* entry = 0;
    if (BGSBaseAlias_AllLinkedExternalMap_pTable) {
        entry = &BGSBaseAlias_AllLinkedExternalMap_pTable[hash & (BGSBaseAlias_AllLinkedExternalMap_uiSize - 1)];
    }
    if (!entry || !entry->next)
        return;
    AliasMapEntry* end = BGSBaseAlias_AllLinkedExternalMap_pTerminator;
    AliasMapEntry* found = 0;
    do {
        if (entry->key == apAlias) {
            found = entry;
            break;
        }
        entry = entry->next;
    } while (entry && entry != end);
    entry = found;
    if (!entry)
        return;
    AliasArray* plinks = entry->value;
    if (!plinks)
        return;
    {
        BGSBaseAlias* self = this;
        RemoveFirstEqual_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias(*plinks, self);
    }
    if (plinks->iSize != 0)
        return;
    {
    uint32_t hash2;
    BSCRC32::GenerateCRC(hash2, (uint64_t)apAlias, 0);
    if (BGSBaseAlias_AllLinkedExternalMap_pTable) {
        AliasMapEntry* head = &BGSBaseAlias_AllLinkedExternalMap_pTable[hash2 & (BGSBaseAlias_AllLinkedExternalMap_uiSize - 1)];
        if (head->next) {
            AliasMapEntry* prev = 0;
            AliasMapEntry* cur = head;
            do {
                if (cur->key == apAlias) {
                    AliasMapEntry* next = cur->next;
                    if (next == BGSBaseAlias_AllLinkedExternalMap_pTerminator) {
                        if (prev)
                            prev->next = BGSBaseAlias_AllLinkedExternalMap_pTerminator;
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(AliasMapEntry), next, sizeof(AliasMapEntry));
                        next->next = 0;
                    }
                    ++BGSBaseAlias_AllLinkedExternalMap_uiFree;
                    break;
                }
                prev = cur;
                cur = cur->next;
            } while (cur != BGSBaseAlias_AllLinkedExternalMap_pTerminator);
        }
    }
    }
    BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_scalar_deleting_dtor(plinks, 1);
}

// @f4 0x14056be00  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSBaseAlias* const&) const;

// @f4 0x14056be60  bscore/BSTScatterTable.h:1133
template bool BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableBase::GetAtImpl(const BGSBaseAlias* const&, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*&) const;

// @f4 0x14056bf00  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry* BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*);

// @f4 0x14056bf60  bscore/BSTScatterTable.h:1634
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);
template unsigned int BSTScatterTableDefaultHashPolicy<BGSBaseAlias const*>::Hash(const BGSBaseAlias* const&) const;

// @f4 0x14056c020  bscore/BSTArray.inl:1478
template void BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x14056c060  shared/tesforms/character/BGSLocAlias.h:87
namespace ns_BGSLocAlias_QExternalQuest {
class TESQuest;
struct BGSLocAlias {
    uint64_t unk00;
    uint64_t AliasName;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t pForcedLoc;
    uint64_t pForcedFromAliasFilter;
    TESQuest* pExternalQuest;
};

TESQuest* BGSLocAlias_QExternalQuest(const BGSLocAlias* self) {
    return self->pExternalQuest;
}
}   // namespace ns_BGSLocAlias_QExternalQuest

// @f4 0x14056c070  bscore/BSTScatterTable.h:1615
template const BGSBaseAlias* const& BSTScatterTableDefaultKVStorage<BGSBaseAlias const*, unsigned int>::QKey() const;

// @f4 0x14056c080  bscore/BSTScatterTable.h:1615
template const BGSBaseAlias* const& BSTScatterTableDefaultKVStorage<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x14056c090  bscore/BSTScatterTable.h:77
template const BGSBaseAlias* const& BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14056c0a0  bscore/BSTScatterTable.h:77
template const BGSBaseAlias* const& BSTScatterTableEntry<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x14056c0b0  shared/tesforms/character/BGSLocAlias.h:92
namespace ns_BGSLocAlias_QType {
class BSFixedString;
class BGSLocAlias;
extern const BSFixedString BGSLocAlias_Type;

// src: RTTI identifies BGSLocAlias at BGSLocAlias_QType_2. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSLocAlias_QType(const BGSLocAlias*)
{
    return BGSLocAlias_Type;
}
}   // namespace ns_BGSLocAlias_QType

// @f4 0x14056c0c0  bscore/BSTScatterTable.h:1616
template const unsigned int& BSTScatterTableDefaultKVStorage<BGSBaseAlias const*, unsigned int>::QValue() const;

// @f4 0x14056c0d0  bscore/BSTScatterTable.h:1616
template BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x14056c0e0  bscore/BSTScatterTable.h:78
template const unsigned int& BSTScatterTableEntry<BGSBaseAlias const*, unsigned int, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14056c0f0  bscore/BSTScatterTable.h:78
template BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x14056c100  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::Rehash();

// @f4 0x14056c210  bscore/BSTArray.inl:1040
template void BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x14056c270  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSBaseAlias const*, unsigned int>::MapBase::Remove(const BGSBaseAlias* const&);

// @f4 0x14056c2c0  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::MapBase::Remove(const BGSBaseAlias* const&);

// @f4 0x14056c310  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::Remove(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, unsigned int, const BGSBaseAlias* const&);

// @f4 0x14056c330  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::Remove(BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSBaseAlias* const&);

// @f4 0x14056c350  shared/tesforms/character/BGSBaseAlias.h:145
namespace ns_BGSBaseAlias_RemoveFromLinkedExternalMap {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern void MemoryManager_UpdateInitState(char *, unsigned *) throw();
extern void MemoryManager_Deallocate(void *, void *, bool) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct LinkedAliasArray {
  BSTArrayHeapAllocator a;
  BSTArrayBase b;
  ~LinkedAliasArray() throw() {
    if (a.data) {
      a.Deallocate();
      b.size = 0;
    }
    BSTArrayBase_dtor(&b);
    BSTArrayHeapAllocator_dtor(&a);
  }
  static void operator delete(void *p) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
  }
};

class BGSBaseAlias;

struct LinkedAliasMap {
  struct Entry {
    BGSBaseAlias *key;
    LinkedAliasArray *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(BGSBaseAlias *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  __forceinline bool GetAt(BGSBaseAlias *key, LinkedAliasArray *&value) {
    unsigned hash = Hash(key);
    Entry *result = 0;
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor && cursor->next) {
        do {
          if (cursor->key == key) {
            result = cursor;
            break;
          }
          cursor = cursor->next;
        } while (cursor && cursor != sentinel);
      }
    }
    bool found = result != 0;
    if (found)
      value = result->value;
    return found;
  }
  __forceinline void Erase(BGSBaseAlias *key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern LinkedAliasMap BGSBaseAlias_AllLinkedExternalMap_at_8;

class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void Load();
  virtual void InitItem();
  virtual void QType();
  virtual void QExternalQuest();
  virtual void ClearExternalQuest();
  virtual void UpdateFromExternalAlias();
  virtual BGSBaseAlias *GetLinkedAlias() throw();
  void DetachFromAlias(BGSBaseAlias *apAlias) throw();
  void RemoveFromLinkedExternalMap();
};

// src: PC_PDB_2019 0x14056c350
void BGSBaseAlias::RemoveFromLinkedExternalMap() {
  DetachFromAlias(GetLinkedAlias());
  LinkedAliasArray *pArray;
  if (BGSBaseAlias_AllLinkedExternalMap_at_8.GetAt(this, pArray) && pArray) {
    BGSBaseAlias_AllLinkedExternalMap_at_8.Erase(this);
    delete pArray;
  }
}
}   // namespace ns_BGSBaseAlias_RemoveFromLinkedExternalMap

// @f4 0x14056c4f0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::RemoveImpl(const BGSBaseAlias* const&);

// @f4 0x14056c540  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableBase::RemoveImpl(const BGSBaseAlias* const&);

// @f4 0x14056c5a0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::SetAt(BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry*);

// @f4 0x14056c6f0  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSBaseAlias_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSBaseAlias_uint(HashMap* map);
template bool BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::SetAtImpl(const BGSBaseAlias* const&, const unsigned int&);

// @f4 0x1429d3cc0  shared/tesforms/character/BGSLocAlias.cpp:29
namespace ns_init_BGSLocAlias_Type {
extern unsigned char BGSLocAlias_Type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BGSLocAlias_Type();

void init_BGSLocAlias_Type()
{
    BSFixedString_ctor_char(BGSLocAlias_Type, "Loc");
    atexit_atonexit(atexit_BGSLocAlias_Type);
}
}   // namespace ns_init_BGSLocAlias_Type

// @f4 0x142b6d460
namespace ns_atexit_BGSLocAlias_Type {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSLocAlias::Type'

extern char BGSLocAlias_Type;
void BSFixedString_dtor(void *object);

void atexit_BGSLocAlias_Type() { BSFixedString_dtor(&BGSLocAlias_Type); }
}   // namespace ns_atexit_BGSLocAlias_Type
