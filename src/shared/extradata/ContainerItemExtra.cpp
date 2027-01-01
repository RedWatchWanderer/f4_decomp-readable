// Functions of shared/extradata/ContainerItemExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"
#include "CHUNK_ID.h"
#include "ENUM_FORM_ID.h"
#include "types/ContainerItemExtra.h"

// @f4 0x14007e920  shared/extradata/ContainerItemExtra.cpp:38
struct SE920 { uint64_t pOwnerForm, z8; float fHealthMult; };

SE920* ContainerItemExtra_ctor(SE920* s)
{
    s->pOwnerForm = 0;
    s->z8 = 0;
    s->fHealthMult = 1.0f;
    return s;
}

// @f4 0x14007e940  shared/extradata/ContainerItemExtra.cpp:43
// Does nothing (an empty override or callback).
void ContainerItemExtra_dtor()
{
}

// @f4 0x14007e950  shared/extradata/ContainerItemExtra.cpp:85
extern "C" uint32_t TESFile_GetTESChunk(void*);
extern "C" void TESFile_GetChunkData_uint(void*, void*, uint32_t);
struct Parsed { uint32_t a; uint32_t b; float c; };
struct Out { uint64_t pOwnerForm; uint32_t b; char pad[4]; float fHealthMult; };
bool ContainerItemExtra_Load(Out* out, void* apFile)
{
    if (!apFile || TESFile_GetTESChunk(apFile) != COED_ID)
        return false;
    Parsed p;
    TESFile_GetChunkData_uint(apFile, &p, 12);
    out->pOwnerForm = p.a;
    out->b = p.b;
    out->fHealthMult = p.c;
    return true;
}

// @f4 0x14007e9c0  shared/extradata/ContainerItemExtra.cpp:112
class TESFile;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x1a - 0x8];
    uint8_t cFormType;           // 0x1a
};

class TESGlobal : public TESForm
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);

struct FormPair
{
    union
    {
        uint32_t firstId;
        TESForm* first;
    };
    union
    {
        uint32_t secondId;
        TESGlobal* second;
    };

    void ContainerItemExtra_InitItem(TESForm* owner);
};

void FormPair::ContainerItemExtra_InitItem(TESForm* owner)
{
    if (first)
    {
        uint32_t id = firstId;
        TESForm::AddCompileIndex(id, owner->GetFile(-1));
        first = TESForm_GetFormByNumericID(id);
        if (first)
        {
            if (first->cFormType == 0x2d && second)
            {
                id = secondId;
                TESForm::AddCompileIndex(id, owner->GetFile(-1));
                second = dynamic_cast<TESGlobal*>(TESForm_GetFormByNumericID(id));
            }
            return;
        }
    }
    second = 0;
}

// @f4 0x14007eac0  shared/extradata/ContainerItemExtra.cpp:174
struct SEAC0 { void* pOwnerForm; void* b; float fHealthMult; };

void ContainerItemExtra_Copy(SEAC0* dst, SEAC0* apCopy)
{
    if (!apCopy) return;
    dst->pOwnerForm = apCopy->pOwnerForm;
    dst->b = apCopy->b;
    dst->fHealthMult = apCopy->fHealthMult;
}

// @f4 0x14007eb30  shared/extradata/ContainerItemExtra.cpp:210
void* ContainerItemExtra_GetOwnerForm(ContainerItemExtra* slot)
{
    return slot->pOwnerForm;
}

// @f4 0x14007eb40  shared/extradata/ContainerItemExtra.cpp:217
namespace ns_ContainerItemExtra_GetOwnerNPC {
class TESFileArray;
struct TESNPC {
    void* unk00;
    TESFileArray* SourceFiles;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct ContainerItemExtra {
    TESNPC* pOwnerForm;
    void* pOwnerGlobal;
    float fHealthMult;
    TESNPC* GetOwnerNPC();
};
struct ObjInt {
    TESNPC* unk00;
    int value08;
};
TESNPC* ContainerItemExtra::GetOwnerNPC()
{
    TESNPC* p = pOwnerForm;
    if (p && p->cFormType == NPC__ID)
        return p;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerNPC

// @f4 0x14007eb60  shared/extradata/ContainerItemExtra.cpp:227
namespace ns_ContainerItemExtra_SetOwnerNPC {
class TESNPC;
struct TESForm {
    void* unk00; void* SourceFiles; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short sInGameFormFlags; unsigned char cFormType;
};
    struct ContainerItemExtra { TESForm* pOwnerForm; void* unk08; float fHealthMult;
    void SetOwnerNPC(TESNPC* value);
};
void ContainerItemExtra::SetOwnerNPC(TESNPC* apNPC)
{
    TESForm* old = pOwnerForm;
    if (old) {
        if (old->cFormType == 0x2d)
            pOwnerForm = (TESForm*)apNPC;
        else {
            unk08 = nullptr;
            pOwnerForm = (TESForm*)apNPC;
        }
    } else {
        pOwnerForm = (TESForm*)apNPC;
    }
}
}   // namespace ns_ContainerItemExtra_SetOwnerNPC

// @f4 0x14007eb90  shared/extradata/ContainerItemExtra.cpp:237
namespace ns_ContainerItemExtra_GetOwnerGlobal {
class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* SourceFiles;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct ContainerItemExtra {
    TESForm* pOwnerForm;
    void* pOwnerGlobal;
    float fHealthMult;
    void* GetOwnerGlobal();
};
struct ObjInt {
    TESForm* unk00;
    int value08;
};
void* ContainerItemExtra::GetOwnerGlobal()
{
    if (pOwnerForm && pOwnerForm->cFormType == 0x2d)
        return pOwnerGlobal;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerGlobal

// @f4 0x14007ebb0  shared/extradata/ContainerItemExtra.cpp:247
namespace ns_ContainerItemExtra_SetOwnerGlobal {
class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* SourceFiles;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct ContainerItemExtra {
    TESForm* pOwnerForm;
    void* pOwnerGlobal;
    float fHealthMult;
    void SetOwnerGlobal(TESGlobal* value);
};
struct ObjInt {
    TESForm* unk00;
    int value08;
};
void ContainerItemExtra::SetOwnerGlobal(TESGlobal* apGlobal)
{
    if (pOwnerForm && pOwnerForm->cFormType == 0x2d)
        pOwnerGlobal = apGlobal;
}
}   // namespace ns_ContainerItemExtra_SetOwnerGlobal

// @f4 0x14007ebd0  shared/extradata/ContainerItemExtra.cpp:255
namespace ns_ContainerItemExtra_GetOwnerFaction {
class TESFileArray;
struct TESFaction {
    void* unk00;
    TESFileArray* SourceFiles;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct ContainerItemExtra {
    TESFaction* pOwnerForm;
    void* pOwnerGlobal;
    float fHealthMult;
    TESFaction* GetOwnerFaction();
};
struct ObjInt {
    TESFaction* unk00;
    int value08;
};
TESFaction* ContainerItemExtra::GetOwnerFaction()
{
    TESFaction* p = pOwnerForm;
    if (p && p->cFormType == FACT_ID)
        return p;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerFaction

// @f4 0x14007ebf0  shared/extradata/ContainerItemExtra.cpp:265
namespace ns_ContainerItemExtra_SetOwnerFaction {
class TESFaction;
struct TESForm {
    void* unk00; void* SourceFiles; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short sInGameFormFlags; unsigned char cFormType;
};
    struct ContainerItemExtra { TESForm* pOwnerForm; void* unk08; float fHealthMult;
    void SetOwnerFaction(TESFaction* value);
};
void ContainerItemExtra::SetOwnerFaction(TESFaction* apFaction)
{
    TESForm* old = pOwnerForm;
    if (old) {
        if (old->cFormType == 0xe)
            pOwnerForm = (TESForm*)apFaction;
        else {
            unk08 = nullptr;
            pOwnerForm = (TESForm*)apFaction;
        }
    } else {
        pOwnerForm = (TESForm*)apFaction;
    }
}
}   // namespace ns_ContainerItemExtra_SetOwnerFaction

// @f4 0x14007ec20  shared/extradata/ContainerItemExtra.cpp:275
namespace ns_ContainerItemExtra_GetOwnerFactionRank {
class TESFileArray;
struct TESForm
{
    const void* vtable;
    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct ContainerItemExtra
{
    const TESForm* pOwnerForm;
    int32_t iOwnerRank;
    int32_t GetOwnerFactionRank() const;
};

int32_t ContainerItemExtra::GetOwnerFactionRank() const
{
    if (pOwnerForm && pOwnerForm->cFormType == 0x0e)
        return iOwnerRank;
    return -1;
}
}   // namespace ns_ContainerItemExtra_GetOwnerFactionRank

// @f4 0x14007ec40  shared/extradata/ContainerItemExtra.cpp:285
namespace ns_ContainerItemExtra_SetOwnerFactionRank {
class TESFileArray;
struct TESForm {
    void* unk00;
    TESFileArray* SourceFiles;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};
struct Obj {
    TESForm* unk00;
    void* unk08;
    float unk10;
};
struct ContainerItemExtra {
    TESForm* pOwnerForm;
    int iOwnerRank;
    void SetOwnerFactionRank(int value);
};
void ContainerItemExtra::SetOwnerFactionRank(int aiRank)
{
    if (pOwnerForm && pOwnerForm->cFormType == 0xe)
        iOwnerRank = aiRank;
}
}   // namespace ns_ContainerItemExtra_SetOwnerFactionRank

// @f4 0x14007ec60  shared/extradata/ContainerItemExtra.cpp:292
int TESHealthForm_GetFormHealth(void* object, void* filter);

// True when the object is non-null and TESHealthForm_GetFormHealth reports a non-zero count for it.
bool ContainerItemExtra_CanFormHaveHealthData(void* apForm)
{
    return apForm && TESHealthForm_GetFormHealth(apForm, 0) != 0;
}

// @f4 0x14007ee10  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ContainerItemExtra_lambda_4f3eb622_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14007ee20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ContainerItemExtra_lambda_4f3eb622_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ContainerItemExtra_lambda_4f3eb622_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ContainerItemExtra_lambda_4f3eb622_operator_call

// @f4 0x14007eeb0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ContainerItemExtra_lambda_67506569_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14007eed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ContainerItemExtra_lambda_67506569_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ContainerItemExtra_lambda_67506569_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ContainerItemExtra_lambda_67506569_helper_func_cdecl

// @f4 0x14007ef00  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra {
extern "C" void ExtraDataList_dtor(void*);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { volatile long refs; };
struct BSTSmartPointer_ExtraDataList { void* pPtr; };
void BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra(BSTSmartPointer_ExtraDataList* self)
{
    void* p = self->pPtr;
    if (p && _InterlockedDecrement(&((RC*)p)->refs) == 0) {
        ExtraDataList_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
}
}   // namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra

// @f4 0x14007ef90
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDataList_dtor(void* object);

void* ExtraDataList_scalar_deleting_dtor(void* object, unsigned int flags)
{
    ExtraDataList_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}

// @f4 0x14007f020  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_ContainerItemExtra {
class MemoryManager;

struct ExtraDataList {
    volatile long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void ExtraDataList_dtor(ExtraDataList* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ExtraDataList* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        ExtraDataList_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_ContainerItemExtra

// @f4 0x1429a5e30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
void init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra

// @f4 0x142b54310
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra()
{
}
