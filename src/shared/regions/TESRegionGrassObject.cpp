// Functions of shared/regions/TESRegionGrassObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"

// @f4 0x140290d70
namespace ns_TESRegionGrassObject_ctor {
struct SourceFile;

// Game form; only the type is read here.
struct Form
{
    void* vtable;
    void* unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// Loader of the file currently being read.
class FileLoader
{
public:
    virtual ~FileLoader();
    virtual SourceFile* GetCurrentFile();
};

// Owner of the loaded data; only the active loader is used here.
struct DataHandler
{
    char unk0000[0x1018];
    FileLoader* loader;
};

extern DataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void* TESForm_GetFile(SourceFile* file, int32_t index);
void TESForm_AddCompileIndex(uint32_t* formID, void* fileInfo);
Form* TESForm_GetFormByNumericID(uint32_t formID);

// Saved form ids of a region grass object.
struct RegionGrassData
{
    uint32_t grassID;
    uint32_t modelID;
};

// Grass object of a region: the grass form and, when the grass is valid, its model form.
class TESRegionGrassObject
{
public:
    virtual ~TESRegionGrassObject();

    Form* grass;
    Form* model;

    TESRegionGrassObject() {}
    TESRegionGrassObject* TESRegionGrassObject_ctor(const RegionGrassData* data);

};

// Constructs the grass object in place from its saved form ids.
TESRegionGrassObject* TESRegionGrassObject::TESRegionGrassObject_ctor(const RegionGrassData* data)
{
    this->TESRegionGrassObject::TESRegionGrassObject(); // installs the vtable
    Form* grassForm;
    Form* modelForm;
    if (BSTSingletonSDMBase_pinstanceS_TESDataHandler && BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader && BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile())
    {
        SourceFile* file = BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile();
        uint32_t formID = data->grassID;
        void* fileInfo = TESForm_GetFile(file, -1);
        TESForm_AddCompileIndex(&formID, fileInfo);
        grassForm = TESForm_GetFormByNumericID(formID);
        formID = data->modelID;
        TESForm_AddCompileIndex(&formID, fileInfo);
        modelForm = TESForm_GetFormByNumericID(formID);
    }
    else
    {
        grassForm = TESForm_GetFormByNumericID(data->grassID);
        modelForm = TESForm_GetFormByNumericID(data->modelID);
    }
    grass = 0;
    if (grassForm && grassForm->formType == 0x27)
        grass = grassForm;
    else
        BSTSingletonSDMBase_pinstanceS_TESDataHandler->loader->GetCurrentFile(); // only the file lookup of the warning remains
    model = 0;
    if (grass && modelForm && modelForm->formType == 0x17)
        model = modelForm;
    return this;
}
}   // namespace ns_TESRegionGrassObject_ctor

// @f4 0x140290ef0
namespace ns_TESRegionGrassObject_Copy {
// addr: 0x140290ef0
// src: reasoned from disassembly of region grass object factory

class RegionSource {
public:
    virtual void V00();
    virtual void V01();
    virtual void* GetFirst();
    virtual void* GetSecond();
};

struct GrassObject {
    void* vtable;
    void* first;
    void* second;
};

extern "C" {
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* TESRegionGrassObject_vftable[];
void MemoryManager_UpdateInitState(char* name, uint32_t* state);
void* MemoryManager_Allocate(char* manager, uint64_t size, uint32_t alignment, bool aligned);
}

void* TESRegionGrassObject_Copy(RegionSource* source, void* existing)
{
    if (existing)
        return existing;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    GrassObject* obj = (GrassObject*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x18, 0, false);
    if (obj) {
        void* second = source->GetSecond();
        void* first = source->GetFirst();
        obj->vtable = TESRegionGrassObject_vftable;
        obj->second = second;
        obj->first = first;
        return obj;
    }
    return 0;
}
}   // namespace ns_TESRegionGrassObject_Copy

// @f4 0x1402912b0
namespace ns_TESRegionGrassObject_ValidObject {
uint64_t BSFixedString_QLength(uint64_t);

uint32_t TESRegionGrassObject_ValidObject(uint64_t arg1)
{
    if (!(arg1 != 0)) {
        return 1;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (!((static_cast<uint8_t>((value1 >> 5)) & 1) == 0)) {
        return 2;
    }
    const uint64_t callResult1 = BSFixedString_QLength((arg1 + 0x70));
    return (static_cast<uint32_t>(callResult1) == 0) ? 4 : 0;
}
}   // namespace ns_TESRegionGrassObject_ValidObject

// @f4 0x140291310
namespace ns_TESRegionGrassObject_lambda_8042af94_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionGrassObject_lambda_8042af94_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRegionGrassObject_lambda_8042af94_operator_call

// @f4 0x1402913a0
namespace ns_TESRegionGrassObject_lambda_ce8513ff_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionGrassObject_lambda_ce8513ff_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESRegionGrassObject_lambda_ce8513ff_operator_call

// @f4 0x1402913c0
namespace ns_TESRegionGrassObject_lambda_ce8513ff_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionGrassObject_lambda_ce8513ff_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESRegionGrassObject_lambda_ce8513ff_helper_func_cdecl

// @f4 0x140291450
namespace ns_TESRegionGrassObject_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionGrassObject_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionObjectBase_vftable;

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
}   // namespace ns_TESRegionGrassObject_scalar_deleting_dtor

// @f4 0x1402914a0
namespace ns_TESRegionObjectBase_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char TESRegionObjectBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESRegionObjectBase_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &TESRegionObjectBase_vftable;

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
}   // namespace ns_TESRegionObjectBase_scalar_deleting_dtor

// @f4 0x1402914f0
namespace ns_TESRegionGrassObject_GetID {
class TESRegionGrassObject;

unsigned int TESRegionGrassObject_GetID(const TESRegionGrassObject*)
{
    return 0x1u;
}
}   // namespace ns_TESRegionGrassObject_GetID

// @f4 0x140291500
namespace ns_TESRegionGrassObject_GetObjectA {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* TESRegionGrassObject_GetObjectA(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_TESRegionGrassObject_GetObjectA

// @f4 0x140291510
namespace ns_TESRegionGrassObject_GetParentTexture {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TESRegionGrassObject_GetParentTexture(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_TESRegionGrassObject_GetParentTexture

// @f4 0x140291520
namespace ns_TESRegionGrassObject_SetParentTexture {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void TESRegionGrassObject_SetParentTexture(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace ns_TESRegionGrassObject_SetParentTexture

// @f4 0x140291530
namespace ns_TESRegionPoint_SetX {
void TESRegionPoint_SetX(float* value, float source)
{
    *value = source;
}
}   // namespace ns_TESRegionPoint_SetX

// @f4 0x140291540
namespace ns_TESRegionPoint_SetY {
// The object this setter writes: a float at +0x04.
struct FloatValueAt04
{
    uint32_t unk00; // 00
    float value;    // 04
};

void TESRegionPoint_SetY(FloatValueAt04* object, float value)
{
    object->value = value;
}
}   // namespace ns_TESRegionPoint_SetY
