// Functions of shared/extradata/ContainerItemExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x14007e920
namespace ns_ContainerItemExtra_ctor {
struct SE920 { uint64_t z0, z8; float f10; };

SE920* ContainerItemExtra_ctor(SE920* s)
{
    s->z0 = 0;
    s->z8 = 0;
    s->f10 = 1.0f;
    return s;
}
}   // namespace ns_ContainerItemExtra_ctor

// @f4 0x14007e940
namespace ns_ContainerItemExtra_dtor {
// Does nothing (an empty override or callback).
void ContainerItemExtra_dtor()
{
}
}   // namespace ns_ContainerItemExtra_dtor

// @f4 0x14007e950
namespace ns_ContainerItemExtra_Load {
extern "C" uint32_t TESFile_GetTESChunk(void*);
extern "C" void TESFile_GetChunkData_uint(void*, void*, uint32_t);
struct Parsed { uint32_t a; uint32_t b; float c; };
struct Out { uint64_t a; uint32_t b; char pad[4]; float c; };
bool ContainerItemExtra_Load(Out* out, void* src)
{
    if (!src || TESFile_GetTESChunk(src) != 0x44454f43)
        return false;
    Parsed p;
    TESFile_GetChunkData_uint(src, &p, 12);
    out->a = p.a;
    out->b = p.b;
    out->c = p.c;
    return true;
}
}   // namespace ns_ContainerItemExtra_Load

// @f4 0x14007e9c0
namespace ns_ContainerItemExtra_InitItem {
class TESFile;
class TESGlobal;

class TESForm
{
public:
    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formId, TESFile* file);

    virtual ~TESForm();
    char pad08[0x1a - 0x8];
    uint8_t formType;           // 0x1a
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
            if (first->formType == 0x2d && second)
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
}   // namespace ns_ContainerItemExtra_InitItem

// @f4 0x14007eac0
namespace ns_ContainerItemExtra_Copy {
struct SEAC0 { void* a; void* b; float c; };

void ContainerItemExtra_Copy(SEAC0* dst, SEAC0* src)
{
    if (!src) return;
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
}
}   // namespace ns_ContainerItemExtra_Copy

// @f4 0x14007eb30
namespace ns_ContainerItemExtra_GetOwnerForm {
void* ContainerItemExtra_GetOwnerForm(void** slot)
{
    return *slot;
}
}   // namespace ns_ContainerItemExtra_GetOwnerForm

// @f4 0x14007eb40
namespace ns_ContainerItemExtra_GetOwnerNPC {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
Sub* ContainerItemExtra_GetOwnerNPC(Obj* self)
{
    Sub* p = self->unk00;
    if (p && p->type == 0x2d)
        return p;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerNPC

// @f4 0x14007eb60
namespace ns_ContainerItemExtra_SetOwnerNPC {
struct Sub {
    void* unk00; void* unk08; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short unk18; unsigned char type;
};
struct Obj { Sub* unk00; void* unk08; float unk10; };
void ContainerItemExtra_SetOwnerNPC(Obj* self, void* value)
{
    Sub* old = self->unk00;
    if (old) {
        if (old->type == 0x2d)
            self->unk00 = (Sub*)value;
        else {
            self->unk08 = nullptr;
            self->unk00 = (Sub*)value;
        }
    } else {
        self->unk00 = (Sub*)value;
    }
}
}   // namespace ns_ContainerItemExtra_SetOwnerNPC

// @f4 0x14007eb90
namespace ns_ContainerItemExtra_GetOwnerGlobal {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void* ContainerItemExtra_GetOwnerGlobal(Obj* self)
{
    if (self->unk00 && self->unk00->type == 0x2d)
        return self->unk08;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerGlobal

// @f4 0x14007ebb0
namespace ns_ContainerItemExtra_SetOwnerGlobal {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void ContainerItemExtra_SetOwnerGlobal(Obj* self, void* value)
{
    if (self->unk00 && self->unk00->type == 0x2d)
        self->unk08 = value;
}
}   // namespace ns_ContainerItemExtra_SetOwnerGlobal

// @f4 0x14007ebd0
namespace ns_ContainerItemExtra_GetOwnerFaction {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
Sub* ContainerItemExtra_GetOwnerFaction(Obj* self)
{
    Sub* p = self->unk00;
    if (p && p->type == 0xe)
        return p;
    return nullptr;
}
}   // namespace ns_ContainerItemExtra_GetOwnerFaction

// @f4 0x14007ebf0
namespace ns_ContainerItemExtra_SetOwnerFaction {
struct Sub {
    void* unk00; void* unk08; unsigned short unk10; unsigned short unk12;
    unsigned short unk14; unsigned short unk16; unsigned short unk18; unsigned char type;
};
struct Obj { Sub* unk00; void* unk08; float unk10; };
void ContainerItemExtra_SetOwnerFaction(Obj* self, void* value)
{
    Sub* old = self->unk00;
    if (old) {
        if (old->type == 0xe)
            self->unk00 = (Sub*)value;
        else {
            self->unk08 = nullptr;
            self->unk00 = (Sub*)value;
        }
    } else {
        self->unk00 = (Sub*)value;
    }
}
}   // namespace ns_ContainerItemExtra_SetOwnerFaction

// @f4 0x14007ec20
namespace ns_ContainerItemExtra_GetOwnerFactionRank {
struct TESForm
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t formType;
};

struct IndexedForm
{
    const TESForm* form;
    int32_t index;
};

int32_t ContainerItemExtra_GetOwnerFactionRank(const IndexedForm* entry)
{
    if (entry->form && entry->form->formType == 0x0e)
        return entry->index;
    return -1;
}
}   // namespace ns_ContainerItemExtra_GetOwnerFactionRank

// @f4 0x14007ec40
namespace ns_ContainerItemExtra_SetOwnerFactionRank {
struct Sub {
    void* unk00;
    void* unk08;
    unsigned short unk10;
    unsigned short unk12;
    unsigned short unk14;
    unsigned short unk16;
    unsigned short unk18;
    unsigned char type;
};
struct Obj {
    Sub* unk00;
    void* unk08;
    float unk10;
};
struct ObjInt {
    Sub* unk00;
    int value08;
};
void ContainerItemExtra_SetOwnerFactionRank(ObjInt* self, int value)
{
    if (self->unk00 && self->unk00->type == 0xe)
        self->value08 = value;
}
}   // namespace ns_ContainerItemExtra_SetOwnerFactionRank

// @f4 0x14007ec60
namespace ns_ContainerItemExtra_CanFormHaveHealthData {
int TESHealthForm_GetFormHealth(void* object, void* filter);

// True when the object is non-null and TESHealthForm_GetFormHealth reports a non-zero count for it.
bool ContainerItemExtra_CanFormHaveHealthData(void* object)
{
    return object && TESHealthForm_GetFormHealth(object, 0) != 0;
}
}   // namespace ns_ContainerItemExtra_CanFormHaveHealthData

// @f4 0x14007ee10
namespace ns_ContainerItemExtra_lambda_4f3eb622_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* ContainerItemExtra_lambda_4f3eb622_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_ContainerItemExtra_lambda_4f3eb622_ctor

// @f4 0x14007ee20
namespace ns_ContainerItemExtra_lambda_4f3eb622_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ContainerItemExtra_lambda_4f3eb622_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_ContainerItemExtra_lambda_4f3eb622_operator_call

// @f4 0x14007eeb0
namespace ns_ContainerItemExtra_lambda_67506569_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ContainerItemExtra_lambda_67506569_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_ContainerItemExtra_lambda_67506569_operator_call

// @f4 0x14007eed0
namespace ns_ContainerItemExtra_lambda_67506569_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ContainerItemExtra_lambda_67506569_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ContainerItemExtra_lambda_67506569_helper_func_cdecl

// @f4 0x14007ef00
namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra {
extern "C" void ExtraDataList_dtor(void*);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, void*);
struct RC { volatile long refs; };
struct S { void* field0; };
void BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra(S* self)
{
    void* p = self->field0;
    if (p && _InterlockedDecrement(&((RC*)p)->refs) == 0) {
        ExtraDataList_dtor(p);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, nullptr);
    }
}
}   // namespace ns_BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCount_dtor_ContainerItemExtra

// @f4 0x14007ef90
namespace ns_ExtraDataList_scalar_deleting_dtor {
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
}   // namespace ns_ExtraDataList_scalar_deleting_dtor

// @f4 0x14007f020
namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_ContainerItemExtra {
class MemoryManager;

struct ReferencedResourceStorage {
    volatile long referenceCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void ExtraDataList_dtor(ReferencedResourceStorage* resource);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from destroying and freeing the resource after its last reference.
void ReleaseReferencedResourceStorage(ReferencedResourceStorage* resource)
{
    if (resource && _InterlockedDecrement(&resource->referenceCount) == 0) {
        ExtraDataList_dtor(resource);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, resource, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_ExtraDataList_Release_ContainerItemExtra

// @f4 0x1429a5e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra {
void atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra

// @f4 0x142b54310
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_ContainerItemExtra
