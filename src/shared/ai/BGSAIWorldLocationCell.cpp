// Functions of shared/ai/BGSAIWorldLocationCell in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <float.h>
#include "shared/BGSTypedItem.h"
#include "shared/IAIWorldLocation.h"
#include "shared/ManagedObject.h"
#include "shared/SavedContext.h"
#include "shared/BGSAIWorldLocation.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"
#include "types/AutoMemContext.h"
#include "types/BGSSaveFormBuffer.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "layout/BGSSaveGameBuffer.h"

// @f4 0x140007240  bsmain/BSModelDB.h:365
namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_ctor {
struct PointerPair
{
    void *first;
    void *second;
};

// Fills both slots of the pair and hands the pair back.
PointerPair *BGSAIWorldLocationCell_lambda_3763db3e_ctor(PointerPair *pPair, void *_ArHandle, void *_Pres)
{
    pPair->first = _ArHandle;
    pPair->second = _Pres;
    return pPair;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_3763db3e_ctor

// @f4 0x140007260  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct SomeObj {
    void* hHandle;
};

struct Holder {
    SomeObj* obj;
    SomeObj** slot;
};

bool BGSAIWorldLocationCell_lambda_3763db3e_operator_call(Holder* self, SomeObj* item)
{
    void* ca = (self->obj->hHandle == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    void* cb = (item->hHandle == nullptr) ? nullptr : (void*)&BSTSmartPointerPrivate_IfHelperDummy;
    if (cb == ca)
        *self->slot = item;
    return *self->slot == nullptr;
}

// @f4 0x1400072a0  shared/ai/BGSAIWorldLocationCell.cpp:35
namespace ns_BGSAIWorldLocationInteriorCell_ctor {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

class TESObjectCELL;
class BGSAIWorldLocationInteriorCell {
public:
    virtual ~BGSAIWorldLocationInteriorCell() {}
    TESObjectCELL* pCell;
    float Point_x;
    float Point_y;
    float Point_z;
};

BGSAIWorldLocationInteriorCell* BGSAIWorldLocationInteriorCell_ctor(BGSAIWorldLocationInteriorCell* self)
{
    self->pCell = nullptr;
    self->BGSAIWorldLocationInteriorCell::BGSAIWorldLocationInteriorCell();
    self->Point_x = NiPoint3_ZERO;
    self->Point_y = NiPoint3_ZERO_y;
    self->Point_z = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_ctor

// @f4 0x1400072f0  shared/ai/BGSAIWorldLocationCell.cpp:55
namespace ns_BGSAIWorldLocationInteriorCell_Clone {
class TESObjectCELL;

// Thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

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

// @f4 0x140007380  shared/ai/BGSAIWorldLocationCell.cpp:66
namespace ns_BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom {

struct BGSAIWorldLocationInteriorCell {
    char pad00[8];
    void* pCell;
};


float BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom(const BGSAIWorldLocationInteriorCell* self, TESObjectREFR* apThatRef)
{
    if (apThatRef->pParentCell == self->pCell)
        return 0.0f;
    return FLT_MAX;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetRefDistanceSqFrom

// @f4 0x1400073a0  shared/ai/BGSAIWorldLocationCell.cpp:79
struct SA { char pad[8]; void* pCell; };
struct SB { char pad[0xb8]; void* pParentCell; };
bool BGSAIWorldLocationInteriorCell_IsRefAt(SA* self, SB* other) {
    bool r = false;
    if (other->pParentCell == self->pCell) r = true;
    return r;
}

// @f4 0x1400073c0  shared/ai/BGSAIWorldLocationCell.cpp:95
namespace ns_BGSAIWorldLocationInteriorCell_GetWorldLocation {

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

// @f4 0x140007400  shared/ai/BGSAIWorldLocationCell.cpp:102
// src: PDB 1.10.155 name BGSAIWorldLocationInteriorCell::IsSpherical.
// BGSAIWorldLocationInteriorCell virtual slot 17: returns false. // src: RTTI (owner in pack.json)

bool BGSAIWorldLocationInteriorCell_IsSpherical()
{
    return false;
}

// @f4 0x140007410  shared/ai/BGSAIWorldLocationCell.cpp:108
// Constant affirmative answer for the interior-cell world location query.
bool BGSAIWorldLocationInteriorCell_GetPreferSoftPathing()
{
    return true;
}

// @f4 0x140007420  shared/ai/BGSAIWorldLocationCell.cpp:116
namespace ns_BGSAIWorldLocationInteriorCell_SaveGame {
class BGSAIWorldLocationInteriorCell;
extern "C" {
void BGSSaveGameBuffer_SaveFormID_TESForm(void* buffer, const void* value, uint32_t flags);
void BGSSaveGameBuffer_ExpandBuffer(void* buffer, uint32_t capacity);
}

void BGSAIWorldLocationInteriorCell_SaveGame(const void* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    const unsigned char* source = static_cast<const unsigned char*>(self);

    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, *reinterpret_cast<const void* const*>(source + 0x08), 0);

    const float x = *reinterpret_cast<const float*>(source + 0x10);
    const float y = *reinterpret_cast<const float*>(source + 0x14);
    const float z = *reinterpret_cast<const float*>(source + 0x18);

    uint32_t& size = apSaveGameBuffer->iBufferPosition;
    const uint32_t newSize = size + 12;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);

    unsigned char* data = *reinterpret_cast<unsigned char**>(reinterpret_cast<char*>(apSaveGameBuffer) + 0x08);
    float* destination = reinterpret_cast<float*>(data + size);
    destination[0] = x;
    destination[1] = y;
    destination[2] = z;
    size = newSize;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_SaveGame

// @f4 0x1400074b0  shared/ai/BGSAIWorldLocationCell.cpp:124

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
    TESObjectCELL* pCell;
    char Point[12];
    void LoadGame(void* apLoadGameBuffer);
};
void BGSAIWorldLocationInteriorCell::LoadGame(void* apLoadGameBuffer)
{
    pCell = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(ReadFormID(apLoadGameBuffer)));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, Point, 12, 4);
}

// @f4 0x140007530  shared/ai/BGSAIWorldLocationCell.cpp:132
// Empty function: does nothing and returns.
void BGSAIWorldLocationInteriorCell_InitLoadGame()
{
}

// @f4 0x140007540  shared/ai/BGSAIWorldLocationCell.cpp:40
namespace ns_BGSAIWorldLocationInteriorCell_Allocate {
class TESObjectCELL;
// Node produced by the shared provider and filled in with the caller's state.
struct BGSAIWorldLocationInteriorCell
{
    void* unk00;
    void* pCell;
    NiPoint3 Point;
    NiPoint3 rot;
};

class Provider
{
public:
    virtual void* vf00();
    virtual BGSAIWorldLocationInteriorCell* Create();
};

extern Provider* BGSAIWorldLocationInteriorCell_LocFactory;

void TESObjectCELL_DetermineCOCPlacement(void* self, NiPoint3* pos, NiPoint3* rot);

void* BGSAIWorldLocationInteriorCell_Allocate(TESObjectCELL* apCell)
{
    BGSAIWorldLocationInteriorCell* presult = BGSAIWorldLocationInteriorCell_LocFactory->Create();
    presult->pCell = apCell;

    NiPoint3 unusedRotationInfo;
    TESObjectCELL_DetermineCOCPlacement(apCell, &presult->Point, &unusedRotationInfo);
    return presult;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_Allocate

// @f4 0x1400075a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_0c25a8c2_operator_call

// @f4 0x140007620  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSAIWorldLocationCell_lambda_3d75a571_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSAIWorldLocationCell_lambda_3d75a571_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_3d75a571_operator_call

// @f4 0x1400076f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationCell_lambda_63166a71_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSAIWorldLocationCell_lambda_63166a71_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_63166a71_operator_call

// @f4 0x140007740  bsmain/BSQueuedResourceCollection.h:251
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

// @f4 0x1400077c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationCell_lambda_99506523_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSAIWorldLocationCell_lambda_99506523_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_99506523_operator_call

// @f4 0x1400077e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSAIWorldLocationCell_lambda_99506523_helper_func_cdecl

// @f4 0x140007810  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectCELL {
// Reads a form ID, looks the form up and hands it back as a cell (null when it is not one); returns whether the
// read succeeded.

typedef unsigned int uint32_t;


TESForm* TESForm_GetFormByNumericID(uint32_t formID);  // looks a form up by its form ID

class BGSLoadGameBuffer
{
public:
    bool BGSLoadGameBuffer_LoadFormID(uint32_t& formID);  // reads a form ID
    bool BGSLoadGameBuffer_LoadFormID_TESObjectCELL(TESObjectCELL*& arpForm);
};

bool BGSLoadGameBuffer::BGSLoadGameBuffer_LoadFormID_TESObjectCELL(TESObjectCELL*& arpForm)
{
    uint32_t iformID = 0;
    bool bresult = BGSLoadGameBuffer_LoadFormID(iformID);
    arpForm = dynamic_cast<TESObjectCELL*>(TESForm_GetFormByNumericID(iformID));
    return bresult;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_TESObjectCELL

// @f4 0x140007870  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint3 {
struct BGSSaveGameBuffer {
    void* context;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredCapacity);

// src: Fallout 4 1.10.163
void AppendThreeWords(BGSSaveGameBuffer* buffer, const uint32_t* aData)
{
    const uint32_t newSize = buffer->iBufferPosition + 12;
    if (newSize > buffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);

    uint32_t* rawPointer = reinterpret_cast<uint32_t*>(buffer->Buffer + buffer->iBufferPosition);
    rawPointer[0] = aData[0];
    rawPointer[1] = aData[1];
    rawPointer[2] = aData[2];
    buffer->iBufferPosition = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiPoint3

// @f4 0x1400078e0  bscore/memorycontexttracker.h:56
namespace ns_AutoMemContext_ctor {
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's value for the lifetime of the object, remembering the previous one.
struct ScopedThreadValue {
    ScopedThreadValue(uint32_t value);

    uint32_t previous;
};

ScopedThreadValue::ScopedThreadValue(uint32_t memContext)
{
    previous = etMemContextS;
    etMemContextS = memContext;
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

// @f4 0x140007920  shared/tesforms/world/BGSWorldLocation.h:36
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

// @f4 0x140007950  gamebryo/corelibs/nimain/NiPoint3.h:42
// src: PDB 1.10.155 name NiPoint3::NiPoint3.
struct ScalarTriple {
    float x;
    float y;
    float z;
};

// description (ours): from copying three scalar fields and returning the target.
ScalarTriple* NiPoint3_ctor(ScalarTriple* target, const ScalarTriple* arOther) {
    target->x = arOther->x;
    target->y = arOther->y;
    target->z = arOther->z;
    return target;
}

// @f4 0x140007970  gamebryo/corelibs/nimain/NiPoint3.h:40
namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell_2 {
class NiPoint3;
void* NiPoint3_ctor(NiPoint3* value)
{
    return value;
}
}   // namespace ns_NiPoint3_ctor_BGSAIWorldLocationCell_2

// @f4 0x140007980
extern "C" void BGSAIWorldLocation_dtor(void* self);

// src: PC_PDB_2019 0x140007980
void BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_dtor(void* self)
{
    BGSAIWorldLocation_dtor(self);
}

// @f4 0x140007990  bscore/memorycontexttracker.h:59
namespace ns_AutoMemContext_dtor {
extern __declspec(thread) uint32_t etMemContextS;

void AutoMemContext_dtor(AutoMemContext* p)
{
    etMemContextS = p->iOldMemContext;
}
}   // namespace ns_AutoMemContext_dtor

// @f4 0x1400079b0
namespace ns_BGSAIWorldLocationInteriorCell_dtor {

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
struct A04_79c0_S {
    float Point_x;
    float Point_y;
    float Point_z;
    char pad[4];
    uint64_t pSpace;
};

A04_79c0_S* BGSWorldLocation_operator_assign(A04_79c0_S* dst, A04_79c0_S* src)
{
    dst->Point_x = src->Point_x;
    dst->Point_y = src->Point_y;
    dst->Point_z = src->Point_z;
    dst->pSpace = src->pSpace;
    return dst;
}

// @f4 0x1400079e0  gamebryo/corelibs/nimain/NiPoint3.h:63
struct A04_79e0_S {
    float x;
    float y;
    float z;
};

A04_79e0_S* NiPoint3_operator_assign(A04_79e0_S* dst, A04_79e0_S* arOther)
{
    dst->x = arOther->x;
    dst->y = arOther->y;
    dst->z = arOther->z;
    return dst;
}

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

// @f4 0x140007b50  shared/ai/BGSAIWorldLocationCell.h:56
namespace ns_BGSAIWorldLocationInteriorCell_GetLocationCoord {
struct BGSAIWorldLocationInteriorCell
{
    uint8_t unk00[0x10];
    unsigned char Point[0xc]; // 0x10
};

// Returns the address of the member at offset 0x10.
uint8_t* BGSAIWorldLocationInteriorCell_GetLocationCoord(BGSAIWorldLocationInteriorCell* object)
{
    return object->Point;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetLocationCoord

// @f4 0x140007b60  shared/ai/BGSAIWorldLocationCell.h:55
float BGSAIWorldLocationInteriorCell_GetOrientation()
{
    return 1.0f;
}

// @f4 0x140007b70  shared/ai/BGSAIWorldLocationCell.h:57
namespace ns_BGSAIWorldLocationInteriorCell_GetParentCell {
struct BGSAIWorldLocationInteriorCell
{
    uint8_t unk00[0x8];
    uint64_t pCell; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSAIWorldLocationInteriorCell_GetParentCell(const BGSAIWorldLocationInteriorCell* object)
{
    return object->pCell;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetParentCell

// @f4 0x140007b80  shared/ai/BGSAIWorldLocationCell.h:62
namespace ns_BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance {
float BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance()
{
    return 3.402823466e+38f;
}
}   // namespace ns_BGSAIWorldLocationInteriorCell_GetPathingOrientAtEndTolerance

// @f4 0x140007b90  shared/ai/BGSAIWorldLocationCell.h:61
// Always answers false.
bool BGSAIWorldLocationInteriorCell_GetPathingShouldOrientAtEnd()
{
    return false;
}

// @f4 0x140007ba0  shared/ai/BGSAIWorldLocationCell.h:59
float BGSAIWorldLocationInteriorCell_GetRadius()
{
    return 2.2e+09f;
}

// @f4 0x140007bb0  shared/ai/BGSAIWorldLocationCell.h:58
int BGSAIWorldLocationInteriorCell_GetWorldSpace()
{
    return 0;
}

// @f4 0x140007bc0  shared/ai/BGSAIWorldLocationCell.h:60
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

// @f4 0x140007bd0  bscore/memorycontexttracker.h:67
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int etMemContextS_global;  // src: TLS template + 0x9c0


// AutoMemContext_Leave: publish the object's location index into thread-local storage.
void AutoMemContext::Leave()
{
    etMemContextS_global = iOldMemContext;
}

// @f4 0x140007bf0  game/savegame/buffers/BGSLoadGameBuffer.h:90
namespace ns_BGSLoadGameBuffer_LoadData_NiPoint3 {
class BGSLoadGameBuffer;
class NiPoint3;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, void*, int);

void BGSLoadGameBuffer_LoadData_NiPoint3(BGSLoadGameBuffer* apArg1, NiPoint3* apData, void* auiSize)
{
    BGSLoadGameBuffer_LoadDataEndian(apArg1, apData, auiSize, 4);
}
}   // namespace ns_BGSLoadGameBuffer_LoadData_NiPoint3

// @f4 0x140007c00  bscore/memorycontexttracker.h:45
namespace ns_QMemContext {
// Thread-local slot at TLS offset 0x9c0.
extern "C" __declspec(thread) int etMemContextS_global;  // src: TLS template + 0x9c0

// QMemContext: read the thread-local location index.
int QMemContext(void)
{
    return etMemContextS_global;
}
}   // namespace ns_QMemContext

// @f4 0x140007c20  shared/ai/BGSTypedItem.h:46
extern unsigned char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName[];

void* BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_QType()
{
    return BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName;
}

// @f4 0x140007c30  game/savegame/buffers/BGSSaveGameBuffer.h:94
// src: PDB 1.10.155 name BGSSaveGameBuffer::SaveData.
extern "C" {
void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);
void BGSSaveGameBuffer_SaveDataEndian(void* self, const void* source, uint32_t size,
                  uint32_t alignment, uint32_t flags);
}

// src: Fallout 4 1.10.163 disassembly
void BGSSaveGameBuffer_SaveData(layout::BGSSaveGameBuffer* self, const NiPoint3* apData, uint32_t auiSize,
                       uint32_t aiUnusuedMetaDataArg)
{
    if (auiSize == 12) {
        layout::BGSSaveGameBuffer* buffer = self;
        uint32_t& used = buffer->iBufferPosition;
        const uint32_t end = used + auiSize;
        const float x = apData->x;
        const float y = apData->y;
        const float z = apData->z;

        if (end > buffer->iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(self, end);

        float* destination = reinterpret_cast<float*>(
            reinterpret_cast<uint8_t*>(buffer->Buffer.pBuffer) + used);
        destination[0] = x;
        destination[1] = y;
        destination[2] = z;
        used = end;
    } else {
        BGSSaveGameBuffer_SaveDataEndian(self, apData, auiSize, 4, aiUnusuedMetaDataArg);
    }
}

// @f4 0x14299fdf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell

// @f4 0x14299fe00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSAIWorldLocationCell

// @f4 0x14299fe10  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSAIWorldLocationCell);
}

// @f4 0x14299fe20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSAIWorldLocationCell

// @f4 0x14299fe30  shared/ai/BGSTypedItem.h:57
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

// @f4 0x14299fe50  bsanimation/BSSubGraphDataTypes.h:71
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
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSAIWorldLocationCell()
{
}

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
extern unsigned char BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName[];
void BSFixedString_dtor(void*);

void atexit_BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName_BGSAIWorldLocationCell()
{
    BSFixedString_dtor(BGSTypedItem_BGSAIWorldLocationInteriorCell_BGSAIWorldLocation_TypeName);
}
