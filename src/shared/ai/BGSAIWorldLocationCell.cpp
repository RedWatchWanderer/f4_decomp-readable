// Functions of shared/ai/BGSAIWorldLocationCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>

// @f4 0x140007240
namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_ctor {
struct PointerPair
{
    void *first;
    void *second;
};

// Fills both slots of the pair and hands the pair back.
PointerPair *BGSAIWorldLocationCell_lambda_3763db3e_ctor(PointerPair *pPair, void *pFirst, void *pSecond)
{
    pPair->first = pFirst;
    pPair->second = pSecond;
    return pPair;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_ctor

// @f4 0x140007260
namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct SomeObj {
    void* type;
};

struct Holder {
    SomeObj* obj;
    SomeObj** slot;
};

bool BGSAIWorldLocationCell_lambda_3763db3e_operator_call(Holder* self, SomeObj* item)
{
    void* ca = (self->obj->type == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    void* cb = (item->type == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    if (cb == ca)
        *self->slot = item;
    return *self->slot == nullptr;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_operator_call

// @f4 0x1400072a0
namespace ns_BGSAIWorldLocationInteriorCell_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class BGSAIWorldLocationInteriorCell {
public:
    virtual ~BGSAIWorldLocationInteriorCell() {}
    void* field8;
    float f10;
    float f14;
    float f18;
};

BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_ctor(BGSAIWorldLocationInteriorCell* self)
{
    self->field8 = nullptr;
    self->BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell();
    self->f10 = NiPoint3_ZERO;
    self->f14 = NiPoint3_ZERO_y;
    self->f18 = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_ctor

// @f4 0x1400072f0
namespace ns_BGSAIWorldLocationInteriorCell_Clone {
class TESObjectCELL;

// Thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Saved memory context id.
struct SavedContext {
    uint32_t value;
};

// AI world location: its cell at +8 and a point found in it at +0x10.
class BGSAIWorldLocationInteriorCell {  // src: RTTI
public:
    virtual ~BGSAIWorldLocationInteriorCell();
    BGSAIWorldLocationInteriorCell* Clone() const;

    TESObjectCELL* cell;  // +0x08
    uint64_t location;    // +0x10
};

// Factory for world locations; slot 1 creates one.
class WorldLocationFactory {
public:
    virtual ~WorldLocationFactory();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

extern WorldLocationFactory* BGSAIWorldLocationInteriorCell_LocFactory;

// Position output of the location search.
struct SearchPoint {
    float x;
    float y;
    float z;
};

void TESObjectCELL_DetermineCOCPlacement(TESObjectCELL* cell, uint64_t* location, SearchPoint* point);

// Creates a copy for the same cell, recomputing its location, in memory context 0x70.
BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell::Clone() const {
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x70;
    TESObjectCELL* source = cell;
    BGSAIWorldLocationInteriorCell* copy = BGSAIWorldLocationInteriorCell_LocFactory->Create();
    copy->cell = source;
    SearchPoint point;
    TESObjectCELL_DetermineCOCPlacement(source, &copy->location, &point);
    etMemContextS = saved.value;
    return copy;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_Clone

// @f4 0x140007380
namespace ns_BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom {
extern float real_7f7fffff;

struct SelfCell {
    char pad00[8];
    void* ptr8;
};

struct OtherCell {
    char pad00[0xb8];
    void* ptrB8;
};

float BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom(SelfCell* self, OtherCell* other)
{
    if (other->ptrB8 == self->ptr8)
        return 0.0f;
    return real_7f7fffff;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom

// @f4 0x1400073a0
namespace ns_BGSAIWorldLocationInteriorCell_IsRefAt {
struct SA { char pad[8]; void* p; };
struct SB { char pad[0xb8]; void* p; };
bool BGSAIWorldLocationInteriorCell_IsRefAt(SA* self, SB* other) {
    bool r = false;
    if (other->p == self->p) r = true;
    return r;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_IsRefAt

// @f4 0x1400073c0
namespace ns_BGSAIWorldLocationInteriorCell_GetWorldLocation {
class TESObjectCELL : public TESForm {};

class NiPoint3
{
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
    NiPoint3& operator=(const NiPoint3& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BGSWorldLocation
{
public:
    NiPoint3 Point;
    TESForm* pSpace;
    void Set(NiPoint3 point, TESForm* space)
    {
        pSpace = space;
        Point = point;
    }
};

class BGSAIWorldLocationInteriorCell
{
public:
    virtual bool GetWorldLocation(BGSWorldLocation& arWorldLocation) const;
    TESObjectCELL* pCell;
    NiPoint3 Point;
};

// src: PC_PDB_2019 0x1400073c0
bool BGSAIWorldLocationInteriorCell::GetWorldLocation(BGSWorldLocation& arWorldLocation) const
{
    arWorldLocation.Set(Point, pCell);
    return pCell != 0;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetWorldLocation

// @f4 0x140007400
namespace ns_BGSAIWorldLocationInteriorCell_IsSpherical {
// BGSAIWorldLocationInteriorCell virtual slot 17: returns false. // src: RTTI (owner in pack.json)

bool AlwaysFalse()
{
    return false;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_IsSpherical

// @f4 0x140007410
namespace ns_BGSAIWorldLocationInteriorCell_GetPreferSoftPathing {
// Constant affirmative answer for the interior-cell world location query.
bool BGSAIWorldLocationInteriorCell_GetPreferSoftPathing()
{
    return true;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetPreferSoftPathing

// @f4 0x140007420
namespace ns_BGSAIWorldLocationInteriorCell_SaveGame {
extern "C" {
void BGSSaveGameBuffer_SaveFormID_TESForm(void* buffer, const void* value, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t capacity);
}

void BGSAIWorldLocationInteriorCell_SaveGame(const void* self, void* buffer)
{
    const unsigned char* source = static_cast<const unsigned char*>(self);
    unsigned char* stream = static_cast<unsigned char*>(buffer);

    BGSSaveGameBuffer_SaveFormID_TESForm(buffer, *reinterpret_cast<const void* const*>(source + 0x08), 0);

    const float x = *reinterpret_cast<const float*>(source + 0x10);
    const float y = *reinterpret_cast<const float*>(source + 0x14);
    const float z = *reinterpret_cast<const float*>(source + 0x18);

    uint32_t& size = *reinterpret_cast<uint32_t*>(stream + 0x14);
    const uint32_t newSize = size + 12;
    if (newSize > *reinterpret_cast<const uint32_t*>(stream + 0x10))
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    unsigned char* data = *reinterpret_cast<unsigned char**>(stream + 0x08);
    float* destination = reinterpret_cast<float*>(data + size);
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    size = newSize;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_SaveGame

// @f4 0x1400074b0
namespace ns_BGSAIWorldLocationInteriorCell_LoadGame {
class TESObjectCELL : public TESForm { };

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* out);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    return id;
}
// src: RTTI (owner of vtable slot 25: loads the cell form id and the 12-byte location data)
class BGSAIWorldLocationInteriorCell
{
public:
    char pad0[8];
    TESObjectCELL* cell;
    char data[12];
    void LoadGame(void* stream);
};
void BGSAIWorldLocationInteriorCell::LoadGame(void* stream)
{
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(ReadFormID(stream)));
    BGSLoadGameBuffer_LoadDataEndian(stream, data, 12, 4);
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_LoadGame

// @f4 0x140007530
namespace ns_BGSAIWorldLocationInteriorCell_InitLoadGame {
// Empty function: does nothing and returns.
void BGSAIWorldLocationInteriorCell_InitLoadGame()
{
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_InitLoadGame

// @f4 0x140007540
namespace ns_BGSAIWorldLocationInteriorCell_Allocate {
// Node produced by the shared provider and filled in with the caller's state.
struct Node
{
    void* unk00;
    void* owner;
    NiPoint3 pos;
    NiPoint3 rot;
};

class Provider
{
public:
    virtual void* vf00();
    virtual Node* GetNode();
};

extern Provider* BGSAIWorldLocationInteriorCell_LocFactory;

void TESObjectCELL_DetermineCOCPlacement(void* self, NiPoint3* pos, NiPoint3* rot);

void* BGSAIWorldLocationInteriorCell_Allocate(void* self)
{
    Node* node = BGSAIWorldLocationInteriorCell_LocFactory->GetNode();
    node->owner = self;

    NiPoint3 rot;
    TESObjectCELL_DetermineCOCPlacement(self, &node->pos, &rot);
    return node;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_Allocate

// @f4 0x1400075a0
namespace ns_BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call

// @f4 0x140007620
namespace ns_BGSAIWorldLocationCell_lambda_3d75a571_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationCell_lambda_3d75a571_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_3d75a571_operator_call

// @f4 0x1400076f0
namespace ns_BGSAIWorldLocationCell_lambda_63166a71_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationCell_lambda_63166a71_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_63166a71_operator_call

// @f4 0x140007740
namespace ns_BGSAIWorldLocationCell_lambda_63166a71_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationCell_lambda_63166a71_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_63166a71_helper_func_cdecl

// @f4 0x1400077c0
namespace ns_BGSAIWorldLocationCell_lambda_99506523_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocationCell_lambda_99506523_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_99506523_operator_call

// @f4 0x1400077e0
namespace ns_BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl

// @f4 0x140007810
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectCELL {
// Reads a form ID, looks the form up and hands it back as a cell (null when it is not one); returns whether the
// read succeeded.

typedef unsigned int uint32_t;

class TESObjectCELL : public TESForm  // src: RTTI
{
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its form ID

class FormReader
{
public:
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);  // reads a form ID
    bool BGSLoadGameBuffer_LoadFormID_TESObjectCELL(TESObjectCELL*& cell);
};

bool FormReader::BGSLoadGameBuffer_LoadFormID_TESObjectCELL(TESObjectCELL*& cell)
{
    uint32_t formID = 0;
    bool read = BGSLoadGameBuffer_LoadFormID(formID);
    cell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(formID));
    return read;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectCELL

// @f4 0x140007870
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint3 {
struct SerializationBuffer {
    void* context;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(SerializationBuffer* buffer, uint32_t requiredCapacity);

// src: Fallout 4 1.10.163
void AppendThreeWords(SerializationBuffer* buffer, const uint32_t* words)
{
    const uint32_t newSize = buffer->size + 12;
    if (newSize > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    uint32_t* destination = reinterpret_cast<uint32_t*>(buffer->data + buffer->size);
    destination[0] = words[0];
    destination[1] = words[1];
    destination[2] = words[2];
    buffer->size = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint3

// @f4 0x1400078e0
namespace ns_AutoMemContext_ctor {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's value for the lifetime of the object, remembering the previous one.
struct ScopedThreadValue {
    ScopedThreadValue(uint32_t value);

    uint32_t previous;
};

ScopedThreadValue::ScopedThreadValue(uint32_t value)
{
    previous = etMemContextS;
    etMemContextS = value;
}
}   // namespace ns_AutoMemContext_ctor

// @f4 0x140007910
namespace ns_BGSAIWorldLocation_ctor {
class BGSAIWorldLocation {
public:
    BGSAIWorldLocation();
    virtual ~BGSAIWorldLocation();
};

// src: RTTI BGSAIWorldLocation and default-constructor initialization.
BGSAIWorldLocation::BGSAIWorldLocation() {}
}   // namespace ns_BGSAIWorldLocation_ctor

// @f4 0x140007920
namespace ns_BGSWorldLocation_ctor_NiPoint3 {
struct A04_7920_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    void* p;
};

A04_7920_S* BGSWorldLocation_ctor_NiPoint3(A04_7920_S* dst, A04_7920_S* src, void* p)
{
    uint32_t a = src->a;
    dst->p = p;
    dst->a = a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace ns_BGSWorldLocation_ctor_NiPoint3

// @f4 0x140007940
namespace ns_IAIWorldLocation_ctor {
class IAIWorldLocation {
public:
    IAIWorldLocation();
    virtual ~IAIWorldLocation();
};

// src: RTTI IAIWorldLocation and default-constructor initialization.
IAIWorldLocation::IAIWorldLocation() {}
}   // namespace ns_IAIWorldLocation_ctor

// @f4 0x140007950
namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell {
struct ScalarTriple {
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

// src: reasoned name from copying three scalar fields and returning the target.
ScalarTriple* CopyScalarTriple(ScalarTriple* target, const ScalarTriple* source) {
    target->first = source->first;
    target->second = source->second;
    target->third = source->third;
    return target;
}
}   // namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell

// @f4 0x140007970
namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell_2 {
void* NiPoint3_ctor(void* value)
{
    return value;
}
}   // namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell_2

// @f4 0x140007980
namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_dtor {
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x140007980
void BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_dtor

// @f4 0x140007990
namespace ns_AutoMemContext_dtor {
extern __declspec(thread) uint32_t etMemContextS;

void AutoMemContext_dtor(uint32_t* p)
{
    etMemContextS = *p;
}
}   // namespace ns_AutoMemContext_dtor

// @f4 0x1400079b0
namespace ns_BGSAIWorldLocationInteriorCell_dtor {
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
};

class BGSAIWorldLocation : public IAIWorldLocation
{
public:
    virtual ~BGSAIWorldLocation();
};

template <class T, class Base>
class BGSTypedItem : public Base
{
};

// Q14: the game's destructor is the implicit one, which stores no vtable; novtable gives the
// written-out definition the same behaviour.
class __declspec(novtable) BGSAIWorldLocationInteriorCell
    : public BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation>
{
public:
    virtual ~BGSAIWorldLocationInteriorCell();
};

// src: RTTI class name; reasoned from its place next to
// ~BGSTypedItem<BGSAIWorldLocationInteriorCell, BGSAIWorldLocation> (0x140007980).
BGSAIWorldLocationInteriorCell::~BGSAIWorldLocationInteriorCell()
{
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_dtor

// @f4 0x1400079c0
namespace ns_BGSWorldLocation_operator_assign {
struct A04_79c0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    char pad[4];
    uint64_t q;
};

A04_79c0_S* BGSWorldLocation_operator_assign(A04_79c0_S* dst, A04_79c0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    dst->q = src->q;
    return dst;
}
}   // namespace ns_BGSWorldLocation_operator_assign

// @f4 0x1400079e0
namespace ns_NiPoint3_operator_assign {
struct A04_79e0_S {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

A04_79e0_S* NiPoint3_operator_assign(A04_79e0_S* dst, A04_79e0_S* src)
{
    dst->a = src->a;
    dst->b = src->b;
    dst->c = src->c;
    return dst;
}
}   // namespace ns_NiPoint3_operator_assign

// @f4 0x140007a00
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationInteriorCell {
struct Object;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BGSAIWorldLocation_dtor(Object* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

Object* BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationInteriorCell(Object* object, uint32_t deleteFlags)
{
    BGSAIWorldLocation_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSAIWorldLocationInteriorCell

// @f4 0x140007a60
namespace ns_BGSAIWorldLocation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocation_scalar_deleting_dtor

// @f4 0x140007ac0
namespace ns_BGSAIWorldLocationInteriorCell_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSAIWorldLocation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSAIWorldLocationInteriorCell_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSAIWorldLocation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_scalar_deleting_dtor

// @f4 0x140007b50
namespace ns_BGSAIWorldLocationInteriorCell_GetLocationCoord {
struct Object
{
    uint8_t unk00[0x10];
    uint8_t value; // 0x10
};

// Returns the address of the member at offset 0x10.
uint8_t* BGSAIWorldLocationInteriorCell_GetLocationCoord(Object* object)
{
    return &object->value;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetLocationCoord

// @f4 0x140007b60
namespace ns_BGSAIWorldLocationInteriorCell_GetOrientation {
float BGSAIWorldLocationInteriorCell_GetOrientation()
{
    return 1.0f;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetOrientation

// @f4 0x140007b70
namespace ns_BGSAIWorldLocationInteriorCell_GetParentCell {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSAIWorldLocationInteriorCell_GetParentCell(const Object* object)
{
    return object->value;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetParentCell

// @f4 0x140007b80
namespace ns_BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance {
float BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance()
{
    return 3.402823466e+38f;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance

// @f4 0x140007b90
namespace ns_BGSAIWorldLocationInteriorCell_GetPathingShouldOrientAtEnd {
// Always answers false.
bool BGSAIWorldLocationInteriorCell_GetPathingShouldOrientAtEnd()
{
    return false;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetPathingShouldOrientAtEnd

// @f4 0x140007ba0
namespace ns_BGSAIWorldLocationInteriorCell_GetRadius {
float BGSAIWorldLocationInteriorCell_GetRadius()
{
    return 2.2e+09f;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetRadius

// @f4 0x140007bb0
namespace ns_BGSAIWorldLocationInteriorCell_GetWorldSpace {
int BGSAIWorldLocationInteriorCell_GetWorldSpace()
{
    return 0;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetWorldSpace

// @f4 0x140007bc0
namespace ns_BGSAIWorldLocationInteriorCell_IsMobile {
class BGSAIWorldLocationInteriorCell {
public:
    virtual bool IsMobile() const;
};

bool BGSAIWorldLocationInteriorCell::IsMobile() const
{
    return false;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_IsMobile

// @f4 0x140007bd0
namespace ns_AutoMemContext_Leave {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int etMemContextS_global;  // src: TLS template + 0x9c0

struct WorldLocationThreadState  // src: field accessed at offset 0
{
    int locationIndex;
};

// AutoMemContext_Leave: publish the object's location index into thread-local storage.
void AutoMemContext_Leave(WorldLocationThreadState* self)
{
    etMemContextS_global = self->locationIndex;
}
}   // namespace ns_AutoMemContext_Leave

// @f4 0x140007bf0
namespace ns_BGSLoadGameBuffer_LoadData_NiPoint3 {
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiPoint3(void* apArg1, void* apArg2, void* apArg3)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apArg2, apArg3, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiPoint3

// @f4 0x140007c00
namespace ns_QMemContext {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int etMemContextS_global;  // src: TLS template + 0x9c0

// QMemContext: read the thread-local location index.
int QMemContext(void)
{
    return etMemContextS_global;
}
}   // namespace ns_QMemContext

// @f4 0x140007c20
namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QType {
extern unsigned char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName[];

void* BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QType()
{
    return BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
}
}   // namespace ns_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QType

// @f4 0x140007c30
namespace ns_BGSSaveGameBuffer_SaveData_NiPoint3 {
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const void* source, uint32_t size,
                  uint32_t alignment, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void AppendFloatTriple(void* self, const float* source, uint32_t size,
                       uint32_t flags)
{
    if (size == 12) {
        uint8_t* buffer = static_cast<uint8_t*>(self);
        uint32_t& used = *reinterpret_cast<uint32_t*>(buffer + 0x14);
        const uint32_t end = used + size;
        const float x = source[0];
        const float y = source[1];
        const float z = source[2];

        if (end > *reinterpret_cast<const uint32_t*>(buffer + 0x10))
            BGSSaveGameBuffer_ExpandBuffer(self, end);

        float* destination = reinterpret_cast<float*>(
            *reinterpret_cast<uint8_t**>(buffer + 8) + used);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        used = end;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, source, size, 4, flags);
    }
}
}   // namespace ns_BGSSaveGameBuffer_SaveData_NiPoint3

// @f4 0x14299fdf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell

// @f4 0x14299fe00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell

// @f4 0x14299fe10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell

// @f4 0x14299fe20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell

// @f4 0x14299fe30
namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell {
void BSFixedString_ctor(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell();
extern uint64_t BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell() {
    BSFixedString_ctor(&BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell

// @f4 0x14299fe50
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationCell {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char EmptyIdentifierSC_BGSAIWorldLocationCell[];
void SubgraphIdentifier_ctor_uint64(void*, int);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationCell()
{
    SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSAIWorldLocationCell, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSAIWorldLocationCell

// @f4 0x142b515e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell

// @f4 0x142b515f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell

// @f4 0x142b51600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell

// @f4 0x142b51610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell {
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell

// @f4 0x142b51620
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell {
extern unsigned char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName[];
void BSFixedString_dtor(void*);

void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell()
{
    BSFixedString_dtor(BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName);
}
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell
