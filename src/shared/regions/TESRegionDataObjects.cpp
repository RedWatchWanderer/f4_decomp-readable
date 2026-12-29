// Functions of shared/regions/TESRegionDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14028eaa0
namespace ns_TESRegionDataObjects_ctor {
// src: RTTI (TESRegionDataObjects : TESRegionData). Constructor: base part, then a new (owning) object list and the
// flag at +0x18 cleared.

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool alignmentRequired) throw();
};

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state) throw();

class RegionObjectList;
RegionObjectList* TESRegionObjectList_ctor(RegionObjectList* list, bool ownsObjects) throw();

// src: reasoned name (list of TESRegionDataObject entries)
class RegionObjectList
{
public:
    RegionObjectList(bool ownsObjects) { TESRegionObjectList_ctor(this, ownsObjects); }

    static void* operator new(size_t size) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    char unk00[0x20];
};

class TESRegionData;
void TESRegionData_ctor(TESRegionData* data) throw();

// src: RTTI (TESRegionData)
class __declspec(novtable) TESRegionData
{
public:
    TESRegionData() { TESRegionData_ctor(this); }
    virtual ~TESRegionData();

    char unk08[0x10 - 0x08];
};

// src: RTTI (TESRegionDataObjects)
class TESRegionDataObjects : public TESRegionData
{
public:
    TESRegionDataObjects();
    virtual ~TESRegionDataObjects();

    RegionObjectList* objects;   // 10
    bool unk18;                  // 18
};

TESRegionDataObjects::TESRegionDataObjects()
{
    void* block = RegionObjectList::operator new(sizeof(RegionObjectList));
    objects = block ? TESRegionObjectList_ctor((RegionObjectList*)block, true) : 0;
    unk18 = false;
}
}   // namespace ns_TESRegionDataObjects_ctor

// @f4 0x14028eb30
namespace ns_TESRegionDataObjects_ctor_2 {
extern "C" void TESRegionData_ctor_2(void* self);
extern "C" void* TESRegionObjectList_Copy(void* self, uint32_t flags);
extern "C" void* TESRegionDataObjects_vftable;

struct TESRegionDataObjects {
    void* vtable;
    uint64_t unk08;
    void* unk10;
    uint8_t unk18;
};

extern "C" TESRegionDataObjects* TESRegionDataObjects_ctor(TESRegionDataObjects* self, TESRegionDataObjects* src)
{
    TESRegionData_ctor_2(self);
    self->vtable = &TESRegionDataObjects_vftable;
    self->unk10 = TESRegionObjectList_Copy(src->unk10, 0);
    self->unk18 = src->unk18;
    return self;
}
}   // namespace ns_TESRegionDataObjects_ctor_2

// @f4 0x14028eb80
namespace ns_TESRegionDataObjects_ctor_TESRegionData {
struct Source {
    virtual int slot0();
    virtual void slot1();
    virtual void slot2();
    virtual int kind();
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

class TESRegionDataObjects {
public:
    virtual ~TESRegionDataObjects() {}
    char pad08[8];
    void* ptr10;
    uint8_t flag18;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void TESRegionData_ctor_2(TESRegionDataObjects*);
void* TESRegionObjectList_Copy(void*, uint32_t);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, uint32_t, uint32_t, uint32_t);
void* TESRegionObjectList_ctor(void*, uint8_t);

TESRegionDataObjects* TESRegionDataObjects_ctor_TESRegionData(TESRegionDataObjects* self, Source* arg)
{
    TESRegionData_ctor_2(self);
    self->TESRegionDataObjects::TESRegionDataObjects();
    if (arg->kind() == 2) {
        self->ptr10 = TESRegionObjectList_Copy(arg->ptr10, 0);
        self->flag18 = arg->flag18;
        return self;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* ptr = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if (ptr)
        ptr = TESRegionObjectList_ctor(ptr, 1);
    self->ptr10 = ptr;
    self->flag18 = 0;
    return self;
}
}   // namespace ns_TESRegionDataObjects_ctor_TESRegionData

// @f4 0x14028ec30
namespace ns_TESRegionDataObjects_dtor {
struct Object;
class Type1_10;

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Type1_10* p10;
};

class Type1_10
{

public:
	virtual void V0(unsigned int);
};

extern void* TESRegionDataObjects_vftable[];
void TESRegionData_dtor(Object*);

void TESRegionDataObjects_dtor(Object* apThis)
{
	apThis->pVtable = TESRegionDataObjects_vftable;
	Type1_10* p102 = apThis->p10;
	if (p102)
	{
	p102->V0(1);
	}
	TESRegionData_dtor(apThis);
}
}   // namespace ns_TESRegionDataObjects_dtor

// @f4 0x14028f1a0
namespace ns_TESRegionDataObjects_Copy {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* TESRegionObjectList_Copy(void* source, int flags);

// Stand-in for TESRegionData (src: RTTI); its copy constructor is TESRegionData_ctor_2.
class TESRegionData_ctor_2_
{
public:
    TESRegionData_ctor_2_(const TESRegionData_ctor_2_& other) throw();
    virtual ~TESRegionData_ctor_2_();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x10 - 0x8];
};

class TESRegionDataObjects : public TESRegionData_ctor_2_
{
public:
    TESRegionDataObjects(const TESRegionDataObjects& other) throw() : TESRegionData_ctor_2_(other)
    {
        objects = TESRegionObjectList_Copy(other.objects, 0);
        flag = other.flag;
    }
    virtual ~TESRegionDataObjects();

    TESRegionData_ctor_2_* Copy() const;

    void* objects;      // 0x10
    uint8_t flag;       // 0x18
};

TESRegionData_ctor_2_* TESRegionDataObjects::Copy() const
{
    TESRegionDataObjects* copy = new TESRegionDataObjects(*this);
    return copy;
}
}   // namespace ns_TESRegionDataObjects_Copy

// @f4 0x14028f240
namespace ns_TESRegionDataObjects_Blend {
struct TESRegionDataGrass_Blend_Object;

typedef TESRegionDataGrass_Blend_Object* (*TESRegionDataGrass_Blend_Vfunc20)(TESRegionDataGrass_Blend_Object*);
typedef void (*TESRegionDataGrass_Blend_Vfunc30)(TESRegionDataGrass_Blend_Object*, void*, uint32_t);

struct TESRegionDataGrass_Blend_Vtable {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESRegionDataGrass_Blend_Vfunc20 func20;
    uint64_t unk28;
    TESRegionDataGrass_Blend_Vfunc30 func30;
};

struct TESRegionDataGrass_Blend_Object {
    TESRegionDataGrass_Blend_Vtable* vtable;
};

extern "C" TESRegionDataGrass_Blend_Object* TESRegionDataObjects_Blend(TESRegionDataGrass_Blend_Object* self, void* param)
{
    TESRegionDataGrass_Blend_Object* result = self->vtable->func20(self);
    TESRegionDataGrass_Blend_Vtable* vt = result->vtable;
    vt->func30(result, param, 2);
    return result;
}
}   // namespace ns_TESRegionDataObjects_Blend

// @f4 0x14028f4e0
namespace ns_TESRegionDataObjects_Validate {
class TESRegionDataObjects;

bool TESRegionDataObjects_Validate(const TESRegionDataObjects*)
{
    return true;
}
}   // namespace ns_TESRegionDataObjects_Validate

// @f4 0x14028f4f0
namespace ns_TESRegionDataObjects_lambda_16d23c2d_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TESRegionDataObjects_lambda_16d23c2d_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TESRegionDataObjects_lambda_16d23c2d_ctor

// @f4 0x14028f500
namespace ns_TESRegionDataObjects_lambda_16d23c2d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionDataObjects_lambda_16d23c2d_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESRegionDataObjects_lambda_16d23c2d_operator_call

// @f4 0x14028f590
namespace ns_TESRegionDataObjects_lambda_53a00842_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionDataObjects_lambda_53a00842_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESRegionDataObjects_lambda_53a00842_operator_call

// @f4 0x14028f5b0
namespace ns_TESRegionDataObjects_lambda_53a00842_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionDataObjects_lambda_53a00842_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESRegionDataObjects_lambda_53a00842_helper_func_cdecl

// @f4 0x14028f5e0
namespace ns_TESRegionDataObjects_scalar_deleting_dtor {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* TESRegionDataObjects_vftable[];

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

class TESRegionObjectList
{
public:
    virtual ~TESRegionObjectList();
};

class TESRegionDataObjects;

void TESRegionData_dtor(TESRegionDataObjects* data);

class TESRegionDataObjects
{
public:
    const void* const* vtable;     // 00
    uint64_t unk08;                // 08
    TESRegionObjectList* objects;  // 10

    void* ScalarDeletingDestructor(unsigned int flags);
};

// Deletes the owned object list, runs the TESRegionData base destructor and frees the block when asked to.
void* TESRegionDataObjects::ScalarDeletingDestructor(unsigned int flags)  // src: RTTI
{
    vtable = TESRegionDataObjects_vftable;
    delete objects;
    TESRegionData_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_TESRegionDataObjects_scalar_deleting_dtor

// @f4 0x14028f670
namespace ns_TESRegionDataObjects_GetGeneratedObjects {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int TESRegionDataObjects_GetGeneratedObjects(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_TESRegionDataObjects_GetGeneratedObjects

// @f4 0x14028f680
namespace ns_TESRegionDataObjects_GetID {
class TESRegionDataObjects;

unsigned int TESRegionDataObjects_GetID(const TESRegionDataObjects*)
{
    return 0x2u;
}
}   // namespace ns_TESRegionDataObjects_GetID

// @f4 0x14028f690
namespace ns_TESRegionDataObjects_GetObjectList {
struct Object
{
    uint8_t unk00[0x10];
    uint64_t value; // 0x10
};

// Returns the 64-bit field at offset 0x10.
uint64_t TESRegionDataObjects_GetObjectList(const Object* object)
{
    return object->value;
}
}   // namespace ns_TESRegionDataObjects_GetObjectList

// @f4 0x14028f6a0
namespace ns_TESRegionDataObjects_SetGeneratedObjects {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[24];
    bool value;
};

// Stores the incoming value into the object's field.
void TESRegionDataObjects_SetGeneratedObjects(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESRegionDataObjects_SetGeneratedObjects
