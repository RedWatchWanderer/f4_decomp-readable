// Functions of shared/misc/Workshop in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <float.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "havok_base.h"
#include "BSScrapArray.h"
#include <functional>
#include <stdint.h>
#include "MemoryManager.h"
#include <atomic>
#include "TESObjectREFR.h"
#include "BSTArray_inst.h"
#include <emmintrin.h>
#include <string.h>

// @f4 0x140235c90
namespace ns_BSTScatterTableBase_ConstIterator_ctor_BSTSet {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_BSTSet(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_BSTSet

// @f4 0x140235ca0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_BSTArray {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_BSTArray(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_BSTArray

// @f4 0x140235cb0
namespace ns_BSTScatterTableBase_ConstIterator_ctor_PowerUtils_GridConnection {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_ConstIterator_ctor_PowerUtils_GridConnection(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_ConstIterator_ctor_PowerUtils_GridConnection

// @f4 0x140235cc0
namespace ns_Workshop_DeletedItemInfo_ctor {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair* Workshop_DeletedItemInfo_ctor(int a_first, int a_second);
};

// Sets both values and returns the pair.
IntPair* IntPair::Workshop_DeletedItemInfo_ctor(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace ns_Workshop_DeletedItemInfo_ctor

// @f4 0x140235cd0
namespace ns_hknpCollisionFilter_FilterInput_ctor {
struct Object
{
	unsigned short u0;
	char pad02[0x2];
	unsigned int u4;
	unsigned __int64 u8;
};


Object* hknpCollisionFilter_FilterInput_ctor(Object* apThis)
{
	apThis->u0 = 0xffff;
	apThis->u4 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace ns_hknpCollisionFilter_FilterInput_ctor

// @f4 0x140235cf0
namespace ns_Workshop_FindMagnetismRefrenceAlongLook_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull; // the default value

struct Object
{
    Object* Workshop_FindMagnetismRefrenceAlongLook_ctor();

    uint32_t value; // 0x00
};

// Constructor: starts with the default value.
Object* Object::Workshop_FindMagnetismRefrenceAlongLook_ctor()
{
    value = BSUntypedPointerHandle_21_5_hNull;
    return this;
}
}   // namespace ns_Workshop_FindMagnetismRefrenceAlongLook_ctor

// @f4 0x140235d00
namespace ns_SplineUtils_FindOtherEndpointFunc_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
struct DefaultedRecord { uint32_t identifier; uint32_t value; uint32_t flags; };
DefaultedRecord *SplineUtils_FindOtherEndpointFunc_ctor(DefaultedRecord *record, const uint32_t *identifier) {
  record->identifier = *identifier; record->value = BSUntypedPointerHandle_21_5_hNull; uint32_t *f = &record->flags; *f = 0;
  return record;
}
}   // namespace ns_SplineUtils_FindOtherEndpointFunc_ctor

// @f4 0x140235d20
namespace ns_Workshop_ForwardCastCollector_ctor {
// addr: 0x140235d20
// src: public symbol name, PC_PDB_2019 0x140235d20 (Workshop::ForwardCastCollector::ForwardCastCollector, param arWorld)

extern void* hknpCollisionQueryCollector_vftable[];            // hknpCollisionQueryCollector vftable
extern void* hknpClosestHitCollector_vftable[];            // hknpClosestHitCollector vftable
extern void* Workshop_ForwardCastCollector_vftable[];            // Workshop::ForwardCastCollector vftable
extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;   // early out hit fraction reset value

struct hknpBSWorld;

struct hknpBodyInfo
{
    uint32_t bodyId[1];       // 0x00
    uint16_t shapeTag[1];     // 0x04
    uint32_t shapeKey;        // 0x08
    uint32_t filterInfo;      // 0x0c
    void* userData;           // 0x10
};

struct hknpCollisionResult
{
    __m128 position;                      // 0x00
    __m128 normal;                        // 0x10
    float fraction;                       // 0x20
    hknpBodyInfo queryBodyInfo; // 0x28
    hknpBodyInfo hitBodyInfo;   // 0x40
    void* hitResult;                      // 0x58

    void clear()
    {
        hitResult = 0;
        position = _mm_setzero_ps();
        fraction = 3.402820018375656e+38f;
        normal = _mm_setzero_ps();
        queryBodyInfo.bodyId[0] = 0x7fffffff;
        queryBodyInfo.shapeKey = 0xffffffff;
        queryBodyInfo.shapeTag[0] = 0xffff;
        queryBodyInfo.filterInfo = 0;
        queryBodyInfo.userData = 0;
        hitBodyInfo.bodyId[0] = 0x7fffffff;
        hitBodyInfo.shapeKey = 0xffffffff;
        hitBodyInfo.shapeTag[0] = 0xffff;
        hitBodyInfo.filterInfo = 0;
        hitBodyInfo.userData = 0;
    }
};

struct hkBool
{
    char value;

    hkBool& operator=(bool aValue)
    {
        value = aValue;
        return *this;
    }
};

struct LocalForwardCastCollector
{
    void* vftable;                              // 0x00
    uint32_t hints;                             // 0x08
    __m128 earlyOutHitFraction;                 // 0x10
    hknpCollisionResult hit;          // 0x20
    hkBool hasHit;                    // 0x80
    uint8_t pad81[0x90 - 0x81];
    const hknpBSWorld* pPhysicsWorld; // 0x90

    void reset()
    {
        earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
        hit.clear();
        hasHit = false;
    }

    LocalForwardCastCollector* Workshop_ForwardCastCollector_ctor(const hknpBSWorld& arWorld);
};

LocalForwardCastCollector* LocalForwardCastCollector::Workshop_ForwardCastCollector_ctor(const hknpBSWorld& arWorld)
{
    vftable = hknpCollisionQueryCollector_vftable;
    hints = 0;
    earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    vftable = hknpClosestHitCollector_vftable;
    hit.clear();
    reset();
    vftable = Workshop_ForwardCastCollector_vftable;
    pPhysicsWorld = &arWorld;
    return this;
}
}   // namespace ns_Workshop_ForwardCastCollector_ctor

// @f4 0x140235e10
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* SplineUtils_GatherDirectlyConnectedSplines_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::SplineUtils_GatherDirectlyConnectedSplines_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_ctor

// @f4 0x140235e80
namespace ns_Workshop_GroundInfo_ctor {
// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

class TESObjectREFR;

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct RefArray {
    RefArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

class NiPoint3 {
public:
    NiPoint3() {}

    float x;
    float y;
    float z;
};

struct hknpBodyId {
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}

    uint32_t m_serialAndIndex;
};

namespace Workshop {

struct GroundInfo {
    GroundInfo();

    RefArray SupportingRefsA;            // 00
    NiPoint3 ForwardClampPosWS;          // 18
    TESObjectREFR* pSettledRef;          // 28
    TESObjectREFR* pCeilingRef;          // 30
    float GroundHeight;                  // 38
    float GroundHeightAtCenter;          // 3C
    float CeilingHeight;                 // 40
    float DepthSunk;                     // 44
    float BoundHeight;                   // 48
    float BoundMaxZ;                     // 4C
    hknpBodyId SettledBody;              // 50
    hknpBodyId CeilingBody;              // 54
    bool SinkValid;                      // 58
    bool IsGround;                       // 59
    bool Unsupported;                    // 5A
    bool Intersects;                     // 5B
};

// src: PC_PDB_2019 0x140235e80
GroundInfo::GroundInfo()
    : pSettledRef(0), pCeilingRef(0), GroundHeight(-FLT_MAX), GroundHeightAtCenter(-FLT_MAX), CeilingHeight(-FLT_MAX),
      DepthSunk(-FLT_MAX), BoundHeight(0.0f), BoundMaxZ(0.0f), SinkValid(true), IsGround(false), Unsupported(false),
      Intersects(false)
{
}

}
}   // namespace ns_Workshop_GroundInfo_ctor

// @f4 0x140235ee0
namespace ns_Workshop_GroundIntersectCollector_ctor {
struct GroundIntersectCollector;

struct GroundIntersectCollector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    void* m98;
};

extern __m128 g_vectorfConstants_34_m128_f32_0;
extern unsigned char hknpCollisionQueryCollector_vftable[];
extern unsigned char hknpClosestHitCollector_vftable[];
extern unsigned char Workshop_GroundIntersectCollector_vftable[];

GroundIntersectCollector* Workshop_GroundIntersectCollector_ctor(GroundIntersectCollector* apThis, void* arWorld, void* apIgnore)
{
    apThis->m0 = hknpCollisionQueryCollector_vftable;
    apThis->m8 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    apThis->m0 = hknpClosestHitCollector_vftable;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = g_vectorfConstants_34_m128_f32_0;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m8)[0] |= 1;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = Workshop_GroundIntersectCollector_vftable;
    (&apThis->m98)[0] = apIgnore;
    return apThis;
}
}   // namespace ns_Workshop_GroundIntersectCollector_ctor

// @f4 0x140235fd0
namespace ns_ExamineConfirmMenu_ICallback_ctor {
struct Obj {
    void* m_vt;
    void* m_arg;
};

extern "C" char ExamineConfirmMenu_ICallback_vftable;
Obj* ExamineConfirmMenu_ICallback_ctor(Obj* self, void* v) { self->m_arg = v; self->m_vt = &ExamineConfirmMenu_ICallback_vftable; return self; }
}   // namespace ns_ExamineConfirmMenu_ICallback_ctor

// @f4 0x140235ff0
namespace ns_IMessageBoxCallback_ctor {
extern void* IMessageBoxCallback_vftable[];

void** IMessageBoxCallback_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = IMessageBoxCallback_vftable;
	return apThis;
}
}   // namespace ns_IMessageBoxCallback_ctor

// @f4 0x140236010
namespace ns_Workshop_IsLocationValidPrimitiveVisitor_ctor {
// src: reasoned name. Copies three words, clears two fields, nudges the float.
struct S
{
    int field00;        // 0x00
    int field04;        // 0x04
    float field08;      // 0x08
    int field0C;        // 0x0C
    unsigned char field10;  // 0x10
};

S* Workshop_IsLocationValidPrimitiveVisitor_ctor(S* self, S* src)
{
    int* counter = &self->field0C;
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    *counter = 0;
    self->field10 = 0;
    self->field08 += 3.0f;
    return self;
}
}   // namespace ns_Workshop_IsLocationValidPrimitiveVisitor_ctor

// @f4 0x140236050
namespace ns_Workshop_ItemScrappedEvent_ctor {
// Returns the object it is given, unchanged.
void* Workshop_ItemScrappedEvent_ctor(void* object)
{
    return object;
}
}   // namespace ns_Workshop_ItemScrappedEvent_ctor

// @f4 0x140236060
namespace ns_BSTObjectArena_Iterator_ctor_TESObjectREFR_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_TESObjectREFR_Page(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_TESObjectREFR_Page

// @f4 0x140236070
namespace ns_BSTObjectArena_Iterator_ctor_TESObjectREFR_32 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_TESObjectREFR_32(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_TESObjectREFR_32

// @f4 0x140236090
namespace ns_BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_Page(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_Page

// @f4 0x1402360a0
namespace ns_BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_32 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_32(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_bhkNPCollisionObject_32

// @f4 0x1402360c0
namespace ns_BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_Page(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_Page

// @f4 0x1402360d0
namespace ns_BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_32 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_32(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_PowerUtils_GridSaveLoadData_32

// @f4 0x1402360f0
namespace ns_BSTObjectArena_Iterator_ctor_hknpBodyId_Page {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTObjectArena_Iterator_ctor_hknpBodyId_Page(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_hknpBodyId_Page

// @f4 0x140236100
namespace ns_BSTObjectArena_Iterator_ctor_hknpBodyId_32 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* BSTObjectArena_Iterator_ctor_hknpBodyId_32(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_BSTObjectArena_Iterator_ctor_hknpBodyId_32

// @f4 0x140236120
namespace ns_BSTScatterTableBase_Iterator_ctor_BSTSet {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BSTScatterTableBase_Iterator_ctor_BSTSet(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BSTScatterTableBase_Iterator_ctor_BSTSet

// @f4 0x140236130
namespace ns_Workshop_MainStatusHandler_ctor {
namespace Workshop
{
    class MainStatusHandler
    {
    public:
        MainStatusHandler() {}
        virtual void unknown000();
    };
}

void MainStatus_RegisterForStageEvents(void* object);

Workshop::MainStatusHandler* Workshop_MainStatusHandler_ctor(Workshop::MainStatusHandler* object)
{
    object->MainStatusHandler::MainStatusHandler();
    MainStatus_RegisterForStageEvents(object);
    return object;
}
}   // namespace ns_Workshop_MainStatusHandler_ctor

// @f4 0x140236160
namespace ns_Workshop_MatchingConnectPoint_ctor {
void NiTransform_MakeIdentity(void* bounds);

struct BoundedValue
{
    uint32_t unk00;
    uint8_t unk04[0x1c];
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t unk34[0x0c];
    float unk40;
    float unk44;
};

BoundedValue* Workshop_MatchingConnectPoint_ctor(BoundedValue* self)
{
    uint8_t* bounds = (uint8_t*)self + 0x20;
    *(uint32_t*)(bounds - 0x20) = 0;
    *(uint32_t*)(bounds + 0x3c) = 0x3f800000;
    *(uint64_t*)(bounds - 0x18) = 0;
    *(uint64_t*)(bounds - 0x10) = 0;
    *(uint32_t*)(bounds + 0x40) = 0x7f7fffff;
    *(uint32_t*)(bounds + 0x44) = 0x7f7fffff;
    NiTransform_MakeIdentity(bounds);
    return self;
}
}   // namespace ns_Workshop_MatchingConnectPoint_ctor

// @f4 0x140236390
namespace ns_Workshop_PlacementItemData_ctor_TESObjectREFR {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
void BSTArrayBase_ctor(uint32_t* count);

struct RuntimeArray
{
    ArrayStorage storage;
    uint32_t count;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
    }
};

struct Reference;
struct ReferenceState;
void Workshop_PlacementItemData_Set(ReferenceState* state, Reference* reference);

struct ReferenceState
{
    uint32_t referenceId;
    RuntimeArray attachedObjects;
    RuntimeArray activeEffects;
    RuntimeArray pendingUpdates;
    void* attachment;

    ReferenceState* Workshop_PlacementItemData_ctor(Reference* reference);
};

ReferenceState* ReferenceState::Workshop_PlacementItemData_ctor(Reference* reference)
{
    referenceId = 0;
    attachedObjects.Initialize();
    activeEffects.Initialize();
    pendingUpdates.Initialize();
    attachment = 0;
    Workshop_PlacementItemData_Set(this, reference);
    return this;
}
}   // namespace ns_Workshop_PlacementItemData_ctor_TESObjectREFR

// @f4 0x140236410
namespace ns_Workshop_PlacementItemData_ctor {
// Workshop::PlacementItemData, from Workshop.cpp.  // src: PDB 1.10.155
namespace Workshop {

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void Workshop_PlacementItemData_Clear(struct PlacementItemData* self);

// A handle to the workshop object being placed.  src: PDB 1.10.155
struct PlacementItemHandle {
    PlacementItemHandle()
        : iBits(0)
    {
    }

    uint32_t iBits;
};

// One of the item's object arrays: the allocator block, then the element count.
struct PlacementItemArray {
    PlacementItemArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PlacementItemData {
    PlacementItemData();

    PlacementItemHandle hPlacementItem;
    PlacementItemArray DropProxyA;
    PlacementItemArray BodyA;
    PlacementItemArray SnapPointsA;
    void* spRecenterPoint;
};

PlacementItemData::PlacementItemData()
{
    spRecenterPoint = nullptr;
    Workshop_PlacementItemData_Clear(this);
}

}
}   // namespace ns_Workshop_PlacementItemData_ctor

// @f4 0x140236490
namespace ns_PowerUtils_PowerGrid_ctor {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_BSTSet;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace PowerUtils {
// The objects of a workshop joined by power wires.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class PowerGrid {
public:
    PowerGrid();

    BSTHashMap<&BSTScatterTableKernel_deadbeef_BSTSet> nodes;
    BSTArray generators;
    void* unknown48;
    BSTArray consumers;
    void* workshop;
};

// src: modding community (Buffout 4 PDB)
PowerGrid::PowerGrid() : workshop(0)
{
}
}
}   // namespace ns_PowerUtils_PowerGrid_ctor

// @f4 0x140236510
namespace ns_TESObjectREFR_RemoveItemData_ctor {
// The allocator that keeps a bounded array's first elements inside itself.  src: RTTI
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;

    union {
        uint32_t inlineEntries[InlineBytes / sizeof(uint32_t)];
        uint32_t* heapEntries;
    };

    uint32_t* Data()
    {
        return capacityAndFlags & 0x80000000u ? inlineEntries : heapEntries;
    }
};

typedef BSTSmallArrayHeapAllocator<16> IndexStorage;
typedef BSTArrayAllocatorFunctor<IndexStorage> IndexAllocatorFunctor;

void BSTArrayBase_ctor(BSTArrayBase* size);

// A selection over a range of element indices, with its small index array inline.
struct IndexSelection {
    IndexStorage storage;
    BSTArrayBase size;
    void* source;
    uint32_t first;
    uint32_t length;
    void* owner;
    void* filter;
    void* context;
};

// Fills in a selection and seeds its index array with the initial index.
IndexSelection* TESObjectREFR_RemoveItemData_ctor(IndexSelection* selection, void* source, uint32_t first, uint32_t length,
                             uint32_t initialIndex, void* owner, void* filter, void* context)
{
    selection->storage.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&selection->size);
    selection->source = source;
    selection->owner = owner;
    selection->filter = filter;
    selection->first = first;
    selection->length = length;
    selection->context = context;

    if (initialIndex != UINT32_MAX)
    {
        IndexAllocatorFunctor allocator(&selection->storage);
        uint32_t index = selection->size.AddUninitialized(
            allocator, selection->storage.capacityAndFlags & 0x7fffffffu, sizeof(initialIndex));
        if (index != UINT32_MAX)
            new (selection->storage.Data() + index) uint32_t(initialIndex);
    }
    return selection;
}
}   // namespace ns_TESObjectREFR_RemoveItemData_ctor

// @f4 0x1402365f0
namespace ns_Workshop_RequestRepairCallback_ctor {
class CallbackBase
{
public:
    CallbackBase() throw() : refCount(0) {}
    virtual ~CallbackBase() throw();

    uint32_t refCount;      // 0x08
};

struct Handle
{
    Handle() throw() : value(0) {}
    Handle(const Handle& other) throw() : value(other.value) {}
    Handle& operator=(const Handle& other) throw() { value = other.value; return *this; }
    uint32_t value;
};
class TESObjectREFR
{
public:
    Handle TESObjectREFR_GetHandle() throw();
};
namespace Workshop
{
    class RequestRepairCallback : public CallbackBase
    {
    public:
        RequestRepairCallback(TESObjectREFR* object, void* owner) throw();
        virtual ~RequestRepairCallback() throw();
        Handle handle;        // 0x10
        void* owner;            // 0x18
    };
    RequestRepairCallback::RequestRepairCallback(TESObjectREFR* object, void* ownerRef) throw()
    {
        handle = object->TESObjectREFR_GetHandle();
        owner = ownerRef;
    }
}
}   // namespace ns_Workshop_RequestRepairCallback_ctor

// @f4 0x140236640
namespace ns_Workshop_RequestScrapCallback_ctor {
struct Object;
struct Arg2;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned int u20;
	unsigned int u24;
	unsigned int u28;
	unsigned int u2c;
	unsigned int u30;
	unsigned int u34;
	unsigned int u38;
	char pad3c[0x4];
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};

extern void* Workshop_RequestScrapCallback_vftable[];
void TESObjectREFR_GetHandle(unsigned __int64, void*);

Object* Workshop_RequestScrapCallback_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3)
{
	apThis->u8 = 0;
	apThis->pVtable = Workshop_RequestScrapCallback_vftable;
	TESObjectREFR_GetHandle(auiArg1, &apThis->k10);
	unsigned int v0 = apArg2->u0;
	apThis->u18 = auiArg3;
	apThis->u20 = v0;
	apThis->u24 = apArg2->u4;
	apThis->u28 = apArg2->u8;
	apThis->u2c = apArg2->uc;
	apThis->u30 = apArg2->u10;
	apThis->u34 = apArg2->u14;
	apThis->u38 = apArg2->u18;
	apThis->u40 = apArg2->u20;
	apThis->u48 = apArg2->u28;
	return apThis;
}
}   // namespace ns_Workshop_RequestScrapCallback_ctor

// @f4 0x1402366d0
namespace ns_Workshop_RequestStoreCallback_ctor {
struct Handle {
  uint64_t value;
};

struct SmartPtr {
  uint64_t value;
};

extern const uint32_t *TESObjectREFR_GetHandle(void *ref, Handle &buffer);
bool ResolveHandle(const uint32_t *handle, SmartPtr &out);

struct RequestData {
  uint32_t a;
  uint32_t b;
  uint32_t c;
  uint32_t d;
  uint32_t e;
  uint32_t f;
  uint32_t g;
  uint64_t h;
  uint64_t i;
};

struct RequestStoreBase {
  uint32_t status;
  RequestStoreBase() : status(0) {}
};

namespace Workshop {

// src: RTTI
class RequestStoreCallback : public RequestStoreBase {
public:
  virtual ~RequestStoreCallback();

  RequestStoreCallback(void *ref, const RequestData *source);

private:
  SmartPtr smart;
  RequestData data;
};

RequestStoreCallback::RequestStoreCallback(void *ref, const RequestData *source)
{
  Handle buffer;
  const uint32_t *handle = TESObjectREFR_GetHandle(ref, buffer);
  smart.value = 0;
  ResolveHandle(handle, smart);
  data.a = source->a;
  data.b = source->b;
  data.c = source->c;
  data.d = source->d;
  data.e = source->e;
  data.f = source->f;
  data.g = source->g;
  data.h = source->h;
  data.i = source->i;
}

} // namespace Workshop
}   // namespace ns_Workshop_RequestStoreCallback_ctor

// @f4 0x1402367f0
namespace ns_Workshop_WorkshopMenuNode_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace Workshop {
// One entry of the workshop build menu.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class WorkshopMenuNode {
public:
    WorkshopMenuNode();

    void* form;
    void* recipe;
    BSTArray children;
    void* parent;
    void* keyword;
    void* filter;
    int32_t row;
    uint32_t column;
    bool selected;
};

// src: modding community (Buffout 4 PDB)
WorkshopMenuNode::WorkshopMenuNode() : form(0), recipe(0), parent(0), keyword(0), filter(0), row(-1), column(0), selected(false)
{
}
}
}   // namespace ns_Workshop_WorkshopMenuNode_ctor

// @f4 0x140236a60
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpBody_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    hkReferencedObject(const hkReferencedObject&) : m_memSizeAndRefCount(0xffff0001) {}

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
struct hkVector4f {
    __m128 m_quad;
};
// A rotation.  src: modding community (Buffout 4 PDB)
struct hkQuaternionf {
    hkVector4f m_vec;
};
class hknpShape;
// A rotation matrix as three columns.  src: modding community (Buffout 4 PDB)
struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};
// A rotation and a translation.  src: modding community (Buffout 4 PDB)
struct hkTransformf {
    // Loads all four columns before storing them.  src: reasoned
    HK_FORCE_INLINE hkTransformf(const hkTransformf& t)
    {
        const __m128 c0 = t.m_rotation.m_col0.m_quad;
        const __m128 c1 = t.m_rotation.m_col1.m_quad;
        const __m128 c2 = t.m_rotation.m_col2.m_quad;
        const __m128 c3 = t.m_translation.m_quad;
        m_rotation.m_col0.m_quad = c0;
        m_rotation.m_col1.m_quad = c1;
        m_rotation.m_col2.m_quad = c2;
        m_translation.m_quad = c3;
    }
    hkRotationf m_rotation;
    hkVector4f m_translation;
};
// A box in 16-bit integer coordinates.  src: modding community (Havok headers)
struct hkAabb16 {
    // Copies the box as one 16-byte block.  src: reasoned
    HK_FORCE_INLINE hkAabb16(const hkAabb16& other) { _mm_storeu_ps(reinterpret_cast<float*>(this), _mm_load_ps(reinterpret_cast<const float*>(&other))); }
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
// A 16-bit float.  src: modding community (Havok headers)
struct hkHalf {
    short m_value;
};
// A unit vector packed into N 16-bit values.  src: modding community (Havok headers)
template <int N>
struct hkPackedUnitVector {
    unsigned short m_vec[N];
};
// Havok's bit flags stored in a smaller integer.  src: modding community (Havok headers)
template <typename BITS, typename STORAGE>
struct hkFlags {
    STORAGE m_storage;
};
// Small id types of the physics system.  src: PC_PDB_2019 (type names); layouts src: reasoned
struct hknpCollisionFlags {
    unsigned int m_storage;
};
struct hknpBodyId {
    unsigned int m_serialAndIndex;
};
struct hknpMotionId {
    unsigned int m_value;
};
struct hknpMaterialId {
    unsigned short m_value;
};
struct hknpBodyQualityId {
    unsigned char m_value;
};

// A rigid body of the physics world.  src: PC_PDB_2019 (class name, field names and types of 0x140236a60)
class hknpBody {
public:
    enum SpuFlagsEnum { FORCE_NARROW_PHASE_PPU = 1 };

    // The game's copy is the one the compiler writes: every member in order.  src: PC_PDB_2019 0x140236a60
    hknpBody(const hknpBody& other);

    hkTransformf m_transform;                                  // +00
    hknpCollisionFlags m_flags;                                // +40
    unsigned int m_collisionFilterInfo;                        // +44
    const hknpShape* m_shape;                                  // +48
    hkAabb16 m_aabb;                                           // +50
    hknpBodyId m_id;                                           // +60
    hknpBodyId m_nextAttachedBodyId;                           // +64
    hknpMotionId m_motionId;                                   // +68
    unsigned int m_broadPhaseId;                               // +6C
    hknpMaterialId m_materialId;                               // +70
    hknpBodyQualityId m_qualityId;                             // +72
    unsigned char m_timAngle;                                  // +73
    unsigned short m_maxTimDistance;                           // +74
    unsigned short m_maxContactDistance;                       // +76
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;   // +78
    hkHalf m_radiusOfComCenteredBoundingSphere;                // +7C
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;           // +7E
    unsigned char m_shapeSizeDiv16;                            // +7F
    hkPackedUnitVector<4> m_motionToBodyRotation;              // +80
    unsigned __int64 m_userData;                               // +88
};

// src: PC_PDB_2019 0x140236a60
hknpBody::hknpBody(const hknpBody& other) :
    m_transform(other.m_transform), m_flags(other.m_flags), m_collisionFilterInfo(other.m_collisionFilterInfo),
    m_shape(other.m_shape), m_aabb(other.m_aabb), m_id(other.m_id), m_nextAttachedBodyId(other.m_nextAttachedBodyId),
    m_motionId(other.m_motionId), m_broadPhaseId(other.m_broadPhaseId), m_materialId(other.m_materialId),
    m_qualityId(other.m_qualityId), m_timAngle(other.m_timAngle), m_maxTimDistance(other.m_maxTimDistance),
    m_maxContactDistance(other.m_maxContactDistance),
    m_indexIntoActiveListOrDeactivatedIslandId(other.m_indexIntoActiveListOrDeactivatedIslandId),
    m_radiusOfComCenteredBoundingSphere(other.m_radiusOfComCenteredBoundingSphere), m_spuFlags(other.m_spuFlags),
    m_shapeSizeDiv16(other.m_shapeSizeDiv16), m_motionToBodyRotation(other.m_motionToBodyRotation),
    m_userData(other.m_userData)
{
}
}   // namespace ns_hknpBody_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x140236b20
namespace ns_hknpCapsuleShape_ctor_hkVector4f {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpCapsuleShape@@IEAA@AEBVhkVector4f@@0M@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkRelArray;
class hkRefCountedProperties;
class hkcdVertex;
class hknpCapsuleShape;
struct hknpCollisionDispatchType;
class hknpConvexPolytopeShape;
class hknpConvexShape;
class hknpShape;
template<class T0> class hkRelArray
{
public:
	unsigned short m_size;
	unsigned short m_offset;
};
class hkcdVertex : public hkVector4f
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	unsigned char m_numShapeKeyBits;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
class hknpConvexShape : public hknpShape
{
public:
	hkRelArray<hkcdVertex> m_vertices;
	unsigned char pad_0034[0xc];
};
class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
	struct Face;
	struct Face
	{
		unsigned short m_firstIndex;
		unsigned char m_numIndices;
		unsigned char m_minHalfAngle;
	};
	hkRelArray<hkVector4f> m_planes;
	hkRelArray<hknpConvexPolytopeShape::Face> m_faces;
	hknpConvexPolytopeShape(float radius) throw()
	{
		m_convexRadius = radius;
		m_properties = 0;
		m_userData = 0;
		m_vertices.m_offset = 64;
		m_numShapeKeyBits = 0;
		m_dispatchType = (hknpCollisionDispatchType::Enum)1;
		m_planes.m_size = 8;
		m_planes.m_offset = 176;
		m_flags = 0x103;
		m_vertices.m_size = 8;
		m_faces.m_size = 6;
		m_faces.m_offset = 300;
		m_indices.m_size = 24;
		m_indices.m_offset = 328;
	}
	hkRelArray<unsigned char> m_indices;
};
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
public:
protected:
	hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw();
	void init(hkVector4f const & a, hkVector4f const & b);
public:
	hkVector4f m_a;
	hkVector4f m_b;
};
hknpCapsuleShape::hknpCapsuleShape(hkVector4f const & posA, hkVector4f const & posB, float radius) throw()
	: hknpConvexPolytopeShape(radius)
{
	init(posA, posB);
}
}   // namespace ns_hknpCapsuleShape_ctor_hkVector4f

// @f4 0x140236b90
namespace ns_Workshop_hknpCheckShelterHitsCollector_ctor {
// addr: 0x140236b90
// src: public symbol name, PC_PDB_2019 0x140236b90

extern void* hknpCollisionQueryCollector_vftable[];             // hknpCollisionQueryCollector vftable
extern void* hknpAllHitsCollector_vftable[];             // hknpAllHitsCollector vftable
extern void* Workshop_hknpCheckShelterHitsCollector_vftable[];             // Workshop::hknpCheckShelterHitsCollector vftable
extern "C" const __m128 g_vectorfConstants_34_m128_f32_0;    // early out hit fraction reset value

extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, unsigned int bytes);

struct BodyInfo
{
    uint32_t bodyId;      // 0x00
    uint16_t shapeTag;    // 0x04
    uint32_t shapeKey;    // 0x08
    uint32_t filterInfo;  // 0x0c
    void* userData;       // 0x10
};

struct Hit
{
    __m128 position;                    // 0x00
    __m128 normal;                      // 0x10
    float fraction;                     // 0x20
    BodyInfo queryBodyInfo;   // 0x28
    BodyInfo hitBodyInfo;     // 0x40
    void* hitResult;                    // 0x58
};

struct ScrapSet
{
    void* arena;         // 0x00
    uint32_t count;      // 0x08
    uint32_t entrySize;  // 0x0c
    void* nodes;         // 0x10
    void* root;          // 0x18
};

struct Collector
{
    void* vftable;                             // 0x000
    uint32_t hints;                            // 0x008
    uint8_t pad0c[0x10 - 0x0c];                // 0x00c
    __m128 earlyOutHitFraction;                // 0x010
    Hit* hits;                       // 0x020
    uint32_t hitCount;                         // 0x028
    uint32_t capacityAndFlags;                 // 0x02c
    Hit inlineHits[10];              // 0x030
    ScrapSet visited;                // 0x3f0
};

Collector* Workshop_hknpCheckShelterHitsCollector_ctor(Collector* self)
{
    self->vftable = hknpCollisionQueryCollector_vftable;
    ((uint32_t*)self)[2] = 0;
    self->earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    self->vftable = hknpAllHitsCollector_vftable;
    self->hitCount = 0;
    Hit* hits = self->inlineHits;
    self->hits = hits;
    self->capacityAndFlags = 0x8000000a;
    Hit* hit = hits;
    for (int i = 9; i >= 0; --i)
    {
        hit->hitResult = 0;
        hit->position = _mm_setzero_ps();
        hit->normal = _mm_setzero_ps();
        hit->fraction = 3.402820018375656e+38f;
        hit->queryBodyInfo.bodyId = 0x7fffffff;
        hit->queryBodyInfo.shapeKey = 0xffffffff;
        hit->queryBodyInfo.shapeTag = 0xffff;
        hit->queryBodyInfo.filterInfo = 0;
        hit->queryBodyInfo.userData = 0;
        hit->hitBodyInfo.bodyId = 0x7fffffff;
        hit->hitBodyInfo.shapeKey = 0xffffffff;
        hit->hitBodyInfo.shapeTag = 0xffff;
        hit->hitBodyInfo.filterInfo = 0;
        hit->hitBodyInfo.userData = 0;
        ++hit;
    }
    self->earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
    ((uint32_t*)self)[10] = 0;
    self->vftable = Workshop_hknpCheckShelterHitsCollector_vftable;
    ScrapSet* visited = &self->visited;
    BSTObjectArenaScrapAllocBase_ctor(visited);
    visited->count = 0;
    visited->entrySize = 8;
    visited->nodes = 0;
    visited->root = 0;
    void* block = BSTObjectArenaScrapAlloc_Allocate(visited, 0x80);
    ((uint32_t*)block)[0x68 / 4] = 0;
    ((uint64_t*)block)[0x20 / 8] = 0;
    visited->nodes = block;
    return self;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_ctor

// @f4 0x140236ca0
namespace ns_Workshop_hknpClosestConnectPointCollector_ctor {
struct NiMatrix3 {
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const throw();
    float entry[3][4];
};

struct NiTransform {
    NiTransform() throw() : m_fScale(1.0f) {}
    void MakeIdentity() throw();

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class TESObjectREFR;
class bhkWorld;

class hknpUniqueBodyIdHitCollector {
public:
    hknpUniqueBodyIdHitCollector() throw();
    virtual ~hknpUniqueBodyIdHitCollector();
    char base_data[1016];
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;

namespace Workshop {

struct MatchingConnectPoint;

// Stand-in for BSTArray<MatchingConnectPoint*, BSTArrayHeapAllocator>.
struct ConnectPointArray {
    ConnectPointArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    uint32_t reserved[3];
};

struct MatchingConnectPoint {
    MatchingConnectPoint() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        fDistanceSquared = 3.402823466e+38f;
        pParent = 0;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

struct MatchingConnectPointA {
    MatchingConnectPointA() throw()
        : uiIndex(0)
    {
        (&pConnectPoint)[0] = 0;
        pParent = 0;
        fDistanceSquared = 3.402823466e+38f;
        fZRotateDifference = 3.402823466e+38f;
        Transform.MakeIdentity();
    }

    unsigned int uiIndex;
    void* pConnectPoint;
    void* pParent;
    void* pReserved;
    NiTransform Transform;
    float fDistanceSquared;
    float fZRotateDifference;
    char pad[8];
};

class hknpClosestConnectPointCollector : public hknpUniqueBodyIdHitCollector {
public:
    hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw();

    const NiTransform& DetectTransfWS;
    NiPoint3 kParentConnectPointLocation;
    const bhkWorld& rWorld;
    ConnectPointArray CandidatesA;
    MatchingConnectPointA ClosestConnectPoint;
    MatchingConnectPoint SmallestZRotationConnectPoint;
    NiTransform ClosestSnapPointTransf;
    void* spParentConnectPoint;
    const TESObjectREFR* pWorkshopItem;
    unsigned int uiRejectedReferences;
    unsigned int uiMatchingReferences;
    float fRadiusSquared;
    float fWorkshopItemZRotate;
};

// src: PC_PDB_2019 0x140236ca0
hknpClosestConnectPointCollector::hknpClosestConnectPointCollector(const TESObjectREFR* apWorkshopItem, float afRadius, const NiTransform& arDetectTransfWS, const bhkWorld& arWorld) throw()
    : DetectTransfWS(arDetectTransfWS), rWorld(arWorld), spParentConnectPoint(0), pWorkshopItem(apWorkshopItem),
      uiRejectedReferences(0), uiMatchingReferences(0), fRadiusSquared(0)
{
    (&fRadiusSquared)[0] = afRadius * afRadius;
    (&kParentConnectPointLocation.x)[0] = NiPoint3_ZERO;
    (&kParentConnectPointLocation.x)[1] = NiPoint3_ZERO_y;
    (&kParentConnectPointLocation.x)[2] = NiPoint3_ZERO_z;
    NiPoint3 krefrCurrentRotate;
    DetectTransfWS.m_Rotate.ToEulerAnglesZXY(krefrCurrentRotate.z, krefrCurrentRotate.x, krefrCurrentRotate.y);
    fWorkshopItemZRotate = krefrCurrentRotate.z;
}

}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_ctor

// @f4 0x140236e50
namespace ns_hknpCollisionQueryDispatcher_ctor {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShape;
class hknpCollisionQueryCollector;

typedef void ClosestPointsFunc(hknpCollisionQueryContext *, const hknpClosestPointsQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *);
typedef void ShapeCastFunc(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
    const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
    const hknpShapeQueryInfo &, const hkTransformf &, bool, hknpCollisionQueryCollector *,
    hknpCollisionQueryCollector *);

extern ClosestPointsFunc notImplementedClosestPoints_Workshop;
extern ClosestPointsFunc nopClosestPoints_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsConvex_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsExternMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsStaticCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsDynamicCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_convexVsHeightField_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_externMeshVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop;
extern ClosestPointsFunc hknpClosestPointFuncs_compoundVsCompound_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapMaskedShapeClosestPointsFunc_2_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapLodShapeClosestPointsFunc_2_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_0_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_1_Workshop;
extern ClosestPointsFunc unwrapScaledConvexShapeClosestPointsFunc_2_Workshop;

extern ShapeCastFunc notImplementedShapeCast_Workshop;
extern ShapeCastFunc nopShapeCast_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeConvex_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop;
extern ShapeCastFunc hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapMaskedShapeShapeCastFunc_2_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapLodShapeShapeCastFunc_2_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_0_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_1_Workshop;
extern ShapeCastFunc unwrapScaledConvexShapeShapeCastFunc_2_Workshop;

namespace hknpShapeType {
enum Enum {
  CONVEX, CONVEX_POLYTOPE, SPHERE, CAPSULE, TRIANGLE,
  COMPRESSED_MESH, EXTERN_MESH, STATIC_COMPOUND, DYNAMIC_COMPOUND,
  HEIGHT_FIELD, COMPRESSED_HEIGHT_FIELD, SCALED_CONVEX,
  MASKED_FIRST, MASKED_LAST, LOD, EMPTY, USER_FIRST, USER_LAST = 19, COUNT
};
}

class hknpCollisionQueryDispatcherBase {
protected:
  enum BaseType {
    EMPTY, CONVEX, MESH, EXTERN, STATIC, DYNAMIC, HEIGHT, LOD, MASKED, SCALED, USER, COUNT
  };

  static __forceinline BaseType getBaseType(int shapeType) {
    switch (shapeType) {
    case hknpShapeType::EMPTY: return EMPTY;
    case hknpShapeType::CONVEX:
    case hknpShapeType::CONVEX_POLYTOPE:
    case hknpShapeType::SPHERE:
    case hknpShapeType::CAPSULE:
    case hknpShapeType::TRIANGLE: return CONVEX;
    case hknpShapeType::COMPRESSED_MESH: return MESH;
    case hknpShapeType::EXTERN_MESH: return EXTERN;
    case hknpShapeType::STATIC_COMPOUND: return STATIC;
    case hknpShapeType::DYNAMIC_COMPOUND: return DYNAMIC;
    case hknpShapeType::HEIGHT_FIELD:
    case hknpShapeType::COMPRESSED_HEIGHT_FIELD: return HEIGHT;
    case hknpShapeType::USER_FIRST:
    case hknpShapeType::USER_FIRST + 1:
    case hknpShapeType::USER_FIRST + 2:
    case hknpShapeType::USER_LAST: return USER;
    case hknpShapeType::LOD: return LOD;
    case hknpShapeType::MASKED_FIRST:
    case hknpShapeType::MASKED_LAST: return MASKED;
    case hknpShapeType::SCALED_CONVEX: return SCALED;
    default: return COUNT;
    }
  }

  static const unsigned defaultShapeMask = ~0u;

  template <class Func> struct DispatchTable {
    Func m_functions[COUNT][COUNT];

    void set(int queryType, int targetType, Func func, unsigned mask) {
      const unsigned required = (1 << queryType) | (1 << targetType);
      if ((mask & required) == required)
        m_functions[queryType][targetType] = func;
    }

    void init(Func unsupported, Func empty) {
      for (int i = 0; i < COUNT; ++i) {
        for (int j = 0; j < COUNT; ++j)
          set(i, j, unsupported, defaultShapeMask);
        set(i, EMPTY, empty, defaultShapeMask);
        set(EMPTY, i, empty, defaultShapeMask);
      }
    }
  };

  BaseType m_baseTypeMap[hknpShapeType::COUNT];
  DispatchTable<ClosestPointsFunc *> m_closestPointsDispatchTable;
  DispatchTable<ShapeCastFunc *> m_shapeCastDispatchTable;
};

class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase {
public:
  explicit hknpCollisionQueryDispatcher(unsigned shapeMask);
};

// src: PC_PDB_2019 0x140236e50
hknpCollisionQueryDispatcher::hknpCollisionQueryDispatcher(unsigned shapeMask) {
  for (int i = 0; i < hknpShapeType::COUNT; ++i)
    m_baseTypeMap[i] = getBaseType(i);

  DispatchTable<ClosestPointsFunc *> &closest = m_closestPointsDispatchTable;
  closest.init(notImplementedClosestPoints_Workshop, nopClosestPoints_Workshop);
  closest.set(CONVEX, CONVEX, hknpClosestPointFuncs_convexVsConvex_Workshop, shapeMask);
  closest.set(CONVEX, MESH, hknpClosestPointFuncs_convexVsCompressedMesh_Workshop, shapeMask);
  closest.set(MESH, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_convexVsCompressedMesh_Workshop, shapeMask);
  closest.set(CONVEX, EXTERN, hknpClosestPointFuncs_convexVsExternMesh_Workshop, shapeMask);
  closest.set(EXTERN, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_convexVsExternMesh_Workshop, shapeMask);
  closest.set(CONVEX, STATIC, hknpClosestPointFuncs_convexVsStaticCompound_Workshop, shapeMask);
  closest.set(STATIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_convexVsStaticCompound_Workshop, shapeMask);
  closest.set(CONVEX, DYNAMIC, hknpClosestPointFuncs_convexVsDynamicCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_convexVsDynamicCompound_Workshop, shapeMask);
  closest.set(CONVEX, HEIGHT, hknpClosestPointFuncs_convexVsHeightField_Workshop, shapeMask);
  closest.set(HEIGHT, CONVEX, hknpClosestPointFuncs_getClosestPointsFlipped_convexVsHeightField_Workshop, shapeMask);
  closest.set(MESH, MESH, hknpClosestPointFuncs_compressedMeshVsCompressedMesh_Workshop, shapeMask);
  closest.set(HEIGHT, MESH, hknpClosestPointFuncs_heightFieldVsCompressedMesh_Workshop, shapeMask);
  closest.set(MESH, HEIGHT, hknpClosestPointFuncs_getClosestPointsFlipped_heightFieldVsCompressedMesh_Workshop, shapeMask);
  closest.set(HEIGHT, HEIGHT, hknpClosestPointFuncs_heightFieldVsHeightfield_Workshop, shapeMask);
  closest.set(EXTERN, EXTERN, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(EXTERN, MESH, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(MESH, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop, shapeMask);
  closest.set(EXTERN, HEIGHT, hknpClosestPointFuncs_externMeshVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, EXTERN, hknpClosestPointFuncs_getClosestPointsFlipped_externMeshVsShape_Workshop, shapeMask);
  closest.set(STATIC, MESH, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(MESH, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);
  closest.set(STATIC, EXTERN, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(EXTERN, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);
  closest.set(STATIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, STATIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);
  closest.set(STATIC, STATIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(STATIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, MESH, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(MESH, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);
  closest.set(DYNAMIC, EXTERN, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(EXTERN, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);
  closest.set(DYNAMIC, STATIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, DYNAMIC, hknpClosestPointFuncs_compoundVsCompound_Workshop, shapeMask);
  closest.set(DYNAMIC, HEIGHT, hknpClosestPointFuncs_compoundVsShape_Workshop, shapeMask);
  closest.set(HEIGHT, DYNAMIC, hknpClosestPointFuncs_getClosestPointsFlipped_compoundVsShape_Workshop, shapeMask);

  for (int i = 0; i < COUNT; ++i) {
    closest.set(MASKED, i, unwrapMaskedShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, MASKED, unwrapMaskedShapeClosestPointsFunc_1_Workshop, shapeMask);
    closest.set(LOD, i, unwrapLodShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, LOD, unwrapLodShapeClosestPointsFunc_1_Workshop, shapeMask);
    closest.set(SCALED, i, unwrapScaledConvexShapeClosestPointsFunc_0_Workshop, shapeMask);
    closest.set(i, SCALED, unwrapScaledConvexShapeClosestPointsFunc_1_Workshop, shapeMask);
  }
  closest.set(MASKED, MASKED, unwrapMaskedShapeClosestPointsFunc_2_Workshop, shapeMask);
  closest.set(LOD, LOD, unwrapLodShapeClosestPointsFunc_2_Workshop, shapeMask);
  closest.set(SCALED, SCALED, unwrapScaledConvexShapeClosestPointsFunc_2_Workshop, shapeMask);

  DispatchTable<ShapeCastFunc *> &casts = m_shapeCastDispatchTable;
  casts.init(notImplementedShapeCast_Workshop, nopShapeCast_Workshop);
  casts.set(CONVEX, CONVEX, hknpCastShapeFuncs_castShapeConvex_Workshop, shapeMask);
  if (shapeMask & (1 << HEIGHT)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(HEIGHT, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_hknpHeightFieldShape_Workshop, shapeMask);
      casts.set(i, HEIGHT, hknpCastShapeFuncs_castShapeFunc_hknpHeightFieldShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << MESH)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(MESH, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_hknpCompressedMeshShape_Workshop, shapeMask);
      casts.set(i, MESH, hknpCastShapeFuncs_castShapeFunc_hknpCompressedMeshShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << EXTERN)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(EXTERN, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_hknpExternMeshShape_Workshop, shapeMask);
      casts.set(i, EXTERN, hknpCastShapeFuncs_castShapeFunc_hknpExternMeshShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << STATIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(STATIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_hknpStaticCompoundShape_Workshop, shapeMask);
      casts.set(i, STATIC, hknpCastShapeFuncs_castShapeFunc_hknpStaticCompoundShape_Workshop, shapeMask);
    }
  }
  if (shapeMask & (1 << DYNAMIC)) {
    for (int i = 0; i < USER; ++i) {
      if (i == CONVEX)
        casts.set(DYNAMIC, CONVEX, hknpCastShapeFuncs_shapeCastFlipped_hknpDynamicCompoundShape_Workshop, shapeMask);
      casts.set(i, DYNAMIC, hknpCastShapeFuncs_castShapeFunc_hknpDynamicCompoundShape_Workshop, shapeMask);
    }
  }

  for (int i = 0; i < COUNT; ++i) {
    casts.set(MASKED, i, unwrapMaskedShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, MASKED, unwrapMaskedShapeShapeCastFunc_1_Workshop, shapeMask);
    casts.set(LOD, i, unwrapLodShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, LOD, unwrapLodShapeShapeCastFunc_1_Workshop, shapeMask);
    casts.set(SCALED, i, unwrapScaledConvexShapeShapeCastFunc_0_Workshop, shapeMask);
    casts.set(i, SCALED, unwrapScaledConvexShapeShapeCastFunc_1_Workshop, shapeMask);
  }
  casts.set(MASKED, MASKED, unwrapMaskedShapeShapeCastFunc_2_Workshop, shapeMask);
  casts.set(LOD, LOD, unwrapLodShapeShapeCastFunc_2_Workshop, shapeMask);
  casts.set(SCALED, SCALED, unwrapScaledConvexShapeShapeCastFunc_2_Workshop, shapeMask);
}
}   // namespace ns_hknpCollisionQueryDispatcher_ctor

// @f4 0x140237840
namespace ns_Workshop_hknpCountIntersectingRefsCollector_ctor {
class TESObjectREFR;
class bhkWorld;

namespace BSConnectPoint
{
    class Parent
    {
    public:
        volatile long uiRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(&arOther.pPtr->uiRefCount);
    }
    T* pPtr;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase() throw();
    char pad00[8];
};

class BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
public:
    void* Allocate(unsigned int auiSize) const;
};

template <class T, class A, unsigned int N>
class BSTObjectArena;

template <class T>
class BSTScrapSet
{
public:
    struct Node
    {
        char pad00[0x30];
        void* pChild;           // 0x30
        char pad38[0x30];
        unsigned int uiCount;   // 0x68
        char pad6c[0x14];
    };

    BSTScrapSet() throw()
    {
        uiSize = 0;
        uiCapacity = 6;
        pRoot = 0;
        pAvail = 0;
        Node* node = static_cast<Node*>(alloc.Allocate(0x80));
        node->uiCount = 0;
        node->pChild = 0;
        pRoot = node;
    }

    BSTObjectArenaScrapAlloc alloc;     // 0x00
    unsigned int uiSize;                // 0x08
    unsigned int uiCapacity;            // 0x0c
    Node* pRoot;                        // 0x10
    Node* pAvail;                       // 0x18
};

class hknpUniqueBodyIdHitCollector
{
public:
    hknpUniqueBodyIdHitCollector() throw();
    virtual ~hknpUniqueBodyIdHitCollector();
    char pad08[0x400 - 8];
};

struct hknpBodyId
{
    hknpBodyId() throw() : value(0x7fffffff) {}
    unsigned int value;
};

namespace Workshop
{
    class hknpCountIntersectingRefsCollector : public hknpUniqueBodyIdHitCollector
    {
    public:
        hknpCountIntersectingRefsCollector(const TESObjectREFR* apWorkshopItem, const TESObjectREFR* apExcludedReference, const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint, const bhkWorld& arWorld, BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arSkippedRefsA);
        virtual ~hknpCountIntersectingRefsCollector();

        hknpBodyId IgnoreBody;                                                     // 0x400
        BSTScrapSet<TESObjectREFR*> InspectedRefrSet;                       // 0x408
        BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>* pSkippedRefsA;    // 0x428
        BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> spSnappedToPoint;   // 0x430
        const TESObjectREFR* pWorkshopItem;                                 // 0x438
        const TESObjectREFR* pExcludedReference;                            // 0x440
        const bhkWorld* rWorld;                                             // 0x448
        unsigned int uiCount;                                               // 0x450
    };
}

// src: PC_PDB_2019 0x140237840
Workshop::hknpCountIntersectingRefsCollector::hknpCountIntersectingRefsCollector(const TESObjectREFR* apWorkshopItem, const TESObjectREFR* apExcludedReference, const BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount>& arspSnappedToPoint, const bhkWorld& arWorld, BSTObjectArena<TESObjectREFR*, BSTObjectArenaScrapAlloc, 32>& arSkippedRefsA)
    : pSkippedRefsA(&arSkippedRefsA), spSnappedToPoint(arspSnappedToPoint), pWorkshopItem(apWorkshopItem), pExcludedReference(apExcludedReference), rWorld(&arWorld), uiCount(0)
{
}
}   // namespace ns_Workshop_hknpCountIntersectingRefsCollector_ctor

// @f4 0x140237980
namespace ns_hknpRayCastQuery_ctor_hkVector4f {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??0hknpRayCastQuery@@QEAA@AEBVhkVector4f@@0@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/misc/Workshop.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hkcdRay;
struct hkcdRayQueryFlags;
class hknpCollisionFilter;
struct hknpCollisionQuery;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hkcdRay
{
	void setEndPoints(hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32Parameter fraction)
	{
		hkVector4f dir;
		dir.setSub(end, start);
		hkVector4f d;
		d.setXYZ_W(dir, fraction);
		d.zeroIfTrue(d.equalZero());
		hkVector4f inv;
		inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
		inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
		m_direction = d;
		m_invDirection = inv;
		m_origin = start;
	}
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpQueryFilterData
{
	hknpQueryFilterData()
		: m_materialId(0xffff)
		, m_collisionFilterInfo(0)
		, m_userData(0)
	{}
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;
};
struct hknpCollisionQuery
{
	hknpCollisionQuery()
	{
		m_filter = 0;
		m_levelOfDetail = 0;
	}
	hkPadSpu<hknpCollisionFilter *> m_filter;
	hknpQueryFilterData m_filterData;
	unsigned char m_levelOfDetail;
};
struct hknpRayCastQuery : public hknpCollisionQuery
{
	hknpRayCastQuery(hkVector4f const & start, hkVector4f const & end);
	hkcdRay m_ray;
	hkFlags<hkcdRayQueryFlags::Enum,unsigned int> m_flags;
};
class hknpCollisionFilter : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpCollisionFilter::Type,unsigned char> m_type;
};
struct hknpMaterialIdBaseDiscriminant
{
};
// src: PC_PDB_2019 0x140237980

hknpRayCastQuery::hknpRayCastQuery(hkVector4f const & start, hkVector4f const & end)
{
    m_ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    m_flags = 0;
}
}   // namespace ns_hknpRayCastQuery_ctor_hkVector4f

// @f4 0x140237aa0
namespace ns_hknpShapeInstance_ctor_Workshop {
extern "C" {
extern const __m128 g_vectorfConstants_29_m128_f32_0;
extern const __m128 g_vectorfConstants_30_m128_f32_0;
extern const __m128 g_vectorfConstants_31_m128_f32_0;
extern const __m128 g_vectorfConstants_32_m128_f32_0;
extern const __m128 g_vectorfConstants_3_m128_f32_0;
void hkString_memSet(void* storage, uint32_t first, uint32_t count);
}

union Block {
    __m128 v;
    struct {
        uint32_t a;
        uint32_t b;
        uint32_t c;
        uint32_t d;
    } u;
};

struct TargetState {
    Block block0;
    Block block1;
    Block block2;
    Block block3;
    Block block4;
    uint64_t zero;
    uint32_t invalid;
    uint32_t tail;
};

TargetState* hknpShapeInstance_ctor_Workshop(TargetState* self)
{
    __m128 v0 = g_vectorfConstants_29_m128_f32_0;
    __m128 v1 = g_vectorfConstants_30_m128_f32_0;
    __m128 v2 = g_vectorfConstants_31_m128_f32_0;
    __m128 v3 = g_vectorfConstants_32_m128_f32_0;
    self->block0.v = v0;
    self->block1.v = v1;
    self->block2.v = v2;
    self->block3.v = v3;
    _mm_store_ps((float*)&self->block4, g_vectorfConstants_3_m128_f32_0);
    self->zero = 0;
    self->invalid = 0xffffffffu;
    self->block0.u.d = 0x3f000040u;
    hkString_memSet(&self->tail, 0, 30);
    return self;
}
}   // namespace ns_hknpShapeInstance_ctor_Workshop

// @f4 0x140237b50
#pragma push_macro("HK_FORCE_INLINE")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hknpUniqueBodyIdHitCollector_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill) : m_data(0), m_size(0)
    {
        int cap = n;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        m_size = n;
        m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        m_size = n;
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        m_data[m_size] = t;
        m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(m_data, m_size);
        m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return m_size; }
    HK_FORCE_INLINE T* begin() { return m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t, typename hkIsPodType<T>::type());
        m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// A list of callbacks.  src: modding community (Buffout 4 PDB)
class hkSignal {
public:
    // src: PC_PDB_2019 (bound name)
    void unsubscribeAll(void* object);
    void* m_subscriptions;
};
// The physics world.  src: modding community (Buffout 4 PDB); the signal's name and offset src: reasoned
class hknpWorld : public hkReferencedObject {
public:
    unsigned char pad10[0x4d8];
    hkSignal m_bodiesDestroyedSignal;    // +4E8
};
// Bethesda's physics world.  src: PC_PDB_2019 (class name)
class hknpBSWorld : public hknpWorld {
};
// Havok's largest float.  src: modding community (Havok headers)
#define HK_REAL_MAX 3.40282e+38f
// One query result.  src: modding community (Havok headers); layout src: reasoned (from the stores)
class __declspec(align(16)) hknpCollisionResult {
public:
    // What one side of a hit was.  src: modding community (Havok headers)
    struct BodyInfo {
        hknpBodyId m_bodyId;                       // +00
        unsigned short m_shapeMaterialId;          // +04
        unsigned int m_shapeKey;                   // +08
        unsigned int m_shapeCollisionFilterInfo;   // +0C
        unsigned __int64 m_shapeUserData;          // +10
    };
    HK_FORCE_INLINE hknpCollisionResult() : m_hitResult(0)
    {
        m_position.m_quad = _mm_setzero_ps();
        m_normal.m_quad = _mm_setzero_ps();
        m_fraction = HK_REAL_MAX;
        m_queryBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId.m_value = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }
    hkVector4f m_position;          // +00
    hkVector4f m_normal;            // +10
    float m_fraction;               // +20
    BodyInfo m_queryBodyInfo;       // +28
    BodyInfo m_hitBodyInfo;         // +40
    unsigned __int64 m_hitResult;   // +58
};
// An array with room for N elements inside it.  src: modding community (Havok headers)
template <class T, unsigned N>
class hkInplaceArray : public hkArray<T> {
public:
    HK_FORCE_INLINE hkInplaceArray(int size = 0) : hkArray<T>(m_storage, size, N) {}
    T m_storage[N];
};
// The vector of HK_REAL_HIGH in all four lanes, from Havok's constant table.  src: reasoned
extern const __m128 g_vectorfConstants_34_m128_f32_0;
// The base of collectors of query results.  src: modding community (Buffout 4 PDB)
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    HK_FORCE_INLINE hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0; }
    virtual void reset() = 0;
    int m_hints;                                 // +08
    __m128 m_earlyOutThreshold;                  // +10
};
// Keeps every hit.  src: modding community (Buffout 4 PDB)
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    HK_FORCE_INLINE hknpAllHitsCollector() { reset(); }
    HK_FORCE_INLINE virtual ~hknpAllHitsCollector() { reset(); }
    // Forgets the hits and opens the threshold again.  src: modding community (Havok headers)
    virtual void reset()
    {
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        m_hits.clear();
    }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;    // +20
};
// Collects each body once.  src: PC_PDB_2019 0x141db48f0 (class, base, field name and type)
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpUniqueBodyIdHitCollector();
    // src: PC_PDB_2019 (bound name)
    hknpUniqueBodyIdHitCollector();

    hkRefPtr<hknpBSWorld> spLatentWorld;    // +3F0
};

// Starts with no hits and no world.  src: PC_PDB_2019 0x140237b50
hknpUniqueBodyIdHitCollector::hknpUniqueBodyIdHitCollector()
{
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_ctor
#pragma pop_macro("HK_FORCE_INLINE")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x140237c20
namespace ns_Workshop_hknpWorkshopCastCollector_ctor {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int,0x7fffffff,hknpBodyIdBaseDiscriminant> { hknpBodyId() {} explicit hknpBodyId(int id):hkHandle(id) {} static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); } };
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> { hknpMaterialId() {} explicit hknpMaterialId(int id):hkHandle(id) {} static hknpMaterialId invalid() { return hknpMaterialId(65535); } };
namespace hknpCollisionQueryType { enum Enum { DEFAULT=0 }; }
struct hknpCollisionResult {
 struct BodyInfo {
  hknpBodyId m_bodyId;
  hknpMaterialId m_shapeMaterialId;
  hkPadSpu<unsigned int> m_shapeKey,m_shapeCollisionFilterInfo;
  hkPadSpu<unsigned __int64> m_shapeUserData;
  __forceinline void reset() { m_bodyId=hknpBodyId::invalid(); m_shapeKey=0xffffffff; m_shapeMaterialId=hknpMaterialId::invalid(); m_shapeCollisionFilterInfo=0; m_shapeUserData=0; }
 };
 hkVector4f m_position,m_normal;
 hkPadSpu<float> m_fraction;
 BodyInfo m_queryBodyInfo,m_hitBodyInfo;
 hknpCollisionQueryType::Enum m_queryType;
 hkPadSpu<unsigned int> m_hitResult;
 __forceinline hknpCollisionResult() { reset(); }
 __forceinline void reset() {
  m_queryType=hknpCollisionQueryType::DEFAULT;m_hitResult=0;
  m_position.setZero(); m_normal.setZero(); m_fraction=3.40282e38f;
  m_queryBodyInfo.reset();m_hitBodyInfo.reset();
 }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
 int m_hints;
 hkSimdFloat32 m_earlyOutThreshold;
 virtual ~hknpCollisionQueryCollector();
 __forceinline hknpCollisionQueryCollector():m_hints(0),m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
 hknpCollisionResult m_hit;
 hkBool m_hasHit;
 virtual ~hknpClosestHitCollector();
 __forceinline hknpClosestHitCollector() { reset(); }
 __forceinline void reset() { m_earlyOutThreshold=hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();m_hit.reset();m_hasHit=false; }
};
class hknpBSWorld; class TESObjectREFR;
namespace Workshop {
class hknpWorkshopCastCollector : public hknpClosestHitCollector {
public:
 const hknpBSWorld* pPhysicsWorld;
 const TESObjectREFR* pIgnoreRef;
 TESObjectREFR* pSettledRef;
 hknpBodyId SettledCombinedObjectBody;
 bool bCheckHitReference,AllStaticsStackable,IgnoreFrustumCheck;
 hknpWorkshopCastCollector(const hknpBSWorld&,bool,const TESObjectREFR*,bool,bool);
 virtual ~hknpWorkshopCastCollector();
};
// src: PC_PDB_2019 0x140237c20
hknpWorkshopCastCollector::hknpWorkshopCastCollector(const hknpBSWorld& world,bool check,const TESObjectREFR* ignore,bool allStatics,bool ignoreFrustum)
 :pPhysicsWorld(&world),pIgnoreRef(ignore),pSettledRef(0),SettledCombinedObjectBody(0x7fffffff),AllStaticsStackable(allStatics),IgnoreFrustumCheck(ignoreFrustum) { bCheckHitReference=check; }
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_ctor

// @f4 0x140237d40
#pragma push_macro("g_vectorfConstants")
namespace ns_Workshop_hknpWorkshopIntersectCollector_ctor {
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods hknpCollisionQueryCollector_vftable;
extern const CollectorMethods hknpClosestHitCollector_vftable;
extern const CollectorMethods Workshop_hknpWorkshopIntersectCollector_vftable;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&hknpCollisionQueryCollector_vftable), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &hknpClosestHitCollector_vftable;
    m_hit.reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};


class hknpAnyHitCollector : public hknpClosestHitCollector {
public:
    __forceinline hknpAnyHitCollector(const CollectorMethods *finalMethods) { reset(); m_hints |= 1; methods = finalMethods; }
};
class BSTObjectArenaScrapAllocBase {
    void *scrapHeap;
public:
    BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void *Allocate(unsigned) const;
};
template<class T, class Alloc, unsigned N> class BSTObjectArena : private Alloc {
    struct Page { T values[N]; Page *next; };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    struct Iterator {
        T *value; Page *page;
        Iterator(T *v, Page *p) : value(v), page(p) {}
        void advance() {
            ++value;
            if (value >= page->values + N) {
                page = page->next;
                if (page) value = page->values;
            }
        }
    };
    Iterator end() const {
        T *v = endValue;
        if (tail && v >= tail->values + N && tail->next) v = tail->next->values;
        return Iterator(v, 0);
    }
    Iterator begin() const {
        return firstValue == endValue ? end() : Iterator(head ? firstValue : 0, head);
    }
    Page *allocatePage() {
        Page *page = free;
        if (page) free = page->next;
        else page = static_cast<Page *>(Allocate(sizeof(Page)));
        if (page) {
            page->next = 0;
            *next = page;
            next = &page->next;
            return page;
        }
        return 0;
    }
    __forceinline void append(const T &value) {
        if (!tail || endValue == tail->values + N) {
            Page *page = allocatePage();
            tail = page;
            endValue = reinterpret_cast<T *>(page);
            if (!firstValue) firstValue = endValue;
        }
        T *slot = endValue++;
        ++size;
        new (slot) T(value);
    }
};
class NiAVObject;
class TESObjectREFR {
    struct Methods {
        const void *earlier[140];
        NiAVObject *(*get3D)(const TESObjectREFR *);
    };
    const Methods *methods;
public:
    bool IsSpline() const;
    NiAVObject *Get3D() const { return methods->get3D(this); }
};
class hknpBSWorld;
struct hknpBodyId { unsigned value; };
typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> ReferenceArena;
typedef BSTObjectArena<hknpBodyId, BSTObjectArenaScrapAlloc, 32> BodyArena;
namespace Workshop {
class hknpWorkshopIntersectCollector;
}
extern void BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(NiAVObject *, Workshop::hknpWorkshopIntersectCollector *const &);
namespace Workshop {
class hknpWorkshopIntersectCollector : public hknpAnyHitCollector {
    BodyArena IgnoreBodyA;
    const hknpBSWorld *pPhysicsWorld;
    bool bSinkable, IgnoreSplineIntersections;
public:
    hknpWorkshopIntersectCollector(const hknpBSWorld &, ReferenceArena &, bool, BodyArena *);
};
// src: PC_PDB_2019 0x140237d40
hknpWorkshopIntersectCollector::hknpWorkshopIntersectCollector(const hknpBSWorld &arWorld,
    ReferenceArena &arSkipRefsA, bool aSinkable, BodyArena *apIgnoreBodiesA)
    : hknpAnyHitCollector(&Workshop_hknpWorkshopIntersectCollector_vftable), pPhysicsWorld(&arWorld), bSinkable(aSinkable), IgnoreSplineIntersections(false) {
    for (ReferenceArena::Iterator it = arSkipRefsA.begin(), last = arSkipRefsA.end();
         it.value != last.value; it.advance()) {
        TESObjectREFR *ref = *it.value;
        if (ref) {
            if (ref->IsSpline()) IgnoreSplineIntersections = true;
            if (ref->Get3D()) BSVisit_TraverseScenegraphNPCollision_lambda_f4853aa7(ref->Get3D(), this);
        }
    }
    if (apIgnoreBodiesA) {
        for (BodyArena::Iterator it = apIgnoreBodiesA->begin(), last = apIgnoreBodiesA->end();
             it.value != last.value; it.advance()) IgnoreBodyA.append(*it.value);
    }
}
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_ctor
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1402380e0
namespace ns_BSScrapArray_BGSLocation_dtor {
struct BGSLocation;  // BGSLocation
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BGSLocation*, BSScrapArrayAllocator>
struct BGSLocationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BGSLocation_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BGSLocationPtrArrayScrap::BSScrapArray_BGSLocation_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BGSLocation_dtor

// @f4 0x140238110
namespace ns_BSScrapArray_TESObjectREFR_dtor {
struct TESObjectREFR;  // TESObjectREFR
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectREFR*, BSScrapArrayAllocator>
struct TESObjectREFRPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectREFR_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectREFRPtrArrayScrap::BSScrapArray_TESObjectREFR_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectREFR_dtor

// @f4 0x140238140
namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESBoundObjectUintArrayScrap::BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESBoundObject_unsigned_int_dtor

// @f4 0x140238170
namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSTTuple<TESForm*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESFormUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleTESFormUintArrayScrap::BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_BSTTuple_TESForm_unsigned_int_dtor

// @f4 0x1402381a0
namespace ns_BSScrapArray_PowerUtils_GridConnection_dtor {
struct PowerUtils_GridConnection;  // PowerUtils::GridConnection
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>
struct PowerUtils_GridConnectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_PowerUtils_GridConnection_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PowerUtils_GridConnectionArrayScrap::BSScrapArray_PowerUtils_GridConnection_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_PowerUtils_GridConnection_dtor

// @f4 0x1402381d0
namespace ns_BSScrapArray_dtor_BSPointerHandle {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor_BSPointerHandle();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSScrapArray_dtor_BSPointerHandle()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_dtor_BSPointerHandle

// @f4 0x140238210
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor {
// BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x140238250
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MatchingConnectPointPtrArray::BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_dtor

// @f4 0x140238290
namespace ns_BSTArray_dtor_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BuildableAreaEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_dtor_BuildableAreaEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BuildableAreaEvent

// @f4 0x1402382d0
namespace ns_BSTArray_dtor_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ItemDestroyedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_dtor_ItemDestroyedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ItemDestroyedEvent

// @f4 0x140238310
namespace ns_BSTArray_dtor_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ItemGrabbedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_dtor_ItemGrabbedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ItemGrabbedEvent

// @f4 0x140238350
namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238390
namespace ns_BSTArray_dtor_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ItemPlacedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_dtor_ItemPlacedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ItemPlacedEvent

// @f4 0x1402383d0
namespace ns_BSTArray_dtor_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ItemRepairedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_dtor_ItemRepairedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ItemRepairedEvent

// @f4 0x140238410
namespace ns_BSTArray_dtor_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_ItemScrappedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_dtor_ItemScrappedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_ItemScrappedEvent

// @f4 0x140238450
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238490
namespace ns_BSTArray_dtor_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PlacementStatusEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_dtor_PlacementStatusEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PlacementStatusEvent

// @f4 0x1402384d0
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238510
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140238550
namespace ns_BSTArray_dtor_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_WorkshopModeEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_dtor_WorkshopModeEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_WorkshopModeEvent

// @f4 0x140238590
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BGSLocation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BGSLocation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_dtor

// @f4 0x1402385c0
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_dtor

// @f4 0x1402385f0
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_WorkshopMenuNodePtrArray::BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_dtor

// @f4 0x140238630
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkNPCollisionObjectPtrArray::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor_Workshop

// @f4 0x140238670
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_dtor {
struct HknpShape;  // hknpShape
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_hknpShape_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void HknpShapePtrArray::BSTArray_hknpShape_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_dtor

// @f4 0x1402386b0
namespace ns_BSTArray_dtor_BSTTuple3_TESObjectREFR {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTTuple3_uint();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTuple3TESObjectREFRFloatUintArray::BSTArray_dtor_BSTTuple3_uint()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTTuple3_TESObjectREFR

// @f4 0x1402386f0
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140238720
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleTESBoundObjectUintArray::BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_dtor

// @f4 0x140238760
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_dtor

// @f4 0x140238790
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_dtor

// @f4 0x1402387c0
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

struct Array : ArrayStorage
{
    uint32_t count;

    void BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void Array::BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor()
{
    if (entries)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        count = 0;
    }

    BSTArrayBase_dtor(&count);
    return BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_dtor

// @f4 0x140238800
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Workshop_MovingStackedItemArray::BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_dtor

// @f4 0x140238840
namespace ns_BSTArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140238870
namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer {
struct HandleRefCount
{
    virtual ~HandleRefCount();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    HandleRefCount handle;
};

struct ReferenceArray
{
    const void* allocatorDispatch;
    ObjectReference** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    void BSTArray_dtor_BSPointerHandleSmartPointer();
};

void BSScrapArrayAllocator_Deallocate(ReferenceArray* array);
void BSTArrayBase_dtor(uint32_t* count);

void ReferenceArray::BSTArray_dtor_BSPointerHandleSmartPointer()
{
    ObjectReference** entry = entries;
    if (entry)
    {
        const uint32_t size = count;
        if (size)
        {
            size_t remaining = size;
            do
            {
                ObjectReference* object = *entry;
                if (object)
                {
                    HandleRefCount& handle = object->handle;
                    if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                        handle.DeleteThis();
                }
                ++entry;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(this);
        count = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_BSPointerHandleSmartPointer

// @f4 0x1402388f0
namespace ns_BSTArray_dtor_BSConnectPoint {
struct SharedEntry;
struct ArraySize
{
    uint32_t count;
};

struct EntryArray
{
    SharedEntry** entries;
    uint32_t capacity;
    uint32_t capacityFlags;
    ArraySize size;
};

void BSTArray_Clear_BSConnectPoint(EntryArray* array, bool releaseStorage);
void BSTArrayBase_dtor(ArraySize* size);
void BSTArrayHeapAllocator_dtor(EntryArray* array);

void BSTArray_dtor_BSConnectPoint(EntryArray* array)
{
    BSTArray_Clear_BSConnectPoint(array, true);
    BSTArrayBase_dtor(&array->size);
    return BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_BSTArray_dtor_BSConnectPoint

// @f4 0x140238d20
namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_dtor {
struct Workshop_BuildableAreaEventSink;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct Workshop_BuildableAreaEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::BuildableAreaEvent>
struct Workshop_BuildableAreaEventSource {
    BSSpinLock lock;
    Workshop_BuildableAreaEventSinkPtrArray sinks;
    Workshop_BuildableAreaEventSinkPtrArray pendingRegisters;
    Workshop_BuildableAreaEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_BuildableAreaEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_BuildableAreaEventSource::BSTEventSource_Workshop_BuildableAreaEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_BuildableAreaEvent_dtor

// @f4 0x140238dc0
namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_dtor {
struct Workshop_ItemDestroyedEventSink;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemDestroyedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemDestroyedEvent>
struct Workshop_ItemDestroyedEventSource {
    BSSpinLock lock;
    Workshop_ItemDestroyedEventSinkPtrArray sinks;
    Workshop_ItemDestroyedEventSinkPtrArray pendingRegisters;
    Workshop_ItemDestroyedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemDestroyedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemDestroyedEventSource::BSTEventSource_Workshop_ItemDestroyedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemDestroyedEvent_dtor

// @f4 0x140238e60
namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_dtor {
struct Workshop_ItemGrabbedEventSink;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemGrabbedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemGrabbedEvent>
struct Workshop_ItemGrabbedEventSource {
    BSSpinLock lock;
    Workshop_ItemGrabbedEventSinkPtrArray sinks;
    Workshop_ItemGrabbedEventSinkPtrArray pendingRegisters;
    Workshop_ItemGrabbedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemGrabbedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemGrabbedEventSource::BSTEventSource_Workshop_ItemGrabbedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemGrabbedEvent_dtor

// @f4 0x140238f00
namespace ns_BSTEventSource_Workshop_ItemMovedEvent_dtor {
struct Workshop_ItemMovedEventSink;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemMovedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemMovedEvent>
struct Workshop_ItemMovedEventSource {
    BSSpinLock lock;
    Workshop_ItemMovedEventSinkPtrArray sinks;
    Workshop_ItemMovedEventSinkPtrArray pendingRegisters;
    Workshop_ItemMovedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemMovedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemMovedEventSource::BSTEventSource_Workshop_ItemMovedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemMovedEvent_dtor

// @f4 0x140238fa0
namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_dtor {
struct Workshop_ItemPlacedEventSink;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void BSTArrayHeapAllocator_Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemPlacedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemPlacedEvent>
struct Workshop_ItemPlacedEventSource {
    BSSpinLock lock;
    Workshop_ItemPlacedEventSinkPtrArray sinks;
    Workshop_ItemPlacedEventSinkPtrArray pendingRegisters;
    Workshop_ItemPlacedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemPlacedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemPlacedEventSource::BSTEventSource_Workshop_ItemPlacedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemPlacedEvent_dtor

// @f4 0x140239040
namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_dtor {
struct Workshop_ItemRepairedEventSink;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemRepairedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemRepairedEvent>
struct Workshop_ItemRepairedEventSource {
    BSSpinLock lock;
    Workshop_ItemRepairedEventSinkPtrArray sinks;
    Workshop_ItemRepairedEventSinkPtrArray pendingRegisters;
    Workshop_ItemRepairedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemRepairedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemRepairedEventSource::BSTEventSource_Workshop_ItemRepairedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemRepairedEvent_dtor

// @f4 0x1402390e0
namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_dtor {
struct Workshop_ItemScrappedEventSink;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct Workshop_ItemScrappedEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::ItemScrappedEvent>
struct Workshop_ItemScrappedEventSource {
    BSSpinLock lock;
    Workshop_ItemScrappedEventSinkPtrArray sinks;
    Workshop_ItemScrappedEventSinkPtrArray pendingRegisters;
    Workshop_ItemScrappedEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_ItemScrappedEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_ItemScrappedEventSource::BSTEventSource_Workshop_ItemScrappedEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_ItemScrappedEvent_dtor

// @f4 0x140239180
namespace ns_BSTEventSource_PickRefUpdateEvent_dtor {
struct PickRefUpdateEventSink;  // BSTEventSink<PickRefUpdateEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct PickRefUpdateEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<PickRefUpdateEvent>
struct PickRefUpdateEventSource {
    BSSpinLock lock;
    PickRefUpdateEventSinkPtrArray sinks;
    PickRefUpdateEventSinkPtrArray pendingRegisters;
    PickRefUpdateEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_PickRefUpdateEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void PickRefUpdateEventSource::BSTEventSource_PickRefUpdateEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_PickRefUpdateEvent_dtor

// @f4 0x140239220
namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_dtor {
struct Workshop_PlacementStatusEventSink;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct Workshop_PlacementStatusEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PlacementStatusEvent>
struct Workshop_PlacementStatusEventSource {
    BSSpinLock lock;
    Workshop_PlacementStatusEventSinkPtrArray sinks;
    Workshop_PlacementStatusEventSinkPtrArray pendingRegisters;
    Workshop_PlacementStatusEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PlacementStatusEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PlacementStatusEventSource::BSTEventSource_Workshop_PlacementStatusEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PlacementStatusEvent_dtor

// @f4 0x1402392c0
namespace ns_BSTEventSource_Workshop_PowerOffEvent_dtor {
struct Workshop_PowerOffEventSink;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOffEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOffEvent>
struct Workshop_PowerOffEventSource {
    BSSpinLock lock;
    Workshop_PowerOffEventSinkPtrArray sinks;
    Workshop_PowerOffEventSinkPtrArray pendingRegisters;
    Workshop_PowerOffEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PowerOffEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOffEventSource::BSTEventSource_Workshop_PowerOffEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOffEvent_dtor

// @f4 0x140239360
namespace ns_BSTEventSource_Workshop_PowerOnEvent_dtor {
struct Workshop_PowerOnEventSink;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct Workshop_PowerOnEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::PowerOnEvent>
struct Workshop_PowerOnEventSource {
    BSSpinLock lock;
    Workshop_PowerOnEventSinkPtrArray sinks;
    Workshop_PowerOnEventSinkPtrArray pendingRegisters;
    Workshop_PowerOnEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_PowerOnEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_PowerOnEventSource::BSTEventSource_Workshop_PowerOnEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_PowerOnEvent_dtor

// @f4 0x140239400
namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_dtor {
struct Workshop_WorkshopModeEventSink;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArrayHeapAllocator: the heap block of a BSTArray.
struct BSTArrayHeapAllocator {
    void* data;
    uint32_t capacity;

    void Deallocate();  // BSTArrayHeapAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTArrayHeapAllocator_dtor();  // BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
};

// BSTArrayBase: the element count of a BSTArray.
struct BSTArrayBase {
    uint32_t size;

    void BSTArrayBase_dtor();  // BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
};

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct Workshop_WorkshopModeEventSinkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    // ~BSTArray: frees the block, then runs the base destructors.
    void Destroy()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor();
        BSTArrayHeapAllocator_dtor();
    }
};

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<Workshop::WorkshopModeEvent>
struct Workshop_WorkshopModeEventSource {
    BSSpinLock lock;
    Workshop_WorkshopModeEventSinkPtrArray sinks;
    Workshop_WorkshopModeEventSinkPtrArray pendingRegisters;
    Workshop_WorkshopModeEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_Workshop_WorkshopModeEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void Workshop_WorkshopModeEventSource::BSTEventSource_Workshop_WorkshopModeEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_Workshop_WorkshopModeEvent_dtor

// @f4 0x1402394e0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_dtor_Workshop

// @f4 0x140239600
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor {
// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140239720
namespace ns_BSTObjectArena_dtor_PowerUtils {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint32_t data[3];
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }
    ~ChunkQueue();
};

// Drains remaining queued items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_PowerUtils

// @f4 0x140239840
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x140239990
namespace ns_BSTScatterTableBase_dtor_BSTSet {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTSet(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSTSet(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTSet(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTSet

// @f4 0x140239a50
namespace ns_BSTScatterTableBase_dtor_BSTTuple3 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSTTuple3(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSTTuple3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSTTuple3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTTuple3

// @f4 0x140239b10
namespace ns_BSTScatterTableBase_dtor_PowerUtils_GridConnection {
struct CallableSlot;
void BSTScatterTableKernel_NoOpFunctor_PowerUtils_GridConnection(CallableSlot* target, CallableSlot* storage);

struct CallableSlot
{
    uintptr_t inlineStorage;
    void* callable;

    void Clear()
    {
        if (callable)
        {
            BSTScatterTableKernel_NoOpFunctor_PowerUtils_GridConnection(this, this);
            callable = 0;
        }
    }
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(CallableSlot* slots)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, slots, false);
}

struct CallableArray
{
    uint32_t unknown00;
    struct Usage { uint32_t count, capacity; } usage;
    uint32_t flags;
    CallableSlot inlineSlot;
    CallableSlot* slots;

    void BSTScatterTableBase_dtor_PowerUtils_GridConnection();
};

void CallableArray::BSTScatterTableBase_dtor_PowerUtils_GridConnection()
{
    CallableSlot* slot = slots;
    if (slot)
    {
        for (uint32_t remaining = usage.count; remaining != 0; ++slot)
        {
            --remaining;
            slot->Clear();
        }
        FreeSlots(slots);
        usage.count = 0;
        usage.capacity = 0;
        slots = 0;
        flags = 0;
    }
    else
    {
        usage.count = 0;
        usage.capacity = 0;
        flags = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_PowerUtils_GridConnection

// @f4 0x140239ca0
namespace ns_BSTSmallArray_unsigned_int_4_dtor {
// BSTSmallArray_unsigned_int_4_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_unsigned_int_4_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_unsigned_int_4_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_unsigned_int_4_dtor

// @f4 0x140239d30
namespace ns_std_Func_class_dtor_GridAdjacencyMapNode {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_GridAdjacencyMapNode(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_GridAdjacencyMapNode

// @f4 0x140239d60
namespace ns_std_Func_class_dtor_GridConnection {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_dtor_GridConnection(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_GridConnection

// @f4 0x140239e50
namespace ns_std_function_dtor_GridAdjacencyMapNode {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_GridAdjacencyMapNode();
};

void ObjectStub::std_function_dtor_GridAdjacencyMapNode()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_GridAdjacencyMapNode

// @f4 0x140239ea0
namespace ns_std_function_dtor_GridConnection {
void std_function_dtor_GridConnection(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace ns_std_function_dtor_GridConnection

// @f4 0x140239ef0
namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void bufFree(void* p, int numBytes);   // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
inline hkMemoryAllocator& hkContainerHeapAllocator_get() { return hkContainerHeapAllocator_s_alloc; }

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        volatile long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkContainerHeapAllocator {};

struct hknpShapeInstance
{
    char pad00[0x50];
    hkReferencedObject* m_shape;    // 0x50
    char pad58[0x28];

    ~hknpShapeInstance()
    {
        if (m_shape)
            m_shape->removeReference();
        m_shape = 0;
    }
};

template <typename T, typename A>
class hkArray
{
public:
    ~hkArray();
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x140239ef0
template <>
hkArray<hknpShapeInstance, hkContainerHeapAllocator>::~hkArray()
{
    hknpShapeInstance* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~hknpShapeInstance();
    m_size = 0;
    if (m_capacityAndFlags >= 0)
        hkContainerHeapAllocator_get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpShapeInstance));
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_hknpShapeInstance_hkContainerHeapAllocator_dtor

// @f4 0x140239fc0
namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_dtor {
// Empties an hkArray of 32-byte elements and gives its buffer back to the container allocator, unless the array
// does not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

struct Element32
{
    unsigned char unknown000[0x20];
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArray_hkAabb_hkContainerHeapAllocator_dtor();

    Element32* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArray_hkAabb_hkContainerHeapAllocator_dtor()
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        ContainerAllocator().BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element32));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArray_hkAabb_hkContainerHeapAllocator_dtor

// @f4 0x14023a040
namespace ns_hkLocalArray_hknpShapeInstance_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Reference-counted object with a 16-bit count; a zero memory size marks a static object.
class ReferencedObject
{
public:
    virtual ~ReferencedObject();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    union
    {
        struct
        {
            uint16_t referenceCount;
            uint16_t memorySize;
        };
        volatile long countAndSize;
    };

    void RemoveReference()
    {
        if (memorySize != 0)
        {
            long previous;
            long updated;
            do
            {
                previous = countAndSize;
                updated = (previous & 0xffff0000) | ((previous - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&countAndSize, updated, previous) != previous);
            if (static_cast<uint16_t>(updated) == 0)
                DeleteThis();
        }
    }
};

// Array element; only its object reference needs releasing.
struct Element
{
    char unk00[0x50];
    ReferencedObject* object;
    char unk58[0x28];

    void Release()
    {
        if (object)
            object->RemoveReference();
        object = 0;
    }
};

// Thread stack allocator: blocks are freed in reverse order of allocation.
struct StackAllocator
{
    void* unk00;
    void* unk08;
    int32_t slabSize;
    int32_t unk14;
    char* current;
    void* unk20;
    char* firstNonStackEnd;
};

void hkLifoAllocator_slowBlockFree(StackAllocator* allocator, void* block, int32_t size);

inline void FreeStackBlock(StackAllocator* allocator, void* block, int32_t size)
{
    int32_t alignedSize = (size + 15) & ~15;
    if (size <= allocator->slabSize && static_cast<char*>(block) + alignedSize == allocator->current &&
        allocator->firstNonStackEnd != block)
        allocator->current = static_cast<char*>(block);
    else
        hkLifoAllocator_slowBlockFree(allocator, block, alignedSize);
}

// Heap allocator used for array storage.
class HeapAllocator
{
public:
    virtual ~HeapAllocator();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void FreeBuffer(void* buffer, int32_t size);
};

extern unsigned long hkMemoryRouter_s_memoryRouter; // thread slot of the memory router
extern HeapAllocator hkContainerHeapAllocator_s_alloc;

inline HeapAllocator* Heap() { return &hkContainerHeapAllocator_s_alloc; }

// Array that starts in a block of the thread stack allocator.
struct LocalElementArray
{
    Element* data;
    int32_t size;
    int32_t capacityAndFlags;
    Element* localMemory;
    int32_t initialCapacity;

    void hkLocalArray_hknpShapeInstance_dtor();
};

// Destroys the array: releases the elements, returns the stack block and frees any heap storage.
void LocalElementArray::hkLocalArray_hknpShapeInstance_dtor()
{
    Element* elements = data;
    if (localMemory == elements)
    {
        for (int32_t index = size - 1; index >= 0; --index)
            elements[index].Release();
        size = 0;
    }
    FreeStackBlock(static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)), localMemory,
                   (initialCapacity * static_cast<int32_t>(sizeof(Element)) + 127) & ~127);
    elements = data;
    for (int32_t index = size - 1; index >= 0; --index)
        elements[index].Release();
    size = 0;
    if (capacityAndFlags >= 0)
        Heap()->FreeBuffer(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(Element)));
    data = 0;
    capacityAndFlags = static_cast<int32_t>(0x80000000);
}
}   // namespace ns_hkLocalArray_hknpShapeInstance_dtor

// @f4 0x14023a1e0
namespace ns_hkLocalArray_hkAabb_dtor {
extern "C" __declspec(dllimport) void *TlsGetValue(unsigned long slot);
extern "C" void hkLifoAllocator_slowBlockFree(void *pool, char *top, int aligned);

// A dynamic array of 32-byte elements: the buffer, its element count and the block count the buffer was reserved for.
struct ArrayStub
{
    char *data;
    unsigned int unk08;
    int flags;
    char *end;
    int size;

    void hkLocalArray_hkAabb_dtor();
};

// Per-thread scratch pool: the block still on offer and the two addresses that describe the last grant.
struct ScratchStub
{
    void *unk00;
    void *unk08;
    int unk10;
    int unk14;
    char *unk18;
    void *unk20;
    char *unk28;
};

// A global object whose first entry is its function table; the game calls it through that table.
struct MemMgrStub
{
    void (**vft)();
};

typedef void (__fastcall *FreeFn)(MemMgrStub *self, void *block, unsigned int bytes);

extern "C" int hkMemoryRouter_s_memoryRouter;
extern MemMgrStub hkContainerHeapAllocator_s_alloc;

// Drops the array's contents: gives the buffer back to the scratch pool when it is the last thing the pool handed
// out, otherwise to the memory manager, and leaves the array empty with its buffer marked as not owned.
void ArrayStub::hkLocalArray_hkAabb_dtor()
{
    char *end = this->end;

    if (end == this->data)
        this->unk08 = 0;

    // Pool grants are whole 128-byte blocks; the buffer's end is rounded up to a 16-byte boundary.
    int bytes = (this->size * 32 + 127) & ~127;
    ScratchStub *pool = (ScratchStub *)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (bytes + 15) & ~15;

    if (bytes <= pool->unk10 && end + aligned == pool->unk18 && pool->unk28 != end)
        pool->unk18 = end;
    else
        hkLifoAllocator_slowBlockFree(pool, end, aligned);

    this->unk08 = 0;

    // The block count sits in the low 30 bits of the flags; the sign bit says the buffer is not ours to free.
    if (this->flags >= 0)
        ((FreeFn)hkContainerHeapAllocator_s_alloc.vft[4])(&hkContainerHeapAllocator_s_alloc, this->data, (this->flags & 0x3fffffff) * 32);

    this->data = 0;
    this->flags = (int)0x80000000;
}
}   // namespace ns_hkLocalArray_hkAabb_dtor

// @f4 0x14023a2a0
namespace ns_hkRefPtr_hknpShape_dtor_Workshop {
// A reference-counted game object. Its fourth virtual (vtable +0x18) runs when the shared
// count reaches zero. The count lives in a dword at +0x08 that is really two 16-bit fields:
// the low word counts references, the high word marks the object's sharing state, and the
// atomic updates work on the whole dword while only the low word ever changes.
struct RefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Release();
    union {
        long refCount;   // +0x08 as a dword, for the interlocked update
        struct {
            unsigned short count;   // +0x08
            unsigned short state;   // +0x0A
        };
    };
};

// Releases a held reference: clears the pointer, and when the object is shared, drops one
// from its reference count with an interlocked exchange; the object's Release runs once the
// low word of the count reaches zero.
void hkRefPtr_hknpShape_dtor(RefObj** pp) {
    RefObj* p = *pp;
    if (p != 0 && p->state != 0) {
        long cur;
        long newVal;
        do {
            cur = p->refCount;
            newVal = cur ^ (((cur - 1) ^ cur) & 0xFFFF);
        } while (_InterlockedCompareExchange(&p->refCount, newVal, cur) != cur);
        if ((unsigned short)newVal == 0) {
            p->Release();
        }
    }
    *pp = 0;
}
}   // namespace ns_hkRefPtr_hknpShape_dtor_Workshop

// @f4 0x14023a300
namespace ns_hkRefPtr_hknpBSWorld_dtor_Workshop {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_dtor_Workshop

// @f4 0x14023a360
namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_Workshop {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_dtor_Workshop

// @f4 0x14023a3c0
namespace ns_hkRefPtr_hknpTriangleShape_dtor {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a

    void Release()
    {
        long* word = reinterpret_cast<long*>(&refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            DeleteThis();
    }
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_hknpTriangleShape_dtor();
};

// Copies the other pointer, // Drops the reference and clears the pointer.
void PackedRefPointer::hkRefPtr_hknpTriangleShape_dtor()
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject->ownerCount)
        oldObject->Release();
    object = 0;
}
}   // namespace ns_hkRefPtr_hknpTriangleShape_dtor

// @f4 0x14023a4a0
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void SplineUtils_GatherDirectlyConnectedSplines_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::SplineUtils_GatherDirectlyConnectedSplines_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_dtor

// @f4 0x14023a4d0
namespace ns_Workshop_GroundInfo_dtor {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void Workshop_GroundInfo_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_Workshop_GroundInfo_dtor

// @f4 0x14023a540
namespace ns_Workshop_ItemDestroyedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemDestroyedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemDestroyedEvent_dtor

// @f4 0x14023a5a0
namespace ns_Workshop_ItemGrabbedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemGrabbedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemGrabbedEvent_dtor

// @f4 0x14023a600
namespace ns_Workshop_ItemMovedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemMovedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemMovedEvent_dtor

// @f4 0x14023a660
namespace ns_Workshop_ItemPlacedEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_ItemPlacedEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_ItemPlacedEvent_dtor

// @f4 0x14023a6c0
namespace ns_Workshop_ItemRepairedEvent_dtor {
struct HandleReference
{
    virtual ~HandleReference();
    virtual void DeleteThis();

    long referenceCount;

    void Release()
    {
        if ((_InterlockedDecrement(&referenceCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

struct ReferencedObject
{
    void* primaryVtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;
    HandleReference reference;
};

struct ReferencePair
{
    ReferencedObject* first;
    ReferencedObject* second;
};

void Workshop_ItemRepairedEvent_dtor(ReferencePair* pair)
{
    if (pair->second)
    {
        pair->second->reference.Release();
    }
    if (pair->first)
    {
        pair->first->reference.Release();
    }
}
}   // namespace ns_Workshop_ItemRepairedEvent_dtor

// @f4 0x14023a730
namespace ns_Workshop_MainStatusHandler_dtor {
extern void* Workshop_MainStatusHandler_vftable[];
extern void* BSTEventSink_MainStatus_StageEvent_vftable[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void Workshop_MainStatusHandler_dtor(void** apThis)
{
	*apThis = Workshop_MainStatusHandler_vftable;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = BSTEventSink_MainStatus_StageEvent_vftable;
}
}   // namespace ns_Workshop_MainStatusHandler_dtor

// @f4 0x14023a760
namespace ns_Workshop_MatchingConnectPoint_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[8];
    void* ptr08;
    void* ptr10;
};

struct Ref {
    volatile long refCount;
    uint8_t unk04[4];
    uint8_t unk08[8];
    uint8_t unk10[8];
};

static inline void Release(Ref* ref)
{
    if (ref == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&ref->refCount) != 0) {
        return;
    }
    BSFixedString_dtor(&ref->unk10);
    BSFixedString_dtor(&ref->unk08);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ref, false);
}

extern "C" void Workshop_MatchingConnectPoint_dtor(Cls* self)
{
    Release(static_cast<Ref*>(self->ptr10));
    Release(static_cast<Ref*>(self->ptr08));
}
}   // namespace ns_Workshop_MatchingConnectPoint_dtor

// @f4 0x14023a820
namespace ns_Workshop_PlacementItemData_dtor {
class BSFixedString
{
public:
	~BSFixedString();

	void* data;
};

struct Object;
struct Type1_50;

struct Member38_Object
{
	char data[0x10];
};

struct Member48_Object
{
	char data[0x8];
};

#pragma pack(push, 1)
struct Object
{
	char pad00[0x8];
	BSTArrayHeapAllocator k8;
	unsigned int u18;
	char pad1c[0x4];
	BSTArrayHeapAllocator k20;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	Member48_Object k48;
	Type1_50* p50;
};
#pragma pack(pop)

struct Type1_50
{
	volatile long u0;
	char pad04[0x4];
	BSFixedString k8;
	BSFixedString k10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void Workshop_PlacementItemData_Clear();
void MemoryManager_UpdateInitState(void*, void*);
void BSTArray_Clear_BSConnectPoint(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

void Workshop_PlacementItemData_dtor(Object* apThis)
{
	Workshop_PlacementItemData_Clear();
	Type1_50* v0 = apThis->p50;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u0))
	{
	v0->k10.~BSFixedString();
	v0->k8.~BSFixedString();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(v0, false);
	}
	}
	BSTArray_Clear_BSConnectPoint(&apThis->k38, 1);
	BSTArrayBase_dtor(&apThis->k48);
	BSTArrayHeapAllocator_dtor(&apThis->k38);
	if (apThis->k20.data)
	{
	apThis->k20.Deallocate();
	apThis->u30 = 0;
	}
	BSTArrayBase_dtor(&apThis->u30);
	BSTArrayHeapAllocator_dtor(&apThis->k20);
	if (apThis->k8.data)
	{
	apThis->k8.Deallocate();
	apThis->u18 = 0;
	}
	BSTArrayBase_dtor(&apThis->u18);
	BSTArrayHeapAllocator_dtor(&apThis->k8);
}
}   // namespace ns_Workshop_PlacementItemData_dtor

// @f4 0x14023aa60
namespace ns_Workshop_PowerOnEvent_dtor {
struct Ref {
    virtual ~Ref();
    virtual void Destroy();
    volatile long refCount;
};
struct Sub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Ref r;
};
struct Pair {
    Sub* a;
    Sub* b;
};
static inline void DecRef(Sub* s) {
    if (s) {
        Ref* r = &s->r;
        if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3ff) == 0) {
            r->Destroy();
        }
    }
}
void Workshop_PowerOnEvent_dtor(Pair* p) {
    DecRef(p->b);
    DecRef(p->a);
}
}   // namespace ns_Workshop_PowerOnEvent_dtor

// @f4 0x14023aac0
namespace ns_TESObjectREFR_RemoveItemData_dtor {
// TESObjectREFR_RemoveItemData_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void TESObjectREFR_RemoveItemData_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::TESObjectREFR_RemoveItemData_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_TESObjectREFR_RemoveItemData_dtor

// @f4 0x14023ab20
namespace ns_Workshop_RequestStoreCallback_dtor {
extern void* IMessageBoxCallback_vftable[]; // ??_7IMessageBoxCallback@@6B@

// The callback's reference-counted interface (count in the low 10 bits).
struct RefCounted
{
    virtual void unk00();
    virtual void DeleteThis(); // slot 1

    volatile long refCount; // 0x08
};

struct Owner
{
    uint8_t              unk00[0x20];
    RefCounted ref; // 0x20
};

struct Callback
{
    void Workshop_RequestStoreCallback_dtor(); // destructor

    void**           vtable; // 0x00
    void*            unk08;
    Owner* owner;  // 0x10
};

void Callback::Workshop_RequestStoreCallback_dtor()
{
    if (owner)
    {
        RefCounted* ref = &owner->ref;
        if ((_InterlockedDecrement(&ref->refCount) & 0x3ff) == 0)
        {
            ref->DeleteThis();
        }
    }
    vtable = IMessageBoxCallback_vftable;
}
}   // namespace ns_Workshop_RequestStoreCallback_dtor

// @f4 0x14023ab60
namespace ns_SnappedReferencePointStatus_dtor {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

struct Holder {
    uint64_t unk00;
    RefCounted* ptr;
};

extern "C" void SnappedReferencePointStatus_dtor(Holder* self)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x10);
            BSFixedString_dtor(reinterpret_cast<uint8_t*>(obj) + 0x8);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_SnappedReferencePointStatus_dtor

// @f4 0x14023abc0
namespace ns_Workshop_WorkshopMenuNode_dtor {
// addr: 0x14023abc0
// src: FUN

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(void* array, bool freeMemory);

struct EntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ~EntryArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct EntryOwner
{
    void* unk00;
    void* unk08;
    EntryArray entries;
    void* unk28;
    uint8_t unk30[0x14];
    uint32_t unk44;
    bool unk48;
};

void Workshop_WorkshopMenuNode_dtor(EntryOwner* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk28 = 0;
    self->unk44 = 0;
    self->unk48 = false;
    if (self->entries.base.size > 0)
        ClearArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator(&self->entries, true);
    self->entries.~EntryArray();
}
}   // namespace ns_Workshop_WorkshopMenuNode_dtor

// @f4 0x14023acf0
namespace ns_Workshop_hknpCheckShelterHitsCollector_dtor {
struct hkMemoryAllocator {
    void** vftable;
};

typedef void (*BufFreeFn)(hkMemoryAllocator*, void*, unsigned int);

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const unsigned char hknpAllHitsCollector_vftable[];
extern const unsigned char hkBaseObject_vftable[];
extern const __m128 g_vectorfConstants_34_m128_f32_0;

struct hknpHit { char data[0x60]; };

struct Collector {
    const unsigned char* vftable;   // 0x00
    char pad08[8];                  // 0x08
    __m128 earlyOut;                // 0x10
    hknpHit* hits;                  // 0x20
    int hitCount;                   // 0x28
    unsigned int capacityAndFlags;  // 0x2c
    char rest[0x3f0 - 0x30];        // 0x30
    char visitedKeys[0x20];         // 0x3f0
};

void BSTBTreePolicy_dtor_uint_BSTScrapSet(void* member);

void Workshop_hknpCheckShelterHitsCollector_dtor(Collector* self)
{
    BSTBTreePolicy_dtor_uint_BSTScrapSet((char*)self + 0x3f0);
    self->vftable = hknpAllHitsCollector_vftable;
    self->earlyOut = g_vectorfConstants_34_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->hitCount = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    unsigned int capacity = self->capacityAndFlags;
    if ((int)capacity >= 0)
    {
        hknpHit* hits = self->hits;
        BufFreeFn freeFn = (BufFreeFn)hkContainerHeapAllocator_s_alloc.vftable[4];
        freeFn(&hkContainerHeapAllocator_s_alloc, hits, (capacity & 0x3fffffff) * sizeof(hknpHit));
    }
    self->hits = nullptr;
    self->capacityAndFlags = 0x80000000;
    self->vftable = hkBaseObject_vftable;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_dtor

// @f4 0x14023ad70
namespace ns_Workshop_hknpClosestConnectPointCollector_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hknpClosestConnectPointCollector;
struct Object2;
struct Object3;

struct hknpClosestConnectPointCollector
{
    ~hknpClosestConnectPointCollector();
    void* m0; // +0x0
    uint8_t pad8[0x418];
    unsigned char m420; // +0x420
    uint8_t pad421[0x1f];
    unsigned char m440; // +0x440
    uint8_t pad441[0x6f];
    unsigned char m4b0; // +0x4b0
    uint8_t pad4b1[0xaf];
    Object3* m560; // +0x560
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char Workshop_hknpClosestConnectPointCollector_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* Workshop_MatchingConnectPoint_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(Object2*);
void* BSTArrayHeapAllocator_dtor(Object2*);
void* BSFixedString_dtor(void*);
void hknpUniqueBodyIdHitCollector_dtor(hknpClosestConnectPointCollector*);

// src: PC_PDB_2019 0x14023ad70
hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector()
{
    this->m0 = Workshop_hknpClosestConnectPointCollector_vftable;
    Object2* sub = (Object2*)&this->m420;
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    void* value8 = this->m560;
    if (this->m560 != 0)
    {
        Object3* value3 = this->m560;
        if (_InterlockedDecrement((long*)&this->m560->m0) == 0)
        {
            BSFixedString_dtor(&value3->m10);
            BSFixedString_dtor(&value3->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 0);
        }
        value8 = value3;
    }
    Workshop_MatchingConnectPoint_dtor(&this->m4b0);
    Workshop_MatchingConnectPoint_dtor(&this->m440);
    if (sub->m0 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(sub);
        sub->m10 = 0;
    }
    BSTArrayBase_dtor(&sub->m10);
    BSTArrayHeapAllocator_dtor(sub);
    hknpUniqueBodyIdHitCollector_dtor(this);
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_dtor

// @f4 0x14023ae60
namespace ns_hknpCollisionQueryContext_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding two reference-counted Havok objects (+0x10, +0x18) and a flag at +0x20.  src: reasoned
struct HavokReferencePairOwner {
    void ReleaseReferences();

    uint8_t unk00[0x10];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t unk20;
};

// src: reasoned name (drops both references unless the flag is set)
void HavokReferencePairOwner::ReleaseReferences()
{
    if (unk20 == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace ns_hknpCollisionQueryContext_dtor

// @f4 0x14023afc0
namespace ns_hknpShapeInstance_dtor {
struct RefCounted {
    void** vtable;
    uint16_t refCount;
    uint16_t unk0a;
};

struct Object {
    uint64_t unk00[10];
    RefCounted* ptr50;
};

extern "C" void hknpShapeInstance_dtor(Object* self)
{
    RefCounted* p = self->ptr50;
    if (p != nullptr && p->unk0a != 0) {
        uint32_t oldVal;
        uint32_t newVal;
        do {
            oldVal = *(uint32_t*)&p->refCount;
            newVal = (oldVal - 1) ^ oldVal;
            newVal = (newVal & 0xFFFF) ^ oldVal;
        } while (_InterlockedCompareExchange((long*)&p->refCount, (long)newVal, (long)oldVal) != (long)oldVal);
        if ((uint16_t)newVal == 0) {
            void** vt = p->vtable;
            typedef void (*Dtor)(RefCounted*);
            ((Dtor)vt[3])(p);
        }
    }
    self->ptr50 = nullptr;
}
}   // namespace ns_hknpShapeInstance_dtor

// @f4 0x14023b040
namespace ns_Workshop_hknpWorkshopIntersectCollector_dtor {
struct Member90
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x88];
	Member90 k90;
};
void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(void* apThis);
extern void* hkBaseObject_vftable[];

void Workshop_hknpWorkshopIntersectCollector_dtor(Object* apThis)
{
	BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_dtor(&apThis->k90);
	apThis->pVtable = hkBaseObject_vftable;
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_dtor

// @f4 0x14023b090
namespace ns_hknpDynamicCompoundShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpDynamicCompoundShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpDynamicCompoundShape_operator_new

// @f4 0x14023b0c0
namespace ns_Workshop_CheckBuildRadiusCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_CheckBuildRadiusCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_operator_delete

// @f4 0x14023b100
namespace ns_Workshop_ForwardCastCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_ForwardCastCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_ForwardCastCollector_operator_delete

// @f4 0x14023b140
namespace ns_Workshop_GroundIntersectCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_GroundIntersectCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xa0);
    }
}
}   // namespace ns_Workshop_GroundIntersectCollector_operator_delete

// @f4 0x14023b180
namespace ns_hknpAnyHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpAnyHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
}
}   // namespace ns_hknpAnyHitCollector_operator_delete

// @f4 0x14023b1c0
namespace ns_hknpCapsuleShape_operator_delete {
// Import via IAT: dllimport makes the call site bind to __imp_TlsGetValue.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stand-ins (Q5 flagged until include/ has the classes).
class DispatchTarget {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2(void*, uint32_t);
};

class Cls {
public:
    void* unk00;        // +0x00
    uint16_t f08;       // +0x08
    uint16_t f0a;       // +0x0a

    void hknpCapsuleShape_operator_delete(uint64_t a2);
};

void Cls::hknpCapsuleShape_operator_delete(uint64_t a2)
{
    uint16_t w = f0a;
    uint64_t idx = a2;
    if (w != 0xffff) {
        idx = w;
    }
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    DispatchTarget* tgt = *(DispatchTarget**)((char*)tls + 0x58);
    tgt->Slot2(this, (uint32_t)idx);
}
}   // namespace ns_hknpCapsuleShape_operator_delete

// @f4 0x14023b210
namespace ns_Workshop_hknpCheckShelterHitsCollector_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Allocator interface; only the block free (slot 2) is used here.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

// Per-thread memory router; its heap allocator sits at 0x58.
struct hkMemoryRouter
{
    uint8_t pad00[0x58];
    hkMemoryAllocator* heap;  // 0x58
};

// TLS slot holding the current thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// 0x410-byte block owned by the thread's Havok heap.
struct HavokBlock
{
    uint8_t bytes[0x410];
};

// Returns a block to the current thread's Havok heap.
void Workshop_hknpCheckShelterHitsCollector_operator_delete(HavokBlock* block)
{
    if (block)
    {
        hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(block, sizeof(HavokBlock));
    }
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_operator_delete

// @f4 0x14023b250
namespace ns_hknpConvexPolytopeShape_operator_delete {
extern "C" {
extern uint32_t hkMemoryRouter_s_memoryRouter;
__declspec(dllimport) void* TlsGetValue(uint32_t index);
}

struct Holder {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t index;
};

struct Dispatcher;

struct VTable {
    uint64_t (__fastcall* unk00)(Dispatcher*, Holder*, uint32_t);
    uint64_t (__fastcall* unk08)(Dispatcher*, Holder*, uint32_t);
    uint64_t (__fastcall* unk10)(Dispatcher*, Holder*, uint32_t);
};

struct Dispatcher {
    VTable* vtable;
};

struct TlsBlock {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    Dispatcher* dispatcher;
};

uint64_t hknpConvexPolytopeShape_operator_delete(Holder* holder, uint64_t fallback)
{
    uint32_t arg = holder->index == 0xffff ? (uint32_t)fallback : holder->index;
    TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Dispatcher* dispatcher = tls->dispatcher;
    return dispatcher->vtable->unk10(dispatcher, holder, arg);
}
}   // namespace ns_hknpConvexPolytopeShape_operator_delete

// @f4 0x14023b2a0
namespace ns_hknpFlippedShapeCastQueryCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpFlippedShapeCastQueryCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x40);
    }
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_operator_delete

// @f4 0x14023b2e0
namespace ns_hknpShapeInstance_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeInstance_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x80);
    }
}
}   // namespace ns_hknpShapeInstance_operator_delete

// @f4 0x14023b320
namespace ns_hknpUniqueBodyIdHitCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpUniqueBodyIdHitCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x400);
    }
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_operator_delete

// @f4 0x14023b360
namespace ns_Workshop_hknpWorkshopCastCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_hknpWorkshopCastCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xb0);
    }
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_operator_delete

// @f4 0x14023b3a0
namespace ns_Workshop_hknpWorkshopIntersectCollector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void Workshop_hknpWorkshopIntersectCollector_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0xe0);
    }
}
}   // namespace ns_Workshop_hknpWorkshopIntersectCollector_operator_delete

// @f4 0x14023b410
namespace ns_BSTSmartPointer_operator_assign_Workshop {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

class BSFixedString_dtor_
{
public:
    ~BSFixedString_dtor_() throw();
    const char* data;
};

struct NamedData
{
    long refCount;
    int pad;
    BSFixedString_dtor_ first;
    BSFixedString_dtor_ second;

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

struct NamedDataPtr
{
    NamedData* ptr;

    NamedDataPtr* BSTSmartPointer_operator_assign_Workshop(NamedData** other);
};

NamedDataPtr* NamedDataPtr::BSTSmartPointer_operator_assign_Workshop(NamedData** other)
{
    NamedData* newObj = *other;
    NamedData* old = ptr;
    if (newObj != old)
    {
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        ptr = newObj;
        if (old)
        {
            if (_InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Workshop

// @f4 0x14023b490
namespace ns_BSTSmartPointer_operator_assign_Workshop_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_Workshop_2(void** self, long* rhs) {
    long* old = static_cast<long*>(*self);
    if (rhs != old) {
        if (rhs != nullptr) {
            _InterlockedIncrement(rhs);
        }
        *self = rhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            uint8_t* p = reinterpret_cast<uint8_t*>(old);
            BSFixedString_dtor(p + 0x10);
            BSFixedString_dtor(p + 8);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_Workshop_2

// @f4 0x14023b540
namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_Workshop {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpPhysicsSystemData_operator_assign_Workshop(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpPhysicsSystemData_operator_assign_Workshop

// @f4 0x14023b5d0
namespace ns_Workshop_GroundInfo_operator_assign {
void BSTArray_CopyTo_TESObjectREFR(uint64_t, uint64_t);

int64_t Workshop_GroundInfo_operator_assign(int64_t argument1,int64_t argument2)

{

  *(uint32_t *)(argument1 + 0x38) = *(uint32_t *)(argument2 + 0x38);

  *(uint32_t *)(argument1 + 0x3c) = *(uint32_t *)(argument2 + 0x3c);

  *(uint32_t *)(argument1 + 0x44) = *(uint32_t *)(argument2 + 0x44);

  *(uint8_t *)(argument1 + 0x58) = *(uint8_t *)(argument2 + 0x58);

  *(uint8_t *)(argument1 + 0x59) = *(uint8_t *)(argument2 + 0x59);

  *(uint32_t *)(argument1 + 0x48) = *(uint32_t *)(argument2 + 0x48);

  *(uint32_t *)(argument1 + 0x4c) = *(uint32_t *)(argument2 + 0x4c);

  *(uint32_t *)(argument1 + 0x50) = *(uint32_t *)(argument2 + 0x50);

  *(uint64_t *)(argument1 + 0x28) = *(uint64_t *)(argument2 + 0x28);

  *(uint8_t *)(argument1 + 0x5a) = *(uint8_t *)(argument2 + 0x5a);

  *(uint8_t *)(argument1 + 0x5b) = *(uint8_t *)(argument2 + 0x5b);

  *(uint32_t *)(argument1 + 0x40) = *(uint32_t *)(argument2 + 0x40);

  *(uint64_t *)(argument1 + 0x30) = *(uint64_t *)(argument2 + 0x30);

  *(uint32_t *)(argument1 + 0x54) = *(uint32_t *)(argument2 + 0x54);

  BSTArray_CopyTo_TESObjectREFR((uint64_t)(argument2),(uint64_t)(argument1));

  return argument1;

}
}   // namespace ns_Workshop_GroundInfo_operator_assign

// @f4 0x14023b6c0
namespace ns_BSFile_operator_shr {
class DispatchInterface_12 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke(uint64_t, uint32_t) = 0;
};

uint64_t BSFile_operator_shr(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_12*>(arg1)->Invoke(arg2, 4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = (*reinterpret_cast<const uint64_t*>(arg1 + 0x8) + callResult1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult1;
    return arg1;
}
}   // namespace ns_BSFile_operator_shr

// @f4 0x14023b6f0
namespace ns_BSFile_operator_shl_uint {
struct ObjectBase
{
    virtual uint64_t unknown000(void* context, uint32_t value);
    virtual uint64_t unknown008(void* context, uint32_t value);
    virtual uint64_t unknown010(void* context, uint32_t value);
    virtual uint64_t unknown018(void* context, uint32_t value);
    virtual uint64_t unknown020(void* context, uint32_t value);
    virtual uint64_t unknown028(void* context, uint32_t value);
    virtual uint64_t unknown030(void* context, uint32_t value);
};

struct Object : ObjectBase
{
    uint64_t unknown008;
    uint8_t unknown010[0x160];
    uint64_t unknown170;
};

Object* BSFile_operator_shl_uint(Object* object, void* context)
{
    uint64_t result = object->unknown030(context, 4);
    object->unknown008 += result;
    object->unknown170 = result;
    return object;
}
}   // namespace ns_BSFile_operator_shl_uint

// @f4 0x14023b720
namespace ns_BSFile_operator_shl_float {
struct ObjectBase
{
    virtual uint64_t unknown000(void* context, uint32_t value);
    virtual uint64_t unknown008(void* context, uint32_t value);
    virtual uint64_t unknown010(void* context, uint32_t value);
    virtual uint64_t unknown018(void* context, uint32_t value);
    virtual uint64_t unknown020(void* context, uint32_t value);
    virtual uint64_t unknown028(void* context, uint32_t value);
    virtual uint64_t unknown030(void* context, uint32_t value);
};

struct Object : ObjectBase
{
    uint64_t unknown008;
    uint8_t unknown010[0x160];
    uint64_t unknown170;
};

Object* BSFile_operator_shl_float(Object* object, void* context)
{
    uint64_t result = object->unknown030(context, 4);
    object->unknown008 += result;
    object->unknown170 = result;
    return object;
}
}   // namespace ns_BSFile_operator_shl_float

// @f4 0x14023c300
namespace ns_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_Workshop_DeletedItemInfo_operator_call

// @f4 0x14023c350
namespace ns_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PowerUtils_PowerGrid_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        PowerUtils_PowerGrid_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_PowerUtils_PowerGrid_operator_call

// @f4 0x14023c3a0
namespace ns_BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Workshop_WorkshopMenuNode_dtor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        Workshop_WorkshopMenuNode_dtor(apArg2, apArg2);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
    }
    return 1;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_Workshop_WorkshopMenuNode_operator_call

// @f4 0x14023c520
namespace ns_BSContainer_HashMapDeleter_operator_call_BSTSet {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

struct Node
{
    char pad00[8];
    char value[1];              // 0x08
};

void BSTScatterTableBase_dtor_PowerUtils_GridConnection(void* value);

int BSContainer_HashMapDeleter_operator_call_BSTSet(void* owner, void* unused, Node* node)
{
    if (node)
    {
        BSTScatterTableBase_dtor_PowerUtils_GridConnection(node->value);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSTSet

// @f4 0x14023c570
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call {
uint64_t Workshop_ExtraData_RemoveConnection(uint64_t, uint64_t, uint64_t, uint32_t, uint8_t);

uint32_t BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    Workshop_ExtraData_RemoveConnection(value4, value3, value1, 0, 1);
    return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_06d9d0e3_operator_call

// @f4 0x14023c5a0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + 0x18);
    if (!(value3 != 0)) {
        std::_Xbad_function_call();
    }
    return reinterpret_cast<DispatchInterface_21*>(value3)->Invoke();
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0befc65d_operator_call

// @f4 0x14023c5d0
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_0dd64cbf_operator_call {
namespace BSContainer {
enum ForEachResult : int;
}

class TESObjectREFR;

struct ScrapSetLambda {
    TESObjectREFR* value;
};

struct ScrapSetShim {
    ScrapSetLambda* lambda;
};

struct ScrapSetNodeVtable {
    char pad00[0x460];
    TESObjectREFR* (*Visit)(void* self, TESObjectREFR* value);
};

struct ScrapSetNode {
    ScrapSetNodeVtable* vtable;
};

void BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(TESObjectREFR* result, TESObjectREFR* const* value);

class BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3 {
public:
    // src: PC_PDB_2019 0x14023c5d0
    BSContainer::ForEachResult operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const;
};

BSContainer::ForEachResult BSTScrapSet_TESObjectREFR_ptr_SetForEachConstShimFunctor_lambda_0dd64cbfa5ecce4601ba228cc57401e3::operator()(TESObjectREFR* const& akKey, TESObjectREFR* const&) const
{
    const ScrapSetShim* shim = (const ScrapSetShim*)this;
    ScrapSetNode* node = (ScrapSetNode*)akKey;
    if (node != nullptr) {
        TESObjectREFR* value = shim->lambda->value;
        TESObjectREFR* result = node->vtable->Visit(node, value);
        BSVisit_TraverseScenegraphNPCollision_lambda_c99006e5(result, &value);
    }
    return (BSContainer::ForEachResult)1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_0dd64cbf_operator_call

// @f4 0x14023c660
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call {
uint64_t TESForm_GetFormByNumericID(uint32_t);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t callResult1 = TESForm_GetFormByNumericID(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint64_t*>(value4) = callResult1;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6);
    return value7 == static_cast<uint64_t>(0);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_6c7925db_operator_call

// @f4 0x14023c6a0
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call {
struct Object;
struct Arg1;
struct Type2_0;

struct Object
{
	Type2_0* p0;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

void PowerUtils_ConnectToRadiator(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call(Object* apThis, Arg1* apArg1)
{
	PowerUtils_ConnectToRadiator(apThis->p0->u0, apArg1->u0, apThis->p0->u8);
	return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_9c9d2e4e_operator_call

// @f4 0x14023c6d0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call {
struct Object;
struct Type1_0;
struct Arg1;
struct Type3_8;
struct Type4_0;
struct Type5_10;
struct Type6_30;
struct Type7_18;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	Type4_0* p0;
	Type3_8* p8;
	Type5_10* p10;
	Type7_18* p18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	Type6_30* p30;
};

struct Arg1
{
	unsigned int u0;
};

struct Type3_8
{
	unsigned __int64 u0;
};

struct Type4_0
{
	unsigned __int64 u0;
};

struct Type5_10
{
	unsigned __int64 u0;
};

struct Type6_30
{
	unsigned char u0;
};

struct Type7_18
{
	unsigned char u0;
};

unsigned __int64 TESForm_GetFormByNumericID(unsigned int);
unsigned char PowerUtils_PowerGrid_CollectNodesExcludingEdge(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call(Object* apThis, Arg1* apArg1)
{
	Type1_0* v0 = apThis->p0;
	unsigned __int64 r0 = TESForm_GetFormByNumericID(apArg1->u0);
	unsigned __int64 v1 = v0->p8->u0;
	unsigned __int64 v2;
	v2 = r0;
	if (v0->p0->u0 != v1 || r0 != v0->p10->u0)
	{
	unsigned char r1 = PowerUtils_PowerGrid_CollectNodesExcludingEdge(v0->u20, r0, v0->u28, v1, v0->p10->u0, (unsigned char)v0->p30->u0);
	v0->p18->u0 = (unsigned char)r1;
	v2 = r1;
	}
	return !v0->p18->u0;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_a291ff69_operator_call

// @f4 0x14023c740
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct CollectFunctor {
    uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call(void* const* item);

    ScrapPointerArray** array;
};

// Appends the item to the scrap array and keeps visiting.
uint32_t CollectFunctor::BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call(void* const* item) {
    ScrapPointerArray* target = *array;
    uint32_t index = target->base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&target->allocator), target->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = &static_cast<void**>(target->allocator.data)[index];
        new (slot) void*(*item);
    }
    return 1;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_b5d9fab4_operator_call

// @f4 0x14023c800
namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call {
// BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call: form visitor: records the form id of every form the owner accepts. Always
// continues.

struct VisitedForm
{
    unsigned char pad00[0x14];
    unsigned int formID;
};

struct FormIDList
{
    void AddUnique_unsigned_int_BSTArrayHeapAllocator(unsigned int* a_formID);
};

struct FormOwner
{
    bool PowerUtils_PowerGrid_ContainsNode(VisitedForm* a_form);

    unsigned char pad00[0x50];
    FormIDList ids;
};

struct FormIDCollector
{
    unsigned int BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call(VisitedForm** a_form);

    FormOwner** owner;
};

unsigned int FormIDCollector::BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call(VisitedForm** a_form)
{
    VisitedForm* form = *a_form;
    FormOwner** ownerRef = owner;
    if (form && (*ownerRef)->PowerUtils_PowerGrid_ContainsNode(form)) {
        unsigned int formID = form->formID;
        (*ownerRef)->ids.AddUnique_unsigned_int_BSTArrayHeapAllocator(&formID);
    }
    return 1;
}
}   // namespace ns_BSTScrapSet_SetForEachConstShimFunctor_lambda_e509066e_operator_call

// @f4 0x14023c880
namespace ns_std_Func_class_operator_call_GridAdjacencyMapNode {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_GridAdjacencyMapNode(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_GridAdjacencyMapNode

// @f4 0x14023c8a0
namespace ns_std_Func_class_operator_call_GridConnection {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_GridConnection(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_GridConnection

// @f4 0x14023c9f0
namespace ns_Workshop_FindWorkshopEditItem_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    int m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj38
{
    int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
    unsigned char m6; // +0x6
};


extern int BSUntypedPointerHandle_21_5_hNull;
extern int Workshop_CurrentPowerConnectionType;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Object*, void*);
unsigned char SplineUtils_GetClosestConnectionType(void*, void*, int, void*, void*);
void* Workshop_SetSelectedEditItem(void*, Object*, void*);
void* Workshop_QSource_PickRefUpdateEvent(int);
void* BSTEventSource_PickRefUpdateEvent_Notify(void*, void*);

void Workshop_FindWorkshopEditItem_operator_call(void* apThis, Object* ahRef, void* arContactPoint)
{
    int tmp;
    void* tmp2;
    unsigned char tmp3;
    int tmp4;
    StackObj38 tmp5;
    tmp = ahRef->m0;
    Workshop_SetSelectedEditItem(&tmp, ahRef, arContactPoint);
    tmp2 = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &tmp2);
    tmp4 = 0;
    tmp3 = 0;
    Object2* value3 = (Object2*)tmp2;
    unsigned char result3 = SplineUtils_GetClosestConnectionType(tmp2, arContactPoint, 0, &tmp4, &tmp3);
    if (result3 != 0)
    {
        int value5 = Workshop_CurrentPowerConnectionType;
        Workshop_CurrentPowerConnectionType = tmp4;
        if (tmp4 != value5)
        {
            tmp5.m4 = 0x0; tmp5.m4_hi = 0x0;
            tmp5.m6 = 1;
            tmp5.m0 = BSUntypedPointerHandle_21_5_hNull;
            void* result4 = Workshop_QSource_PickRefUpdateEvent(value5);
            BSTEventSource_PickRefUpdateEvent_Notify(result4, &tmp5);
        }
    }
    if (value3 != 0)
    {
        Object3* sub = (Object3*)&value3->m20;
        long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result6 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace ns_Workshop_FindWorkshopEditItem_operator_call

// @f4 0x14023cac0
namespace ns_SplineUtils_GatherDirectlyConnectedSplines_operator_call {
// addr: 0x14023cac0
// src: reasoned from disassembly; PC_PDB_2019 0x14023cac0 (SplineUtils::GatherDirectlyConnectedSplines call operator)

class BSScrapArrayAllocator;

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x20];
    BSHandleRefObject handleRef;
};

struct NiPointer {
    LocalTESObjectREFR* m_pObject;
};

struct LocalGatherDirectlyConnectedSplines {
    void* allocator;
    uint32_t* data;
    uint32_t capacity;
    uint32_t pad014;
    BSTArrayBase base;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, LocalTESObjectREFR*& out);

int SplineUtils_GatherDirectlyConnectedSplines_operator_call(LocalGatherDirectlyConnectedSplines* self, const uint32_t& ahSplineRef, uint32_t)
{
    LocalTESObjectREFR* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahSplineRef, raw);
    NiPointer spwireSpline;
    spwireSpline.m_pObject = raw;
    if (spwireSpline.m_pObject) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(
            reinterpret_cast<BSScrapArrayAllocator*>(self));
        uint32_t index = self->base.AddUninitialized(functor, self->capacity, 4);
        if (index != 0xffffffff) {
            uint32_t* slot = &self->data[index];
            if (slot != NULL) {
                *slot = ahSplineRef;
            }
        }
        BSHandleRefObject* ref = &spwireSpline.m_pObject->handleRef;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0) {
            ref->DeleteThis();
        }
    }
    return 1;
}
}   // namespace ns_SplineUtils_GatherDirectlyConnectedSplines_operator_call

// @f4 0x14023cc30
namespace ns_Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call {
// addr: 0x14023cc30
// src: public symbol name, PC_PDB_2019 0x14023cc30 (Workshop::RecalculateResourcesLinkedRefChildVisitor call operator)

struct BSHandleRefObject {
    virtual void V00();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct LocalTESObjectREFR {
    char pad00[0x10];
    uint32_t formFlags;
    char pad14[0x20 - 0x14];
    BSHandleRefObject handleRef;
    char pad30[0x16c - 0x30];
    uint32_t flags16c;
    uint32_t field170;
};

template <class T> struct NiPointer {
    T* m_pObject;

    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            BSHandleRefObject* ref = &m_pObject->handleRef;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
                ref->DeleteThis();
        }
    }
};

struct RefArray {
    LocalTESObjectREFR** data;
    char pad08[8];
    uint32_t count;

    LocalTESObjectREFR** begin() const { LocalTESObjectREFR** p = 0; if (count) p = data; return p; }
    LocalTESObjectREFR** end() const { LocalTESObjectREFR** p = 0; if (count) p = data + count; return p; }
};

struct TESDataHandler {
    char pad00[0x998];
    RefArray refs;
};

struct Lambda {
    NiPointer<LocalTESObjectREFR>* item;
    void* visitor;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(uint32_t& handle, LocalTESObjectREFR*& out) throw();
// Workshop::IsResourceObject
extern "C" bool Workshop_IsResourceObject(LocalTESObjectREFR* ref) throw();
// visitor helper
extern "C" int Workshop_lambda_b030d93a_operator_call(const Lambda& functor, LocalTESObjectREFR* child) throw();
extern "C" TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Visitor {
    static int Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(void* self, uint32_t& handle);
};

int Visitor::Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call(void* self, uint32_t& handle)
{
    NiPointer<LocalTESObjectREFR> spitem;
    spitem.m_pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, spitem.m_pObject);
    if (!spitem.m_pObject)
        return 1;

    uint32_t flags = spitem.m_pObject->formFlags;
    if (((uint8_t)(flags >> 11) & 1) || ((uint8_t)(flags >> 5) & 1))
        return 1;
    if (!Workshop_IsResourceObject(spitem.m_pObject))
        return 1;

    Lambda lambda;
    lambda.visitor = self;
    lambda.item = &spitem;

    TESDataHandler* dataHandler = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    uint32_t count = dataHandler->refs.count;
    LocalTESObjectREFR** it = 0;
    LocalTESObjectREFR** end = 0;
    LocalTESObjectREFR**& cur = it;
    cur = dataHandler->refs.begin();
    end = dataHandler->refs.end();
    for (; cur != end; ++cur)
    {
        LocalTESObjectREFR* child = *it;
        if (!child)
            continue;
        if (child->field170 != 9)
            continue;
        if ((uint8_t)(child->flags16c >> 1) & 1)
            continue;
        if (!Workshop_lambda_b030d93a_operator_call(lambda, child))
            return 1;
    }
    return 1;
}
}   // namespace ns_Workshop_RecalculateResourcesLinkedRefChildVisitor_operator_call

// @f4 0x14023d050
namespace ns_Workshop_RequestStoreCallback_operator_call {
// src: RTTI and modding community
class TESForm {
public:
    virtual ~TESForm();
    bool IsCreated() const;

private:
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    long refCount;
};

// src: RTTI and the reference count mask
class BSHandleRefObject : public NiRefObject {
public:
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef() {
        const long count = _InterlockedExchangeAdd(&refCount, -1) - 1;
        if ((count & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// src: RTTI and modding community
template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& event);

private:
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    BSSpinLock lock;
    bool notifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

class TESObjectCELL;
class TESBoundObject;
class BGSInventoryList;
class BSExtraData;
struct LoadedRefData;

// src: reasoned from the flag check on the workshop power connection
enum class EXTRA_FLAGS_ENUM { kSkipPowerConnectionCheck = 0x40 };

class ExtraDataList {
public:
    bool GetExtraFlag(EXTRA_FLAGS_ENUM flag) const;
};

// src: RTTI and modding community
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
    BSExtraData* GetExtraData(unsigned char type) const;

    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> actorValueEvents;
    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    NiPoint3 position;
    TESBoundObject* baseObject;
    LoadedRefData* loadedData;
    uint64_t unknownReferenceData;
    uint64_t unknownInventoryData;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
};

template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}
    explicit NiPointer(T* object) : ptr(object) {}

    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    T& operator*() const { return *ptr; }

private:
    T* ptr;
};

class HandleManager;
class Actor;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle.value == other.handle.value; }

private:
    Handle handle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);

    static T* AcquirePointer(BSPointerHandle<T>& handle) {
        NiPointer<T> object;
        GetSmartPointer(handle, object);
        return object.get();
    }
};

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    explicit BSPointerHandleSmartPointer(typename Interface::ObjectType* object)
        : NiPointer<typename Interface::ObjectType>(object) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandleManager;
typedef BSPointerHandleSmartPointer<ObjectRefHandleManager> ObjectRefSmartPointer;

class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char button) = 0;

private:
    long refCount;
};

// src: reasoned from the workshop selection update
struct PickRefUpdateEvent {
    ObjectRefHandle reference;
    bool selectionChanged;
    bool distanceChanged;
    bool connectionChanged;
};

class VatsEffectControl {
public:
    static void Disable(bool immediate);
};

namespace PowerUtils {
bool ItemIsPowerConnection(const TESObjectREFR& reference);
}

namespace Workshop {

// src: PC_PDB_2019 0x14023d050
struct ContextData {
    explicit ContextData(const Actor& actor);

private:
    const Actor* actor;
    TESObjectREFR* workshop;
    TESObjectCELL* cell;
    NiPoint3 position;
    NiPoint3 rotation;
};

class WorkshopMenuNode;
class ExtraData;

class RequestStoreCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char acButtonPressed);

private:
    ObjectRefSmartPointer hStoreRef;
    const ContextData Context;
};

void CheckPowerConnection(ExtraData& extra, TESObjectREFR& item);
void FindAndRemoveHolotapeFromTerminal(TESObjectREFR& item);
void DestroyItem(const ContextData& context, ObjectRefSmartPointer& item, bool store,
                 bool awardResources, bool playEffects);
WorkshopMenuNode* GetSelectedWorkshopMenuNode(unsigned row, unsigned& column);
bool GetAvailableCount(unsigned& total, unsigned row, unsigned column);
void ToggleEditMode(const ContextData& context);

template <class Event>
BSTEventSource<Event>& QSource();

} // namespace Workshop

extern ObjectRefHandle Workshop_hCurrentWorkshop;
extern ObjectRefHandle Workshop_hPlacementItem;
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;
extern unsigned short Workshop_uiCurrentRow;
extern bool Workshop_bActiveEdit;
extern Actor* pPlayer_2;

// src: PC_PDB_2019 0x14023d050
void Workshop::RequestStoreCallback::operator()(char acButtonPressed)
{
    TESObjectREFR* storeRef = hStoreRef.get();
    if (storeRef) {
        storeRef->IncRef();
    }
    ObjectRefSmartPointer spstoreRef(storeRef);
    if (acButtonPressed == 0 && storeRef) {
        TESObjectREFR& item = *storeRef;
        if (!item.IsCreated() && PowerUtils::ItemIsPowerConnection(item) &&
            !item.extraList->GetExtraFlag(EXTRA_FLAGS_ENUM::kSkipPowerConnectionCheck)) {
            TESObjectREFR* workshop = ObjectRefHandleManager::AcquirePointer(Workshop_hCurrentWorkshop);
            if (workshop) {
                BSExtraData* extra = workshop->GetExtraData(0xbf);
                if (extra) {
                    CheckPowerConnection(reinterpret_cast<ExtraData&>(*extra), item);
                }
                workshop->DecRef();
            }
        }

        FindAndRemoveHolotapeFromTerminal(item);
        DestroyItem(Context, spstoreRef, true, false, false);

        TESObjectREFR* currentRef = ObjectRefHandleManager::AcquirePointer(Workshop_hPlacementItem);
        if (hStoreRef.get() == currentRef) {
            VatsEffectControl::Disable(true);
            Workshop_hPlacementItem = BSUntypedPointerHandle_21_5_hNull;
        }

        unsigned column = 0;
        unsigned total = 0;
        if (GetSelectedWorkshopMenuNode(Workshop_uiCurrentRow, column) &&
            GetAvailableCount(total, Workshop_uiCurrentRow, column) && total != 0 &&
            (Workshop_hPlacementItem == BSUntypedPointerHandle_21_5_hNull || !Workshop_bActiveEdit)) {
            const ContextData workshopContext(*pPlayer_2);
            ToggleEditMode(workshopContext);
        }
        if (currentRef) {
            currentRef->DecRef();
        }
    }

    PickRefUpdateEvent tempEvent;
    tempEvent.distanceChanged = false;
    tempEvent.connectionChanged = false;
    tempEvent.selectionChanged = true;
    tempEvent.reference = Workshop_hPlacementItem;
    QSource<PickRefUpdateEvent>().Notify(tempEvent);
    if (storeRef) {
        storeRef->DecRef();
    }
}
}   // namespace ns_Workshop_RequestStoreCallback_operator_call

// @f4 0x14023d290
namespace ns_Workshop_RunBedChecksLinkedRefChildVisitor_operator_call {
struct Lk23d290Sub {
    void **vtbl;
    long refs;
};

struct Lk23d290Obj {
    char pad00[0x20];
    Lk23d290Sub sub;
};

int Workshop_CheckBed(Lk23d290Obj *obj);
int BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void *a, Lk23d290Obj **out);

int Workshop_RunBedChecksLinkedRefChildVisitor_operator_call(void *unused, void *ctx)
{
    Lk23d290Obj *p = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ctx, &p);
    Lk23d290Obj *obj = p;
    if (obj) {
        Workshop_CheckBed(obj);
        Lk23d290Sub *sub = &obj->sub;
        if (((_InterlockedExchangeAdd(&sub->refs, -1) - 1) & 0x3ff) == 0) {
            ((void (*)(void *))sub->vtbl[1])(sub);
        }
    }
    return 1;
}
}   // namespace ns_Workshop_RunBedChecksLinkedRefChildVisitor_operator_call

// @f4 0x14023d4b0
namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct {
    RefCounted* ptr;
};

extern "C" NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(NiPointer_TESObjectREFR_scalar_deleting_dtor_Struct* self, int flags)
{
    RefCounted* obj = self->ptr;
    if (obj != nullptr) {
        RefCounted* base = reinterpret_cast<RefCounted*>(
            reinterpret_cast<uint8_t*>(obj) + 0x20);
        long prev = _InterlockedExchangeAdd(&base->refCount, -1);
        if (((prev - 1) & 0x3ff) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(base->vtable[1]);
            dtor(base);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR

// @f4 0x14023d530
namespace ns_BSTArray_scalar_deleting_dtor_BSTTuple3 {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_BSTTuple3(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_BSTTuple3

// @f4 0x14023d5b0
namespace ns_BSTArray_scalar_deleting_dtor_TESBoundObject {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_dtor_TESBoundObject(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_TESBoundObject

// @f4 0x14023d630
namespace ns_BSTEventSink_Bleedout_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_Bleedout_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_Bleedout_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_Bleedout_Event_vftable;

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
}   // namespace ns_BSTEventSink_Bleedout_Event_scalar_deleting_dtor

// @f4 0x14023d680
namespace ns_BSTEventSink_LocationLinked_Event_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_LocationLinked_Event_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_LocationLinked_Event_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_LocationLinked_Event_vftable;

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
}   // namespace ns_BSTEventSink_LocationLinked_Event_scalar_deleting_dtor

// @f4 0x14023d6d0
namespace ns_BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_TESHarvestEvent_ItemHarvested_vftable;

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
}   // namespace ns_BSTEventSink_TESHarvestEvent_ItemHarvested_scalar_deleting_dtor

// @f4 0x14023d720
namespace ns_BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESDestructionStageChangedEvent;
template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);

    BSTEventSink* BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor(uint32_t flags);
};

template<>
BSTEventSink<TESDestructionStageChangedEvent>*
BSTEventSink<TESDestructionStageChangedEvent>::BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink::~BSTEventSink();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTEventSink_TESDestructionStageChangedEvent_scalar_deleting_dtor

// @f4 0x14023d770
namespace ns_BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor {
struct MemoryManager;
struct TESOpenCloseEvent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESOpenCloseEvent>* BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor(BSTEventSink<TESOpenCloseEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESOpenCloseEvent_scalar_deleting_dtor

// @f4 0x14023d7c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSet {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTSet(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTSet(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTSet

// @f4 0x14023d810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple3 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple3(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple3(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSTTuple3

// @f4 0x14023d860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PowerUtils_GridConnection {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* table, int* value);
void MemoryManager_Deallocate(unsigned char* table, Object* object, int index);

Object* BSTScatterTableEntry_scalar_deleting_dtor_PowerUtils_GridConnection(Object* object, uint8_t flags)
{
    object->unknown008 = 0;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_PowerUtils_GridConnection

// @f4 0x14023d8b0
namespace ns_BSTSet_scalar_deleting_dtor_PowerUtils {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_PowerUtils_GridConnection(void*, int);

void* BSTSet_scalar_deleting_dtor_PowerUtils(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_PowerUtils_GridConnection((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSet_scalar_deleting_dtor_PowerUtils

// @f4 0x14023d910
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSConnectPoint {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

Object* BSTSmartPointer_scalar_deleting_dtor_BSConnectPoint(Object* apArg1, int apArg2)
{
    void* value6 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object2* value = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m0) == 0)
        {
            BSFixedString_dtor(&value->m10);
            BSFixedString_dtor(&value->m8);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
        value6 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BSConnectPoint

// @f4 0x14023d9c0
namespace ns_std_Func_base_scalar_deleting_dtor_GridAdjacencyMapNode {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_base_scalar_deleting_dtor_GridAdjacencyMapNode(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_GridAdjacencyMapNode

// @f4 0x14023da10
namespace ns_std_Func_base_scalar_deleting_dtor_GridConnection {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

// std::_Func_base<BSContainer::ForEachResult, const PowerUtils::GridConnection&> vtable.  src: RTTI
extern const void* std_Func_base_vftable_GridConnection[];

// The callable base of a std::function<ForEachResult (const GridConnection&)>.  src: RTTI
struct GridConnectionFuncBase {
    const void* const* vtable;

    GridConnectionFuncBase* std_Func_base_scalar_deleting_dtor_GridConnection(uint32_t flags);
};

// Scalar deleting destructor: restores the base vtable and frees the block when asked.
GridConnectionFuncBase* GridConnectionFuncBase::std_Func_base_scalar_deleting_dtor_GridConnection(uint32_t flags)
{
    vtable = std_Func_base_vftable_GridConnection;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_GridConnection

// @f4 0x14023da60
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_054c0f92 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_054c0f92(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_054c0f92

// @f4 0x14023dab0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0fbe6c20 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridConnection;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_0fbe6c20(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridConnection;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_0fbe6c20

// @f4 0x14023db00
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1e2e2f32 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_1e2e2f32(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_1e2e2f32

// @f4 0x14023db50
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8ecb0e8b {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_8ecb0e8b(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_8ecb0e8b

// @f4 0x14023dba0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_929d9fe2 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridConnection;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_929d9fe2(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridConnection;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_929d9fe2

// @f4 0x14023dbf0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_9656ec23 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridConnection;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_9656ec23(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridConnection;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_9656ec23

// @f4 0x14023dc40
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_99b9e662 {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const uint8_t std_Func_base_vftable_GridConnection[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct GridConnectionCallable
{
    const void* dispatch;
};

GridConnectionCallable* std_Func_impl_scalar_deleting_dtor_lambda_99b9e662(GridConnectionCallable* callable, uint32_t deletionFlags)
{
    callable->dispatch = std_Func_base_vftable_GridConnection;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callable, false);
    }
    return callable;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_99b9e662

// @f4 0x14023dc90
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a3113fde {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_a3113fde(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_a3113fde

// @f4 0x14023dce0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ad2bacf6 {
struct MemoryManager;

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

namespace BSContainer
{
    // Whether a container walk goes on.  src: RTTI
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

namespace PowerUtils
{
    struct GridAdjacencyMapNode;  // src: RTTI
}

// The stored callable of a std::function<BSContainer::ForEachResult(PowerUtils::GridAdjacencyMapNode&)>.
class AdjacencyNodeCallback : public std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>
{
public:
    AdjacencyNodeCallback* std_Func_impl_scalar_deleting_dtor_lambda_ad2bacf6(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
AdjacencyNodeCallback* AdjacencyNodeCallback::std_Func_impl_scalar_deleting_dtor_lambda_ad2bacf6(uint32_t flags)
{
    this->std::_Func_base<BSContainer::ForEachResult, PowerUtils::GridAdjacencyMapNode&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_ad2bacf6

// @f4 0x14023dd30
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c29ad068 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_c29ad068(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c29ad068

// @f4 0x14023dd80
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e0e04721 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_e0e04721(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_e0e04721

// @f4 0x14023ddd0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f84b8c60 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char std_Func_base_vftable_GridAdjacencyMapNode;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* std_Func_impl_scalar_deleting_dtor_lambda_f84b8c60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &std_Func_base_vftable_GridAdjacencyMapNode;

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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_f84b8c60

// @f4 0x14023de20
namespace ns_Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor {
// The SDK headers are not reachable from the checker's include path — declare
// the import directly so the call binds to the image's __imp_ thunk.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Initializes the base object in place; when the request flag is set, hands
// the finished object to the thread's registry with its record size.
hkBaseObject* Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_CheckBuildRadiusCollector_scalar_deleting_dtor

// @f4 0x14023de60
namespace ns_Workshop_ForwardCastCollector_scalar_deleting_dtor {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Twin of the base-object initializer for its sibling allocation site.
hkBaseObject* Workshop_ForwardCastCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_ForwardCastCollector_scalar_deleting_dtor

// @f4 0x14023dea0
namespace ns_Workshop_GroundIntersectCollector_scalar_deleting_dtor {
// Declare the import directly: the checker's include path lacks the SDK um headers.
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

// Private stand-ins (Q5 debt).
class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

struct ObjectRegisterer {
    virtual void open();
    virtual void close();
    virtual void registerObject(void* object, unsigned int size);   // vft[2] = +0x10
};

extern unsigned int hkMemoryRouter_s_memoryRouter;   // slot index into the per-thread block

// Third allocation site of the base-object initializer.
hkBaseObject* Workshop_GroundIntersectCollector_scalar_deleting_dtor(hkBaseObject* self, unsigned char flags)
{
    self->hkBaseObject::hkBaseObject();

    if ((flags & 1) != 0) {
        void* threadBlock = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ObjectRegisterer* registrar = *reinterpret_cast<ObjectRegisterer**>(
            static_cast<char*>(threadBlock) + 0x58);
        registrar->registerObject(self, 0xA0);
    }

    return self;
}
}   // namespace ns_Workshop_GroundIntersectCollector_scalar_deleting_dtor

// @f4 0x14023dee0
namespace ns_ExamineConfirmMenu_ICallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ExamineConfirmMenu_ICallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExamineConfirmMenu_ICallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ExamineConfirmMenu_ICallback_vftable;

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
}   // namespace ns_ExamineConfirmMenu_ICallback_scalar_deleting_dtor

// @f4 0x14023df30
namespace ns_IMessageBoxCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IMessageBoxCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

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
}   // namespace ns_IMessageBoxCallback_scalar_deleting_dtor

// @f4 0x14023df80
namespace ns_Workshop_MainStatusHandler_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char Workshop_MainStatusHandler_vftable[];
    extern char BSTEventSink_MainStatus_StageEvent_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct Workshop_MainStatusHandler_scalar_deleting_dtor {
    void* vptr;

    Workshop_MainStatusHandler_scalar_deleting_dtor(int flag);
};

Workshop_MainStatusHandler_scalar_deleting_dtor::Workshop_MainStatusHandler_scalar_deleting_dtor(int flag)
{
    vptr = Workshop_MainStatusHandler_vftable;
    MainStatus_UnregisterForStageEvents(this);
    vptr = BSTEventSink_MainStatus_StageEvent_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_Workshop_MainStatusHandler_scalar_deleting_dtor

// @f4 0x14023dff0
namespace ns_PowerUtils_PowerGrid_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void PowerUtils_PowerGrid_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* PowerUtils_PowerGrid_scalar_deleting_dtor(void* object, uint32_t flags)
{
    PowerUtils_PowerGrid_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_PowerUtils_PowerGrid_scalar_deleting_dtor

// @f4 0x14023e050
namespace ns_Workshop_RequestRepairCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IMessageBoxCallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Workshop_RequestRepairCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IMessageBoxCallback_vftable;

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
}   // namespace ns_Workshop_RequestRepairCallback_scalar_deleting_dtor

// @f4 0x14023e0a0
namespace ns_Workshop_RequestScrapCallback_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ExamineConfirmMenu_ICallback_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* Workshop_RequestScrapCallback_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ExamineConfirmMenu_ICallback_vftable;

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
}   // namespace ns_Workshop_RequestScrapCallback_scalar_deleting_dtor

// @f4 0x14023e0f0
namespace ns_Workshop_RequestStoreCallback_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IMessageBoxCallback_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* Workshop_RequestStoreCallback_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m10->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = IMessageBoxCallback_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Workshop_RequestStoreCallback_scalar_deleting_dtor

// @f4 0x14023e170
namespace ns_Workshop_WorkshopMenuNode_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void Workshop_WorkshopMenuNode_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* Workshop_WorkshopMenuNode_scalar_deleting_dtor(void* object, uint32_t flags)
{
    Workshop_WorkshopMenuNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_Workshop_WorkshopMenuNode_scalar_deleting_dtor

// @f4 0x14023e1d0
namespace ns_Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct TESOpenCloseEvent;
struct TESDestructionStageChangedEvent;
namespace TESHarvestEvent { struct ItemHarvested; }
namespace LocationLinked { struct Event; }
namespace Bleedout { struct Event; }

template<class Event>
struct BSTEventSink
{
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, void* source);
};

struct WorkshopReferenceEventSink :
    BSTEventSink<TESOpenCloseEvent>,
    BSTEventSink<TESDestructionStageChangedEvent>,
    BSTEventSink<TESHarvestEvent::ItemHarvested>,
    BSTEventSink<LocationLinked::Event>,
    BSTEventSink<Bleedout::Event>
{
    WorkshopReferenceEventSink* Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor(uint32_t flags);
};

WorkshopReferenceEventSink* WorkshopReferenceEventSink::Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor(uint32_t flags)
{
    this->BSTEventSink<Bleedout::Event>::~BSTEventSink();
    this->BSTEventSink<LocationLinked::Event>::~BSTEventSink();
    this->BSTEventSink<TESHarvestEvent::ItemHarvested>::~BSTEventSink();
    this->BSTEventSink<TESDestructionStageChangedEvent>::~BSTEventSink();
    this->BSTEventSink<TESOpenCloseEvent>::~BSTEventSink();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_Workshop_WorkshopReferenceEventSink_scalar_deleting_dtor

// @f4 0x14023e250
namespace ns_hknpAnyHitCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpAnyHitCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpAnyHitCollector_scalar_deleting_dtor

// @f4 0x14023e290
namespace ns_hknpCapsuleShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShape_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCapsuleShape_scalar_deleting_dtor

// @f4 0x14023e2f0
namespace ns_Workshop_hknpCheckShelterHitsCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCheckShelterHitsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    Workshop_hknpCheckShelterHitsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x410);
    }
    return self;
}
}   // namespace ns_Workshop_hknpCheckShelterHitsCollector_scalar_deleting_dtor

// @f4 0x14023e340
namespace ns_Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

namespace Workshop {

class hknpClosestConnectPointCollector {
public:
    virtual ~hknpClosestConnectPointCollector();
};

} // namespace Workshop

// src: PC_PDB_2019 0x14023e340
void* Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor(Workshop::hknpClosestConnectPointCollector* self, unsigned int flags) {
    self->Workshop::hknpClosestConnectPointCollector::~hknpClosestConnectPointCollector();
    if ((flags & 1) != 0 && self != nullptr) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, 0x400);
    }
    return self;
}
}   // namespace ns_Workshop_hknpClosestConnectPointCollector_scalar_deleting_dtor

// @f4 0x14023e390
namespace ns_hknpConvexPolytopeShape_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

struct hkMemoryRouter {
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

class hknpShape {
public:
    ~hknpShape();

    void* vftable;
    uint16_t m_unk08;
    uint16_t m_memSizeAndFlags;
    uint8_t pad0C[0x44];
};

// src: PC_PDB_2019 0x14023e390
void* hknpConvexPolytopeShape_scalar_deleting_dtor(hknpShape* self, unsigned int flags) {
    self->~hknpShape();
    if (flags & 1) {
        uint16_t memSize = self->m_memSizeAndFlags;
        int size = (memSize == 0xffff) ? 0x50 : static_cast<int>(memSize);
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->m_heap->blockFree(self, size);
    }
    return self;
}
}   // namespace ns_hknpConvexPolytopeShape_scalar_deleting_dtor

// @f4 0x14023e3f0
namespace ns_Workshop_hknpCountIntersectingRefsCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void Workshop_hknpCountIntersectingRefsCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    Workshop_hknpCountIntersectingRefsCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace ns_Workshop_hknpCountIntersectingRefsCollector_scalar_deleting_dtor

// @f4 0x14023e440
namespace ns_hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable[];
extern "C" void* (*imp_TlsGetValue)(uint32_t index);

struct BaseObject
{
    void** vfptr;
};

struct Tracker
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t flags) = 0;
};

struct TlsData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    Tracker* tracker;
};

BaseObject* hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor(BaseObject* object, uint8_t flag)
{
    object->vfptr = hkBaseObject_vftable;

    if (flag & 1)
    {
        Tracker* tracker = ((TlsData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter))->tracker;
        tracker->unk10(object, 0x40);
    }

    return object;
}
}   // namespace ns_hknpFlippedShapeCastQueryCollector_scalar_deleting_dtor

// @f4 0x14023e480
namespace ns_hknpShapeInstance_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x50];
    void* m50; // +0x50
};

struct Object2
{
    uint8_t pad0[0x58];
    Object3* m58; // +0x58
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(Object*, int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

Object* hknpShapeInstance_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m50 != 0)
    {
        HkRemoveReference(apArg1->m50);
    }
    apArg1->m50 = 0;
    if ((apArg2 & 1) != 0)
    {
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->vf2(apArg1, 0x80);
    }
    return apArg1;
}
}   // namespace ns_hknpShapeInstance_scalar_deleting_dtor

// @f4 0x14023e510
namespace ns_hknpUniqueBodyIdHitCollector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpUniqueBodyIdHitCollector_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hknpUniqueBodyIdHitCollector_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x400);
    }
    return self;
}
}   // namespace ns_hknpUniqueBodyIdHitCollector_scalar_deleting_dtor

// @f4 0x14023e560
namespace ns_Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable;
extern void* (*imp_TlsGetValue)(uint32_t);

struct BaseObject
{
    void* vtable;
};

struct HeapManager
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(void* object, uint32_t size) = 0;
};

struct ThreadData
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    HeapManager* heapManager;
};

BaseObject* Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor(BaseObject* object, uint8_t flags)
{
    object->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        ThreadData* threadData = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
        threadData->heapManager->unk10(object, 0xb0);
    }

    return object;
}
}   // namespace ns_Workshop_hknpWorkshopCastCollector_scalar_deleting_dtor

// @f4 0x14023e610
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<16> allocator;  // 00
    BSTArrayBase base;                        // 18

    uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Add

// @f4 0x14023e690
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_Add

// @f4 0x14023e6f0
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add(Workshop_MatchingConnectPoint* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t Workshop_MatchingConnectPointPtrArray::BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add(Workshop_MatchingConnectPoint* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(Workshop_MatchingConnectPoint*));
    if (index != (uint32_t)-1) {
        new (&static_cast<Workshop_MatchingConnectPoint**>(data)[index]) Workshop_MatchingConnectPoint*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Add

// @f4 0x14023e750
namespace ns_BSTArray_Add_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::BSTArray_Add_BuildableAreaEvent(BSTEventSinkWorkshop_BuildableAreaEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_BuildableAreaEvent**>(data)[index]) BSTEventSinkWorkshop_BuildableAreaEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BuildableAreaEvent

// @f4 0x14023e7b0
namespace ns_BSTArray_Add_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::BSTArray_Add_ItemDestroyedEvent(BSTEventSinkWorkshop_ItemDestroyedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemDestroyedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemDestroyedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ItemDestroyedEvent

// @f4 0x14023e810
namespace ns_BSTArray_Add_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::BSTArray_Add_ItemGrabbedEvent(BSTEventSinkWorkshop_ItemGrabbedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemGrabbedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemGrabbedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ItemGrabbedEvent

// @f4 0x14023e870
namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemMovedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemMovedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemMovedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemMovedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemMovedEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023e8d0
namespace ns_BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemPlacedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_ItemPlacedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemPlacedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemPlacedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_ItemPlacedEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023e930
namespace ns_BSTArray_Add_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::BSTArray_Add_ItemRepairedEvent(BSTEventSinkWorkshop_ItemRepairedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemRepairedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemRepairedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ItemRepairedEvent

// @f4 0x14023e990
namespace ns_BSTArray_Add_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::BSTArray_Add_ItemScrappedEvent(BSTEventSinkWorkshop_ItemScrappedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_ItemScrappedEvent**>(data)[index]) BSTEventSinkWorkshop_ItemScrappedEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ItemScrappedEvent

// @f4 0x14023e9f0
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefUpdateEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add(BSTEventSinkPickRefUpdateEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkPickRefUpdateEvent**>(data)[index]) BSTEventSinkPickRefUpdateEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023ea50
namespace ns_BSTArray_Add_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::BSTArray_Add_PlacementStatusEvent(BSTEventSinkWorkshop_PlacementStatusEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PlacementStatusEvent**>(data)[index]) BSTEventSinkWorkshop_PlacementStatusEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlacementStatusEvent

// @f4 0x14023eab0
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOffEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOffEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOffEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOffEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOffEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023eb10
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOnEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_PowerOnEventPtrArray::BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add(BSTEventSinkWorkshop_PowerOnEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_PowerOnEvent**>(data)[index]) BSTEventSinkWorkshop_PowerOnEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Add

// @f4 0x14023eb70
namespace ns_BSTArray_Add_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkWorkshop_WorkshopModeEventPtrArray::BSTArray_Add_WorkshopModeEvent(BSTEventSinkWorkshop_WorkshopModeEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkWorkshop_WorkshopModeEvent**>(data)[index]) BSTEventSinkWorkshop_WorkshopModeEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_WorkshopModeEvent

// @f4 0x14023ebd0
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add(PowerUtils_PowerGrid* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t PowerUtils_PowerGridPtrArray::BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add(PowerUtils_PowerGrid* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(PowerUtils_PowerGrid*));
    if (index != (uint32_t)-1) {
        new (&static_cast<PowerUtils_PowerGrid**>(data)[index]) PowerUtils_PowerGrid*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_Add

// @f4 0x14023ec30
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Add

// @f4 0x14023ec90
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Add

// @f4 0x14023ecf0
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop(BhkNPCollisionObject* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BhkNPCollisionObjectPtrArray::BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop(BhkNPCollisionObject* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BhkNPCollisionObject*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BhkNPCollisionObject**>(data)[index]) BhkNPCollisionObject*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Add_Workshop

// @f4 0x14023ed50
namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_Add {
// BSTTuple<TESBoundObject*,uint>
struct BSTTupleTESBoundObjectUint {
    BSTTupleTESBoundObjectUint(const BSTTupleTESBoundObjectUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleTESBoundObjectUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleTESBoundObjectUintArray::Add(const BSTTupleTESBoundObjectUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleTESBoundObjectUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleTESBoundObjectUint*>(data)[index]) BSTTupleTESBoundObjectUint(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_TESBoundObject_unsigned_int_BSTArrayHeapAllocator_Add

// @f4 0x14023edb0
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Add

// @f4 0x14023ee10
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add {
__declspec(align(16)) struct NiMatrix3
{
    float entry[3][4];

    NiMatrix3(const NiMatrix3& other)
    {
        _mm_store_ps(entry[0], _mm_load_ps(other.entry[0]));
        _mm_store_ps(entry[1], _mm_load_ps(other.entry[1]));
        _mm_store_ps(entry[2], _mm_load_ps(other.entry[2]));
    }
};

__declspec(align(16)) struct NiTransform
{
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform(const NiTransform& other) : rotate(other.rotate), scale(1.0f)
    {
        _mm_store_ps(&translate.x, _mm_load_ps(&other.translate.x));
    }
};

struct TransformItem
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    NiTransform transform;
    uint32_t unk60;
};

struct TransformItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add(const TransformItem& item);
};

// Appends a copy of item and returns its index, or -1 when the array could not grow.
uint32_t TransformItemArray::BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add(const TransformItem& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(TransformItem));
    if (index != 0xFFFFFFFF)
        new (static_cast<TransformItem*>(data) + index) TransformItem(item);
    return index;
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Add

// @f4 0x14023eec0
namespace ns_BSTArray_Add_Workshop {
// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::Add(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Workshop

// @f4 0x14023ef20
namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager {
class TESObjectREFR {
public:
    uint8_t pad00[0x28];
    long refCount;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface;

template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* ptr = rhs.m_pObject;
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        m_pObject = ptr;
    }

    T* m_pObject;
};

template <class Interface>
class BSPointerHandleSmartPointer;

template <>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >
    : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs)
        : NiPointer<TESObjectREFR>(rhs) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x14023ef20
template <>
unsigned int BSTArray<
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >,
    BSScrapArrayAllocator>::Add(
    const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >& aValue) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> >));
    if (index != static_cast<unsigned int>(-1)) {
        typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > Elem;
        Elem* slot = static_cast<Elem*>(data) + index;
        new (slot) Elem(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager

// @f4 0x14023ef90
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop

// @f4 0x14023efc0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Reserve_Workshop(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Add_Workshop_2

// @f4 0x14023eff0
namespace ns_BSTObjectArena_Add_PowerUtils {
uint64_t BSTObjectArena_Reserve_PowerUtils();

uint32_t BSTObjectArena_Add_PowerUtils(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve_PowerUtils();
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(callResult1) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x4) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
        *reinterpret_cast<uint32_t*>(callResult1 + 0x8) = value6;
        const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value8 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace ns_BSTObjectArena_Add_PowerUtils

// @f4 0x14023f030
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop {
void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop

// @f4 0x14023f060
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2 {
void* BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(void*, void*);

int BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Reserve(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Add_Workshop_2

// @f4 0x14023f090
namespace ns_PowerUtils_PowerGrid_AddEdge_uint {
struct LinkTable;

void PowerUtils_PowerGrid_AddEdgeToNode(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags);

// Applies the link operation in both directions between two distinct entries.
void PowerUtils_PowerGrid_AddEdge_uint(LinkTable* table, uint32_t first, uint32_t second, uint32_t flags)
{
    if (first != second)
    {
        PowerUtils_PowerGrid_AddEdgeToNode(table, first, second, flags);
        PowerUtils_PowerGrid_AddEdgeToNode(table, second, first, flags);
    }
}
}   // namespace ns_PowerUtils_PowerGrid_AddEdge_uint

// @f4 0x14023f0e0
namespace ns_PowerUtils_PowerGrid_AddEdge_TESObjectREFR {
struct Arg3;
struct Arg2;
struct Arg1;

struct Arg3
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg2
{
	char pad00[0x14];
	unsigned int u14;
};

struct Arg1
{
	char pad00[0x14];
	unsigned int u14;
};

void PowerUtils_PowerGrid_AddEdgeToNode(unsigned __int64, unsigned int, unsigned int, unsigned int);

void PowerUtils_PowerGrid_AddEdge_TESObjectREFR(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2, Arg3* apArg3)
{
	unsigned int v0;
	if (apArg3)
	{
	v0 = apArg3->u14;
	}
	else
	{
	v0 = 0;
	}
	unsigned int v1 = apArg2->u14;
	unsigned int v2 = apArg1->u14;
	if (v2 != v1)
	{
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v2, v1, v0);
	PowerUtils_PowerGrid_AddEdgeToNode(auiArg0, v1, v2, v0);
	}
}
}   // namespace ns_PowerUtils_PowerGrid_AddEdge_TESObjectREFR

// @f4 0x14023f450
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x10>, public BSTArrayBase {
public:
    uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_AddUninitialized

// @f4 0x14023f490
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_AddUninitialized {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_DeletedItemInfoPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_DeletedItemInfo*));
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14023f4d0
namespace ns_BSTArray_AddUninitialized_MatchingConnectPoint {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_MatchingConnectPointPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_MatchingConnectPoint*));
}
}   // namespace ns_BSTArray_AddUninitialized_MatchingConnectPoint

// @f4 0x14023f510
namespace ns_BSTArray_AddUninitialized_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_BuildableAreaEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_BuildableAreaEvent

// @f4 0x14023f550
namespace ns_BSTArray_AddUninitialized_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemDestroyedEvent

// @f4 0x14023f590
namespace ns_BSTArray_AddUninitialized_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemGrabbedEvent

// @f4 0x14023f5d0
namespace ns_BSTArray_AddUninitialized_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemMovedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemMovedEvent

// @f4 0x14023f610
namespace ns_BSTArray_AddUninitialized_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemPlacedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemPlacedEvent

// @f4 0x14023f650
namespace ns_BSTArray_AddUninitialized_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemRepairedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemRepairedEvent

// @f4 0x14023f690
namespace ns_BSTArray_AddUninitialized_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_ItemScrappedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_ItemScrappedEvent

// @f4 0x14023f6d0
namespace ns_BSTArray_AddUninitialized_PickRefUpdateEvent {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPickRefUpdateEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPickRefUpdateEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PickRefUpdateEvent

// @f4 0x14023f710
namespace ns_BSTArray_AddUninitialized_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PlacementStatusEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PlacementStatusEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PlacementStatusEvent

// @f4 0x14023f750
namespace ns_BSTArray_AddUninitialized_PowerOffEvent {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PowerOffEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PowerOffEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PowerOffEvent

// @f4 0x14023f790
namespace ns_BSTArray_AddUninitialized_PowerOnEvent {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_PowerOnEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_PowerOnEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_PowerOnEvent

// @f4 0x14023f7d0
namespace ns_BSTArray_AddUninitialized_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkWorkshop_WorkshopModeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkWorkshop_WorkshopModeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_WorkshopModeEvent

// @f4 0x14023f810
namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_AddUninitialized {
struct PowerUtils_PowerGrid;  // PowerUtils::PowerGrid

// BSTArray<PowerUtils::PowerGrid*, BSTArrayHeapAllocator>
struct PowerUtils_PowerGridPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PowerUtils_PowerGridPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(PowerUtils_PowerGrid*));
}
}   // namespace ns_BSTArray_PowerUtils_PowerGrid_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14023f850
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized {
struct TESObjectREFR;  // TESObjectREFR
class ScrapHeap;

// BSTArray<TESObjectREFR*, BSScrapArrayAllocator>
struct TESObjectREFRPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_AddUninitialized

// @f4 0x14023f890
namespace ns_BSTArray_AddUninitialized_WorkshopMenuNode {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_WorkshopMenuNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Workshop_WorkshopMenuNode*));
}
}   // namespace ns_BSTArray_AddUninitialized_WorkshopMenuNode

// @f4 0x14023f8d0
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_AddUninitialized_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkNPCollisionObjectPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_AddUninitialized_Workshop

// @f4 0x14023f910
namespace ns_BSTArray_AddUninitialized_BSTTuple3_TESObjectREFR {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTuple3TESObjectREFRFloatUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSTTuple3<TESObjectREFR*,float,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple3_TESObjectREFR

// @f4 0x14023f950
namespace ns_BSTArray_AddUninitialized_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESBoundObjectUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator

// @f4 0x14023f990
namespace ns_BSTArray_AddUninitialized_BSTTuple_TESBoundObject {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESBoundObjectUintArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESBoundObject*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_TESBoundObject

// @f4 0x14023f9d0
namespace ns_BSTArray_AddUninitialized_BSTTuple_TESForm_uint_BSScrapArrayAllocator {
struct BSTTupleTESFormUint;  // BSTTuple<TESForm*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<TESForm*,uint>, BSScrapArrayAllocator>
struct BSTTupleTESFormUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleTESFormUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<TESForm*,uint>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_TESForm_uint_BSScrapArrayAllocator

// @f4 0x14023fa10
namespace ns_BSTArray_AddUninitialized_PowerUtils {
struct PowerUtils_GridConnection;  // PowerUtils::GridConnection
class ScrapHeap;

// BSTArray<PowerUtils::GridConnection, BSScrapArrayAllocator>
struct PowerUtils_GridConnectionArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t PowerUtils_GridConnectionArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(PowerUtils::GridConnection) */);
}
}   // namespace ns_BSTArray_AddUninitialized_PowerUtils

// @f4 0x14023fa50
namespace ns_BSTArray_AddUninitialized_MovingStackedItem {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Workshop_MovingStackedItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 112  /* sizeof(Workshop::MovingStackedItem) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovingStackedItem

// @f4 0x14023fa90
namespace ns_BSTArray_AddUninitialized_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x14023fad0
namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR {
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManager;  // BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>
class ScrapHeap;

// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>, BSScrapArrayAllocator>
struct BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManagerArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPointerHandleSmartPointerBSPointerHandleManagerInterfaceTESObjectREFRHandleManagerArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR

// @f4 0x14023fb10
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTSet {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>>
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSTSet(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSTSet(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTSet

// @f4 0x14023fb60
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple3 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>>
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSTTuple3(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSTTuple3(uint32_t count)
{
    return GetMemoryManager().MemoryManager_Allocate(count * sizeof(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSTTuple3

// @f4 0x14023fbb0
namespace ns_BSTScatterTableHeapAllocator_Allocate_PowerUtils_GridConnection {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_PowerUtils_GridConnection(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_PowerUtils_GridConnection

// @f4 0x14023fe40
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_Workshop {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_Workshop(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Begin_Workshop

// @f4 0x14023feb0
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Begin {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x14023ff20
namespace ns_BSTObjectArena_Begin_PowerUtils {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary180(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x180) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x180);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_PowerUtils

// @f4 0x14023ff90
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Begin {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Begin

// @f4 0x140240100
namespace ns_PowerUtils_PowerGrid_CachePoweredItems {
class TESObjectREFR;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

template <class K>
class BSTScrapSet {
public:
    struct Node;

    // Wraps the caller's functor for the tree walk (BSTScrapSet<K>::SetForEachConstShimFunctor).
    template <class F>
    struct SetForEachConstShimFunctor {
        explicit SetForEachConstShimFunctor(const F& arFunctor) : pFunctor(&arFunctor) {}
        const F* pFunctor;
    };

    void* pArena;
    void* pReserved08;
    Node* pRoot;   // 0x10
};

namespace PowerUtils {
    class PowerGrid;

    // Stand-in for the lambda CachePoweredItems passes (<lambda_e509066ef066526dcf38cf9270139435>, captures this).
    struct CachePoweredItemsLambda {
        PowerGrid* pThis;
    };
}

// BSTBTreePolicy<...>::IterateNode<SetForEachConstShimFunctor<lambda>>
void BSTBTreePolicy_IterateNode_lambda_e509066e(BSTScrapSet<TESObjectREFR*>::Node* apNode,
                   BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<PowerUtils::CachePoweredItemsLambda>& arShim);

namespace PowerUtils {
    class PowerGrid {
    public:
        void CachePoweredItems(const BSTScrapSet<TESObjectREFR*>& arPoweredSet);

        char pad00[0x50];
        BSTArray<unsigned int, BSTArrayHeapAllocator> CurrentlyPoweredA;   // 0x50
        float fCapacity;
        float fLoad;
    };
}

// src: PC_PDB_2019 0x140240100
void PowerUtils::PowerGrid::CachePoweredItems(const BSTScrapSet<TESObjectREFR*>& arPoweredSet)
{
    CurrentlyPoweredA.clear();
    CachePoweredItemsLambda lambda = { this };
    BSTScrapSet<TESObjectREFR*>::SetForEachConstShimFunctor<CachePoweredItemsLambda> shim(lambda);
    if (arPoweredSet.pRoot)
        BSTBTreePolicy_IterateNode_lambda_e509066e(arPoweredSet.pRoot, shim);
}
}   // namespace ns_PowerUtils_PowerGrid_CachePoweredItems

// @f4 0x1402401c0
namespace ns_PowerUtils_TraverseConnectionsOptions_CheckConnection {
namespace PowerUtils {
    struct GridConnection {
        unsigned int uiConnection;
        unsigned int uiConnector;
    };

    struct TraverseConnectionsOptions {
        unsigned int IgnoreNode;
        bool WiredOnly;
        bool InputsOnly;

        // src: PC_PDB_2019 0x1402401c0
        bool CheckConnection(unsigned int aRoot, const GridConnection& arConnection) const;
    };
}

struct TESObjectREFR;

struct NiRefObject {
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct TESObjectREFRRefObject {
    char pad[0x20];
    NiRefObject handleRefObject;
    char pad2[0xD0];
    void* spExtraList;
};

struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

struct PowerLinkLambda { // src: PDB 1.10.155
    const unsigned int* ahRefrA;
    const unsigned int* ahRefrB;
    unsigned int* arLinkTypeA;
    unsigned int* arLinkTypeB;
    bool* connected;
};

extern "C" {
    TESObjectREFR* TESForm_GetFormByNumericID(unsigned int aFormID);
    bool PowerUtils_TransmitsPowerWhenSnapped(const TESObjectREFR* apRefr);
    unsigned int* TESObjectREFR_GetHandle(TESObjectREFR* apRefr, unsigned int* apHandleOut);
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const unsigned int* apHandle, NiPointerTESObjectREFR* apOut);
    void ExtraDataList_ForEachPowerLink_lambda_086cbaef(void* apExtraList, PowerLinkLambda* apFunc);
}

// src: PC_PDB_2019 0x1402401c0
bool PowerUtils::TraverseConnectionsOptions::CheckConnection(unsigned int aRoot, const GridConnection& arConnection) const
{
    bool bResult = false;

    if (this->InputsOnly && arConnection.uiConnector != 0)
    {
        TESObjectREFR* formRoot = TESForm_GetFormByNumericID(aRoot);
        TESObjectREFR* formConn = TESForm_GetFormByNumericID(arConnection.uiConnection);
        if (formRoot != nullptr && formConn != nullptr)
        {
            unsigned int linkTypeA = 0;
            unsigned int linkTypeB = 0;
            unsigned int handleStorageB;
            unsigned int handleStorageA;
            const unsigned int* handleB = TESObjectREFR_GetHandle(formConn, &handleStorageB);
            const unsigned int* handleA = TESObjectREFR_GetHandle(formRoot, &handleStorageA);
            bool connected = false;

            NiPointerTESObjectREFR spSmartPointerOut;
            spSmartPointerOut.m_pObject = nullptr;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handleA, &spSmartPointerOut);

            TESObjectREFR* refrOut = spSmartPointerOut.m_pObject;
            if (refrOut != nullptr)
            {
                TESObjectREFRRefObject* refrObj = (TESObjectREFRRefObject*)refrOut;
                PowerLinkLambda arFunc;
                arFunc.ahRefrA = handleA;
                arFunc.ahRefrB = handleB;
                arFunc.arLinkTypeA = &linkTypeA;
                arFunc.arLinkTypeB = &linkTypeB;
                arFunc.connected = &connected;

                ExtraDataList_ForEachPowerLink_lambda_086cbaef(refrObj->spExtraList, &arFunc);

                NiRefObject* refObject = &refrObj->handleRefObject;
                if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
                    refObject->DeleteThis();
            }

            bResult = (linkTypeA == 1);
        }
        goto done;
    }

    if (this->WiredOnly)
    {
        bResult = (arConnection.uiConnector != 0);
        if (!bResult)
        {
            const TESObjectREFR* formRoot = TESForm_GetFormByNumericID(aRoot);
            if (formRoot != nullptr && PowerUtils_TransmitsPowerWhenSnapped(formRoot))
            {
                const TESObjectREFR* formConn = TESForm_GetFormByNumericID(arConnection.uiConnection);
                bResult = (formConn != nullptr && PowerUtils_TransmitsPowerWhenSnapped(formConn));
            }
        }
        goto done;
    }

    bResult = true;

done:
    return bResult;
}
}   // namespace ns_PowerUtils_TraverseConnectionsOptions_CheckConnection

// @f4 0x1402404b0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Clear {
// BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray {
    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x1402404f0
namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Clear {
struct Workshop_MatchingConnectPoint;  // Workshop::MatchingConnectPoint

// BSTArray<Workshop::MatchingConnectPoint*, BSTArrayHeapAllocator>
struct Workshop_MatchingConnectPointPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_MatchingConnectPointPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Workshop_MatchingConnectPoint_BSTArrayHeapAllocator_Clear

// @f4 0x140240520
namespace ns_BSTArray_Clear_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BuildableAreaEvent

// @f4 0x140240550
namespace ns_BSTArray_Clear_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemDestroyedEvent

// @f4 0x140240580
namespace ns_BSTArray_Clear_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemGrabbedEvent

// @f4 0x1402405b0
namespace ns_BSTArray_Clear_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemMovedEvent

// @f4 0x1402405e0
namespace ns_BSTArray_Clear_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemPlacedEvent

// @f4 0x140240610
namespace ns_BSTArray_Clear_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemRepairedEvent

// @f4 0x140240640
namespace ns_BSTArray_Clear_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ItemScrappedEvent

// @f4 0x140240670
namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkPickRefUpdateEvent;  // BSTEventSink<PickRefUpdateEvent>

// BSTArray<BSTEventSink<PickRefUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPickRefUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_PickRefUpdateEvent_BSTArrayHeapAllocator_Clear

// @f4 0x1402406a0
namespace ns_BSTArray_Clear_PlacementStatusEvent {
struct BSTEventSinkWorkshop_PlacementStatusEvent;  // BSTEventSink<Workshop::PlacementStatusEvent>

// BSTArray<BSTEventSink<Workshop::PlacementStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PlacementStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PlacementStatusEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_PlacementStatusEvent

// @f4 0x1402406d0
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWorkshop_PowerOffEvent;  // BSTEventSink<Workshop::PowerOffEvent>

// BSTArray<BSTEventSink<Workshop::PowerOffEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOffEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PowerOffEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOffEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140240700
namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWorkshop_PowerOnEvent;  // BSTEventSink<Workshop::PowerOnEvent>

// BSTArray<BSTEventSink<Workshop::PowerOnEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_PowerOnEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_PowerOnEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_Workshop_PowerOnEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140240730
namespace ns_BSTArray_Clear_WorkshopModeEvent {
struct BSTEventSinkWorkshop_WorkshopModeEvent;  // BSTEventSink<Workshop::WorkshopModeEvent>

// BSTArray<BSTEventSink<Workshop::WorkshopModeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_WorkshopModeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWorkshop_WorkshopModeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_WorkshopModeEvent

// @f4 0x140240760
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BGSLocation_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BGSLocation_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_Clear

// @f4 0x140240790
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESObjectREFR_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESObjectREFR_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_Clear

// @f4 0x1402407c0
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Clear {
struct Workshop_WorkshopMenuNode;  // Workshop::WorkshopMenuNode

// BSTArray<Workshop::WorkshopMenuNode*, BSTArrayHeapAllocator>
struct Workshop_WorkshopMenuNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_WorkshopMenuNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Clear

// @f4 0x1402407f0
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear_Workshop {
struct BhkNPCollisionObject;  // bhkNPCollisionObject

// BSTArray<bhkNPCollisionObject*, BSTArrayHeapAllocator>
struct BhkNPCollisionObjectPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkNPCollisionObjectPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_Clear_Workshop

// @f4 0x140240820
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_Clear {
struct HknpShape;  // hknpShape

// BSTArray<hknpShape*, BSTArrayHeapAllocator>
struct HknpShapePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HknpShapePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_Clear

// @f4 0x140240850
namespace ns_BSTArray_Clear_BSTTuple3_TESObjectREFR {
struct BSTTuple3TESObjectREFRFloatUint;  // BSTTuple3<TESObjectREFR*,float,uint>

// BSTArray<BSTTuple3<TESObjectREFR*,float,uint>, BSTArrayHeapAllocator>
struct BSTTuple3TESObjectREFRFloatUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTuple3TESObjectREFRFloatUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple3_TESObjectREFR

// @f4 0x140240880
namespace ns_BSTArray_Clear_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_TESBoundObject(bool enable);
};

void NiCamera::BSTArray_Clear_TESBoundObject(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_TESBoundObject_uint_BSScrapArrayAllocator

// @f4 0x1402408b0
namespace ns_BSTArray_Clear_BSTTuple_TESBoundObject {
struct BSTTupleTESBoundObjectUint;  // BSTTuple<TESBoundObject*,uint>

// BSTArray<BSTTuple<TESBoundObject*,uint>, BSTArrayHeapAllocator>
struct BSTTupleTESBoundObjectUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleTESBoundObjectUintArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTTuple_TESBoundObject

// @f4 0x1402408e0
namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_TESForm_unsigned_int_BSScrapArrayAllocator_Clear

// @f4 0x140240910
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_Clear

// @f4 0x140240940
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_Clear {
struct PowerUtils_GridSaveLoadData;  // PowerUtils::GridSaveLoadData

// BSTArray<PowerUtils::GridSaveLoadData, BSTArrayHeapAllocator>
struct PowerUtils_GridSaveLoadDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void PowerUtils_GridSaveLoadDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_Clear

// @f4 0x140240970
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Clear {
struct Workshop_MovingStackedItem;  // Workshop::MovingStackedItem

// BSTArray<Workshop::MovingStackedItem, BSTArrayHeapAllocator>
struct Workshop_MovingStackedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Workshop_MovingStackedItemArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_Clear

// @f4 0x1402409a0
namespace ns_BSTArray_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSPointerHandle_TESObjectREFR(bool enable);
};

void NiCamera::BSTArray_Clear_BSPointerHandle_TESObjectREFR(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x1402409d0
namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer {
struct BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Counter {
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Object {
    uint8_t base[0x20];
    BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Counter counter;
};

struct BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Array {
    uint8_t header[8];
    BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Object** data;
    uint8_t reserved[8];
    uint32_t size;
};

void BSScrapArrayAllocator_Deallocate(BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Array* array);

// Releases every held object, optionally frees the storage, and resets the size.
void BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager(BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Array* array, bool release)
{
    BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Object** item = array->data;
    if (item) {
        uint32_t count = array->size;
        if (count) {
            uint64_t remaining = count;
            do {
                BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Object* object = *item;
                if (object) {
                    BSTArray_Clear_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_HandleManager_Counter* counter = &object->counter;
                    if ((_InterlockedDecrement((long*)&counter->refCount) & 0x3ff) == 0) {
                        counter->Destroy();
                    }
                }
                ++item;
                --remaining;
            } while (remaining);
        }
        if (release) {
            BSScrapArrayAllocator_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPointerHandleSmartPointer

// @f4 0x140240a60
namespace ns_BSTArray_Clear_BSConnectPoint {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct Entry {
    volatile long references;       // 0x00
    unsigned char pad04[4];
    BSFixedString first;            // 0x08
    BSFixedString second;           // 0x10
};

struct EntryArray : BSTArrayHeapAllocator {
    BSTArrayBase base;              // 0x10 (size)
};

void BSTArray_Clear_BSConnectPoint(EntryArray* self, bool freeMemory)
{
    Entry** data = (Entry**)self->data;
    if (data)
    {
        uint32_t count = self->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry* entry = data[i];
            if (entry && _InterlockedDecrement(&entry->references) == 0)
            {
                entry->second.~BSFixedString();
                entry->first.~BSFixedString();
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(entry, false);
            }
        }
        if (freeMemory)
            self->Deallocate();
        self->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSConnectPoint

// @f4 0x140240b20
namespace ns_BSTHashMapBase_Clear_uint {
struct ScratchHeap;
struct TreePage
{
    void* pageMetadata[4];
    TreePage* nextFree;
};

struct ClearPageVisitor {};
struct PageTree;

void BSTBTreePolicy_ClearNode_uint_BSTScrapSet(PageTree* tree, TreePage** root, ClearPageVisitor* visitor, bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(PageTree* tree, TreePage* page);

struct PageTree
{
    ScratchHeap* heap;
    uint32_t size;
    uint32_t capacity;
    TreePage* root;
    TreePage* freePages;

    void BSTHashMapBase_Clear_uint(bool releaseStorage);
};

void PageTree::BSTHashMapBase_Clear_uint(bool releaseStorage)
{
    ClearPageVisitor visitor;
    BSTBTreePolicy_ClearNode_uint_BSTScrapSet(this, &root, &visitor, releaseStorage);

    if (releaseStorage)
    {
        TreePage* page = freePages;
        while (page)
        {
            TreePage* released = page;
            page = page->nextFree;
            BSTObjectArenaScrapAlloc_Deallocate(this, released);
        }
    }
    size = 0;
}
}   // namespace ns_BSTHashMapBase_Clear_uint

// @f4 0x140240bc0
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_Workshop {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_Workshop(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_Clear_Workshop

// @f4 0x140240d10
namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140240e60
namespace ns_BSTObjectArena_Clear_PowerUtils {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* arena, void* page);

// BSTObjectArena<T>::Clear  // src: modding community
class BSTObjectArena {
public:
    struct Elem {
        uint8_t data[12];
    };

    struct Page {
        Elem items[32];
        Page* next;
    };

    void* vftable;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Elem* cur;
    Elem* end;
    uint32_t count;

    void Clear(bool freePages);
};

void BSTObjectArena::Clear(bool freePages) {
    while (count != 0) {
        ++end;
        Page* h = head;
        if (end >= h->items + 32) {
            Page* nextPage = h->next;
            if (h == tail) {
                cur = nullptr;
                end = nullptr;
                tailNext = &head;
                tail = nullptr;
            } else {
                end = nextPage->items;
            }
            if (freePages) {
                BSTObjectArenaScrapAlloc_Deallocate(this, h);
            } else {
                h->next = freeList;
                freeList = head;
            }
            head = nextPage;
        }
        --count;
    }

    while (head != nullptr) {
        Page* nextPage = head->next;
        if (head == tail) {
            cur = nullptr;
            end = nullptr;
            tailNext = &head;
            tail = nullptr;
        } else {
            end = nextPage->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        } else {
            head->next = freeList;
            freeList = head;
        }
        head = nextPage;
    }

    tail = nullptr;
    cur = nullptr;
    end = nullptr;
    tailNext = &head;

    if (freePages) {
        while (freeList != nullptr) {
            Page* nextFree = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = nextFree;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_PowerUtils

// @f4 0x140240fb0
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Clear {
typedef uint32_t ArenaSlot;

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140241100
namespace ns_BSTScrapSet_unsigned_int_Clear {
extern void BSTBTreePolicy_ClearNode_uint_BSTScrapSet(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTScrapSet_unsigned_int_Clear(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_uint_BSTScrapSet(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x20);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTScrapSet_unsigned_int_Clear

// @f4 0x140241350
namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_Workshop {
struct Page {
    uint64_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool freePages)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint64_t*>(reinterpret_cast<char*>(cur) + 0x100)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_TESObjectREFR_BSTObjectArenaScrapAlloc_32_ClearFront_Workshop

// @f4 0x1402413e0
namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_32 {
// BSTObjectArena_ClearFront_bhkNPCollisionObject: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront_bhkNPCollisionObject(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront_bhkNPCollisionObject(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_bhkNPCollisionObject_32

// @f4 0x140241470
namespace ns_BSTObjectArena_ClearFront_PowerUtils {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for PowerUtils::GridSaveLoadData (12 bytes, read from the page size).  src: reasoned
struct PowerUtils_GridSaveLoadDataItem {
    uint8_t bytes[0xC];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<PowerUtils_GridSaveLoadDataItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<PowerUtils_GridSaveLoadDataItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_PowerUtils

// @f4 0x140241500
namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ClearFront {
struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;
};

extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

// src: reasoned name
void ChunkQueue_PopFrontItem(ChunkQueue* q, bool freePages)
{
    q->curItem += 1;
    Page* cur = q->head;
    if (q->curItem >= reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(cur) + 0x80)) {
        Page* next = cur->next;
        if (cur == q->tail) {
            q->tailNext = &q->head;
            q->headPtr = 0;
            q->curItem = 0;
            q->tail = 0;
        } else {
            q->curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(q, cur);
        } else {
            cur->next = q->freeList;
            q->freeList = q->head;
        }
        q->head = next;
    }
    --q->count;
}
}   // namespace ns_BSTObjectArena_hknpBodyId_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x1402415b0
namespace ns_PowerUtils_PowerGrid_ClearLogicGateOuput {
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace PowerUtils
{
// The scatter table.  src: reasoned
struct ScatterTable
{
    char m_data[0x28];
};

// The adjacency map.  src: PC_PDB_2019
struct ReferenceMap
{
    char pad000[8];
    ScatterTable m_table;   // 0x08
};

// The workshop power grid.  src: PC_PDB_2019
class PowerGrid
{
public:
    ReferenceMap AdjacencyMap;   // 0x00
    char pad030[0x40];

    void ClearLogicGateOuput();
};
}

extern "C" void BSTScatterTableBase_ForEachImpl_BSTSet(void* a1, void* a2);

// The std::function callable's vtable.  src: PC_PDB_2019
extern "C" char std_Func_impl_vftable_lambda_e0e04721[];

// The std::function storage.  src: reasoned
struct FuncClass
{
    void* m_pVtable;   // 0x00
    char pad008[0x10];
    void* m_pPtr;      // 0x18
};

// src: PC_PDB_2019 0x1402415b0
void PowerUtils::PowerGrid::ClearLogicGateOuput()
{
    FuncClass func;
    func.m_pVtable = std_Func_impl_vftable_lambda_e0e04721;
    func.m_pPtr = &func;

    void* wrapper = &func;
    BSTScatterTableBase_ForEachImpl_BSTSet(&AdjacencyMap.m_table, &wrapper);

    void* ptr = func.m_pPtr;
    if (ptr != NULL)
    {
        void** vtbl = *(void***)ptr;
        bool del = (ptr != &func);
        ((void (*)(void*, bool))vtbl[4])(ptr, del);
    }
}
}   // namespace ns_PowerUtils_PowerGrid_ClearLogicGateOuput

// @f4 0x140241610
namespace ns_PowerUtils_PowerGrid_CollectGridSaveArray {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    Object2* m18; // +0x18
};

extern unsigned char std_Func_impl_vftable_lambda_a3113fde[];
void* BSTScatterTableBase_ForEachImpl_BSTSet(void*, void*);

void PowerUtils_PowerGrid_CollectGridSaveArray(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    tmp.m8 = apArg2;
    tmp.m0 = std_Func_impl_vftable_lambda_a3113fde;
    tmp.m18 = (Object2*)&tmp;
    tmp2 = &tmp;
    BSTScatterTableBase_ForEachImpl_BSTSet(&apArg1->m8, &tmp2);
    if (tmp.m18 != 0)
    {
        tmp.m18->vf4(((void*)tmp.m18 != (void*)&tmp));
    }
}
}   // namespace ns_PowerUtils_PowerGrid_CollectGridSaveArray

// @f4 0x140241670
namespace ns_PowerUtils_PowerGrid_CollectNodesExcludingEdge {
// PowerUtils::PowerGrid::CollectNodesExcludingEdge (0x140241670): walks the power grid from a node, depth first,
// collecting every node it reaches without crossing the excluded edge; reports whether the target was reached.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// A BSScrapArray with the inline members this function uses.
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        const uint32_t uiSize = size;
        for (uint32_t i = 0; i < uiSize; ++i)
        {
            if (uiIndex != (uint32_t)-1)
                break;
            if (static_cast<const T*>(data)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    void push_back(const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
        {
            T* pItem = &static_cast<T*>(data)[uiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
class BSTScatterTableBase
{
public:
    typedef BSTScatterTableEntry<Key, Value> entry_type;

    bool GetValue(Key kKey, Value& rValue) const
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        bool bFound = pFound ? true : false;
        if (bFound)
            rValue = pFound->kValue;
        return bFound;
    }

    unsigned __int64 uiPad00;           // 00
    unsigned int uiSize;                // 08
    unsigned int uiCapacity;            // 0c
    unsigned int uiFree;                // 10
    unsigned int uiGood;                // 14
    entry_type* pSentinel;              // 18
    unsigned __int64 uiAllocatorPad;    // 20
    entry_type* pEntries;               // 28
};

namespace PowerUtils
{
    // One wire of a grid node: the node at its other end.
    struct GridConnection
    {
        unsigned int uiNodeID;
        unsigned int uiWireID;
    };

    class PowerGrid;

    // The visitor a connection set hands each connection to.
    template <class F>
    struct SetForEachConstShimFunctor
    {
        explicit SetForEachConstShimFunctor(F& arFunctor) : pFunctor(&arFunctor) {}
        F* pFunctor;
    };

    // The lambda CollectNodesExcludingEdge hands each connection to (it recurses into the connected node).
    struct lambda_a291ff69af9456237ce90707701e0c9d
    {
        BSContainer::ForEachResult operator()(const GridConnection& arConnection) const;

        TESObjectREFR*& rpNode;
        TESObjectREFR*& rpExcludedFrom;
        TESObjectREFR*& rpTarget;
        bool& rbFound;
        const PowerGrid* pGrid;
        BSScrapArray<TESObjectREFR*>& rNodes;
        bool& rbStopAtTarget;
    };

    // The scatter table of a connection set (BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>).
    class GridConnectionTable
    {
    public:
        void BSTScatterTableBase_ForEachImpl_lambda_a291ff69(SetForEachConstShimFunctor<lambda_a291ff69af9456237ce90707701e0c9d>& arShim) const;   // ForEach

        BSTScatterTableBase<GridConnection, GridConnection> kTable;
    };

    // BSTSet<GridConnection, BSTScatterTableDefaultHashPolicy>  src: PC_PDB_2019 (the AdjacencyMap value type)
    struct GridConnectionSet
    {
        char cPad00[0x08];
        GridConnectionTable kConnections;   // 08
    };

    class PowerGrid
    {
    public:
        BSTScatterTableBase<unsigned int, GridConnectionSet*> AdjacencyMap;   // 00  src: PC_PDB_2019

    private:
        bool CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arCollectedNodeA, TESObjectREFR* apEdgeNode0,
                                       TESObjectREFR* apEdgeNode1, bool abStopOnNode1Add) const;

        friend struct lambda_a291ff69af9456237ce90707701e0c9d;
    };
}

using namespace PowerUtils;

// src: PC_PDB_2019 0x140241670
bool PowerGrid::CollectNodesExcludingEdge(TESObjectREFR* apNode, BSScrapArray<TESObjectREFR*>& arCollectedNodeA, TESObjectREFR* apEdgeNode0,
                                          TESObjectREFR* apEdgeNode1, bool abStopOnNode1Add) const
{
    bool bfoundNode1 = false;
    if (apNode && arCollectedNodeA.Find(apNode) == (uint32_t)-1)
    {
        arCollectedNodeA.push_back(apNode);
        bfoundNode1 = apNode == apEdgeNode1;
        if (!bfoundNode1 || !abStopOnNode1Add)
        {
            GridConnectionSet* pConnections;
            if (AdjacencyMap.GetValue(apNode->iFormID, pConnections) && pConnections)
            {
                lambda_a291ff69af9456237ce90707701e0c9d kCollect = { apNode, apEdgeNode0, apEdgeNode1, bfoundNode1, this, arCollectedNodeA, abStopOnNode1Add };
                SetForEachConstShimFunctor<lambda_a291ff69af9456237ce90707701e0c9d> kShim(kCollect);
                pConnections->kConnections.BSTScatterTableBase_ForEachImpl_lambda_a291ff69(kShim);
            }
        }
    }
    return bfoundNode1 && abStopOnNode1Add;
}
}   // namespace ns_PowerUtils_PowerGrid_CollectNodesExcludingEdge

// @f4 0x1402418f0
namespace ns_BGSListForm_ContainsItem {
extern "C" int BGSListForm_GetItemIndex();
bool BGSListForm_ContainsItem() { return BGSListForm_GetItemIndex() >= 0; }
}   // namespace ns_BGSListForm_ContainsItem

// @f4 0x140241910
namespace ns_PowerUtils_PowerGrid_ContainsNode {
extern __int64 pSaveLoadGame;
void PowerUtils_PowerGrid_InitLoadGameData(__int64, __int64, int);
unsigned char BSCRC32_GenerateCRC_2(__int64, int, int);
struct Entry { int key; int pad; Entry* value; Entry* next; };
struct HashMap {
    char pad0[0xc];
    unsigned int capacity;      // +0x0c
    char pad1[0x8];
    Entry* sentinel;            // +0x18
    char pad2[0x8];
    Entry* buckets;             // +0x28
};
struct Key { char pad[0x14]; int id; };

unsigned char PowerUtils_PowerGrid_ContainsNode(HashMap* map, Key* k)
{
    unsigned int flags = (unsigned int)*(int*)((char*)pSaveLoadGame + 0x360) >> 1;
    if ((flags & 1) != 0) {
        PowerUtils_PowerGrid_InitLoadGameData((__int64)map, (__int64)k, flags);
    }
    int key = k->id;
    int hash;
    BSCRC32_GenerateCRC_2((__int64)&hash, key, 0);
    Entry* found = 0;
    if (map->buckets) {
        Entry* p = &map->buckets[(map->capacity - 1) & (unsigned int)hash];
        if (p && p->next != found) {
            do {
                if (p->key == key) { found = p; break; }
                p = p->next;
            } while (p && p != map->sentinel);
        }
    }
    return found != 0;
}
}   // namespace ns_PowerUtils_PowerGrid_ContainsNode

// @f4 0x140241a40
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTSet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTSet(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTSet

// @f4 0x140241a80
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSTTuple3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSTTuple3

// @f4 0x140241ac0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_PowerUtils_GridConnection {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_PowerUtils_GridConnection(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_PowerUtils_GridConnection

// @f4 0x140241c30
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_DestructItems {
void BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x140241c40
namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSTArrayHeapAllocator_DestructItems

// @f4 0x140241c50
namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_hknpShape_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_hknpShape_BSTArrayHeapAllocator_DestructItems

// @f4 0x140241c60
namespace ns_BSTArray_DestructItems_BSTTuple3_TESObjectREFR {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple3_TESObjectREFR()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple3_TESObjectREFR

// @f4 0x140241c70
namespace ns_BSTArray_DestructItems_BSTTuple_TESBoundObject_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_TESBoundObject_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_TESBoundObject_BSScrapArrayAllocator

// @f4 0x140241c80
namespace ns_BSTArray_DestructItems_BSTTuple_TESBoundObject {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSTTuple_TESBoundObject()
{
}
}   // namespace ns_BSTArray_DestructItems_BSTTuple_TESBoundObject

// @f4 0x140241c90
namespace ns_BSTArray_DestructItems_TESForm {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_TESForm()
{
}
}   // namespace ns_BSTArray_DestructItems_TESForm

// @f4 0x140241ca0
namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_PowerUtils_GridConnection_BSScrapArrayAllocator_DestructItems

// @f4 0x140241cb0
namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_DestructItems

// @f4 0x140241cc0
namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_Workshop_MovingStackedItem_BSTArrayHeapAllocator_DestructItems

// @f4 0x140241cd0
namespace ns_BSTArray_DestructItems_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator()
{
}
}   // namespace ns_BSTArray_DestructItems_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140241ce0
namespace ns_BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPointerHandleSmartPointer_BSPointerHandleManagerInterface_TESObjectREFR

// @f4 0x140241dd0
namespace ns_BSInputEnableLayer_EnableUserEvent {
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

void BSInputEnableManager_EnableUserEvent(uint64_t manager, uint32_t first, uint32_t second, uint8_t flag, uint32_t fourth);

void BSInputEnableLayer_EnableUserEvent(const uint32_t& source, uint32_t second, uint8_t flag, uint32_t fourth)
{
    BSInputEnableManager_EnableUserEvent(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, source, second, flag, fourth);
}
}   // namespace ns_BSInputEnableLayer_EnableUserEvent

// @f4 0x140241fe0
namespace ns_BGSTypedKeywordValueArray_9_FindKeyword {
void* BGSKeyword_GetTypedKeywordByIndex(uint32_t type, uint16_t id);

// A list of 16-bit ids.
struct IdList
{
    uint16_t* ids;
    uint32_t count;  // 0x08
};

// Returns the index of the id that resolves to object, or 0xffffffff.
uint32_t BGSTypedKeywordValueArray_9_FindKeyword(IdList* list, void* object)
{
    uint32_t found = (uint32_t)-1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(9, list->ids[i]) == object) {
            found = i;
            i = list->count;
        }
    }
    return found;
}
}   // namespace ns_BGSTypedKeywordValueArray_9_FindKeyword

// @f4 0x140242040
namespace ns_PowerUtils_PowerGrid_FindRadiatorToPowerItem {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_1e2e2f32[];

void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
void* MemoryManager_Allocate(void* heap, int size, int align, int flags);
void* BSTScatterTableBase_ForEachImpl_BSTSet(void* map, void* ppFunc);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

struct Capture
{
    void* arRefr;
    void* self;
    void* presult;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

void* PowerUtils_PowerGrid_FindRadiatorToPowerItem(void* self, void* arRefr)
{
    void* presult = 0;
    Capture capture;
    capture.arRefr = arRefr;
    capture.self = self;
    capture.presult = &presult;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x28, 0, 0);
    if ((&impl)[0] == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    ((void**)impl)[0] = (void*)std_Func_impl_vftable_lambda_1e2e2f32;
    impl->capture = capture;

    FuncClass fn;
    fn.impl = (FuncVt*)impl;
    FuncClass* pfn = &fn;
    BSTScatterTableBase_ForEachImpl_BSTSet((uint8_t*)self + 8, &pfn);

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return presult;
}
}   // namespace ns_PowerUtils_PowerGrid_FindRadiatorToPowerItem

// @f4 0x140242110
namespace ns_PowerUtils_GridAdjacencyMapNode_ForEachGridConnection {
uint64_t BSTScatterTableBase_ForEachImpl_lambda_0befc65d(uint64_t, uint64_t);

void PowerUtils_GridAdjacencyMapNode_ForEachGridConnection(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return;
    }
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    BSTScatterTableBase_ForEachImpl_lambda_0befc65d((value1 + 8), reinterpret_cast<uintptr_t>(&outputValue2));
    return;
}
}   // namespace ns_PowerUtils_GridAdjacencyMapNode_ForEachGridConnection

// @f4 0x140242140
namespace ns_PowerUtils_PowerGrid_ForEachNode {
void BSTScatterTableBase_ForEachImpl_BSTSet(void* self, void** value);

void PowerUtils_PowerGrid_ForEachNode(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BSTSet((uint8_t*)self + 8, &saved);
}
}   // namespace ns_PowerUtils_PowerGrid_ForEachNode

// @f4 0x140242220
namespace ns_PowerUtils_PowerGrid_GatherCurrentlyPowered {
struct Form;

struct IdArray
{
	uint32_t* data;         // 0x00
	uint32_t capacity;
	uint32_t pad;
	uint32_t size;          // 0x10
	uint32_t* begin() { return size == 0 ? 0 : data; }
	uint32_t* end() { return size == 0 ? 0 : data + size; }
};

struct Owner
{
	char pad00[0x50];
	IdArray ids;      // 0x50
	void PowerUtils_PowerGrid_GatherCurrentlyPowered(void* ctx);
};

Form* TESForm_GetFormByNumericID(uint32_t id);
void BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(void* ctx, Form** a, Form** b);

void Owner::PowerUtils_PowerGrid_GatherCurrentlyPowered(void* ctx)
{
	uint32_t* it = ids.begin();
	uint32_t* last = ids.end();
	for (; it != last; ++it)
	{
		Form* form = TESForm_GetFormByNumericID(*it);
		if (form)
			BSTBTreePolicy_SetAtImpl_TESObjectREFR_BSTScrapSet(ctx, &form, &form);
	}
}
}   // namespace ns_PowerUtils_PowerGrid_GatherCurrentlyPowered

// @f4 0x140242290
namespace ns_PowerUtils_PowerGrid_GatherDirectlyConnected {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aCRC, unsigned int aData, unsigned int aInitial);
}

extern "C" {
void BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(const void* apTable, const void* apFunctor);
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
};

namespace PowerUtils {

struct GridConnection {
    uint32_t Node;
    uint32_t Connection;
};

class GridConnectionSet {
public:
    uint64_t Pad00;
    uint64_t Table;
};

struct AdjacencyEntry {
    uint32_t Key;
    uint32_t Pad04;
    const GridConnectionSet* Value;
    const AdjacencyEntry* Next;
};

struct PadBase {
    uint64_t Pad00;
};

template <class TKey, class TValue>
class BSTScatterTableBase {
public:
    bool GetAt(TKey aKey, TValue& arValue) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, aKey, 0);
        const AdjacencyEntry* pEntries = m_entries;
        const AdjacencyEntry* pFound = NULL;
        if (pEntries) {
            const AdjacencyEntry* pEntry = &pEntries[crc & (m_size - 1)];
            if (pEntry && pEntry->Next != NULL) {
                do {
                    if (pEntry->Key == aKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->Next;
                } while (pEntry && pEntry != m_sentinel);
            }
        }
        bool bFound = (pFound != NULL);
        if (bFound) {
            arValue = pFound->Value;
        }
        return bFound;
    }

    uint32_t Pad00;
    uint32_t m_size;
    uint32_t m_freeCount;
    uint32_t m_freeOffset;
    const AdjacencyEntry* m_sentinel;
    uint64_t Pad18;
    const AdjacencyEntry* m_entries;
};

class AdjacencyHashMap : public PadBase, public BSTScatterTableBase<unsigned int, const GridConnectionSet*> {
public:

};

class PowerGrid {
public:
    bool GatherDirectlyConnected(
        unsigned int aNode,
        BSScrapArray<PowerUtils::GridConnection>& arAdjacentAndConnectionA) const;

    AdjacencyHashMap AdjacencyMap;
};

}  // namespace PowerUtils

// src: PC_PDB_2019 0x140242290
bool PowerUtils::PowerGrid::GatherDirectlyConnected(
    unsigned int aNode,
    BSScrapArray<PowerUtils::GridConnection>& arAdjacentAndConnectionA) const {
    bool bFound = false;
    const GridConnectionSet* pSet = NULL;
    if (AdjacencyMap.GetAt(aNode, pSet) && pSet) {
        struct LambdaCapture {
            BSScrapArray<GridConnection>* pArray;
        };
        struct SetForEachConstShimFunctor {
            const LambdaCapture* pFunctor;
        };
        LambdaCapture capture = { &arAdjacentAndConnectionA };
        SetForEachConstShimFunctor shim = { &capture };
        BSTScatterTableBase_ForEachImpl_lambda_b5d9fab4(&pSet->Table, &shim);
        bFound = true;
    }
    return bFound && (arAdjacentAndConnectionA.size != 0);
}
}   // namespace ns_PowerUtils_PowerGrid_GatherDirectlyConnected

// @f4 0x140243320
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSet_PowerUtils_Workshop_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSet_PowerUtils_Workshop_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSet_PowerUtils_Workshop_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSet_PowerUtils_Workshop_2

// @f4 0x140243380
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESObjectREFR_BSTArray_Workshop_2

// @f4 0x140243450
namespace ns_BSTScatterTableBase_GetAtImpl_BSTSet {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSTSet(const HashMap* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, a_key, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTSet

// @f4 0x1402434e0
namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple3 {
void BSCRC32_GenerateCRC_uint64(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSTTuple3(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple3

// @f4 0x140243580
namespace ns_BSTScatterTableBase_GetAtImpl_PowerUtils_GridConnection {
void BSCRC32_GenerateCRC_uint64(uint32_t*,const void*,uint32_t);

struct PairKey {
    uint32_t first;
    uint32_t second;
};

struct PairEntry {
    uint32_t first;
    uint32_t second;
    PairEntry *next;
};

struct PairTable {
    uint32_t unk000;
    uint32_t mask;
    uint64_t unk008;
    PairEntry *end;
    uint64_t unk018;
    PairEntry *buckets;
};

bool BSTScatterTableBase_GetAtImpl_PowerUtils_GridConnection(PairTable *table, PairKey *key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, (const void*)(*(uint64_t *)key), 0);

    PairEntry *found = 0;
    PairEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        PairEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->first == key->first && entry->second == key->second) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = *(uint64_t *)found;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_PowerUtils_GridConnection

// @f4 0x140243690
namespace ns_PowerUtils_PowerGrid_GetConditionalCapacity {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_lambda_054c0f92[];

void MemoryManager_UpdateInitState(char* buffer, unsigned int* fence);
void* MemoryManager_Allocate(void* heap, int size, int align, int flags);
void* BSTScatterTableBase_ForEachImpl_BSTSet(void* map, void* ppFunc);

namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xbad_alloc();
}

struct Capture
{
    const void* arGenerator;
    float* capacity;
};

struct FuncImpl
{
    void* vtable;
    Capture capture;
};

struct FuncVt
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void destroy(bool del);
};

struct FuncClass
{
    void* storage[3];
    FuncVt* impl;
};

float PowerUtils_PowerGrid_GetConditionalCapacity(void* self, const void* arGenerator)
{
    float capacity = 0.0f;
    Capture capture;
    capture.arGenerator = arGenerator;
    capture.capacity = &capacity;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    FuncImpl* impl = (FuncImpl*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x20, 0, 0);
    if ((&impl)[0] == nullptr)
    {
        std::_Xbad_alloc();
        __debugbreak();
    }

    ((void**)impl)[0] = (void*)std_Func_impl_vftable_lambda_054c0f92;
    impl->capture = capture;

    FuncClass fn;
    fn.impl = (FuncVt*)impl;
    FuncClass* pfn = &fn;
    BSTScatterTableBase_ForEachImpl_BSTSet((uint8_t*)self + 8, &pfn);

    if (fn.impl != nullptr)
        fn.impl->destroy((void*)fn.impl != (void*)&fn);

    return capacity;
}
}   // namespace ns_PowerUtils_PowerGrid_GetConditionalCapacity

// @f4 0x140243780
namespace ns_TESObjectREFR_GetCount {
int16_t ExtraDataList_GetCount(void* object);

// Reasoned: ExtraDataList_GetCount of the object at 0x100, widened.
struct TESObjectREFR_GetCount_Owner
{
    int32_t TESObjectREFR_GetCount() const;

    uint8_t unk000[0x100];
    void*   object; // 0x100
};

int32_t TESObjectREFR_GetCount_Owner::TESObjectREFR_GetCount() const
{
    return ExtraDataList_GetCount(object);
}
}   // namespace ns_TESObjectREFR_GetCount

// @f4 0x140243800
namespace ns_BSTSetBase_GetIsElement_PowerUtils {
// src: PC_PDB_2019 0x140243800
// Shared/misc/Workshop.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, typename Traits::hash_policy()(kKey));
        if (pEntry)
        {
            rValue = pEntry->kValue;
            return true;
        }
        return false;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

namespace PowerUtils
{
    struct GridConnection
    {
        bool operator==(const GridConnection& kOther) const
        {
            return uiConnection == kOther.uiConnection && uiConnector == kOther.uiConnector;
        }

        unsigned int uiConnection;
        unsigned int uiConnector;
    };
}

template <>
struct BSTScatterTableDefaultHashPolicy<PowerUtils::GridConnection>
{
    unsigned int operator()(const PowerUtils::GridConnection& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&kKey), 0);
        return uiHash;
    }
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef HashPolicy<Key> hash_policy;
};

struct BSTSetKeyValuePolicy
{
};

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Traits>
class BSTSetBase : public Traits, public BSTSetKeyValuePolicy, public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;

    bool GetIsElement(const key_type& arElem) const;
};

template <class Traits>
bool BSTSetBase<Traits>::GetIsElement(const key_type& arElem) const
{
    return this->FindImpl(arElem, typename Traits::hash_policy()(arElem)) ? true : false;
}

template bool BSTSetBase<BSTSetTraits<PowerUtils::GridConnection, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> >::GetIsElement(
    const PowerUtils::GridConnection& arElem) const;
}   // namespace ns_BSTSetBase_GetIsElement_PowerUtils

// @f4 0x1402438b0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTSet {
// BSTScatterTableEntry<uint, BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*>: one slot of the hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry {
    uint32_t key;
    void* value;
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSet<PowerUtils::GridConnection,BSTScatterTableDefaultHashPolicy>*: the counts of a hash table.
struct UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* BSTScatterTableKernel_GetNewEntry_BSTSet(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTSet(UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entries)
{
    UintBSTSetPowerUtils_GridConnectionBSTScatterTableDefaultHashPolicyEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTSet

// @f4 0x140243910
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple3 {
// BSTScatterTableEntry<TESObjectREFR*, BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys TESObjectREFR* and values BSTArray<BSTTuple3<TESObjectREFR*,float,uint>,BSTArrayHeapAllocator>*: the counts of a hash table.
struct TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple3(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntryKernel::BSTScatterTableKernel_GetNewEntry_BSTTuple3(TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entries)
{
    TESObjectREFRBSTArrayBSTTuple3TESObjectREFRFloatUintBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple3

// @f4 0x140243970
namespace ns_BSTScatterTableKernel_GetNewEntry_PowerUtils_GridConnection {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_PowerUtils_GridConnection(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_PowerUtils_GridConnection

// @f4 0x1402439c0
namespace ns_bhkCollisionFilter_GetNewSystemGroup {
struct Counter
{
    unsigned __int64 field00, field08, field10;
    unsigned int field18;
    unsigned int next;
};

// src: reasoned - advances a sixteen-bit identifier, replacing wrapped zero with ten.
unsigned __int64 AdvanceIdentifier(Counter* counter)
{
    unsigned int next = static_cast<unsigned int>((counter->next + 1u) & 0xffffULL);
    if (next == 0)
        next = 10;
    counter->next = next;
    return next;
}
}   // namespace ns_bhkCollisionFilter_GetNewSystemGroup

// @f4 0x1402439e0
namespace ns_PowerUtils_GridAdjacencyMapNode_GetObjectReference {
extern "C" void TESForm_GetFormByNumericID(int);

struct Self {
    int value;
};

void PowerUtils_GridAdjacencyMapNode_GetObjectReference(Self* self)
{
    TESForm_GetFormByNumericID(self->value);
}
}   // namespace ns_PowerUtils_GridAdjacencyMapNode_GetObjectReference

// @f4 0x1402439f0
namespace ns_BSTScatterTableKernel_GetOccupied_BSTSet {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSTSet(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTSet

// @f4 0x140243a10
namespace ns_BSTScatterTableKernel_GetOccupied_BSTTuple3 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSTTuple3(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTTuple3

// @f4 0x140243a30
namespace ns_BSTScatterTableKernel_GetOccupied_PowerUtils_GridConnection {
// BSTScatterTableKernel_GetOccupied_PowerUtils_GridConnection: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_PowerUtils_GridConnection(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_PowerUtils_GridConnection

// @f4 0x140243a50
namespace ns_TESObjectREFR_GetRelevantWaterType {
struct Obj {
    char m_pad_0x0[0xf0];
    char* m_value;
};

void* TESObjectREFR_GetRelevantWaterType(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x10) : 0; }
}   // namespace ns_TESObjectREFR_GetRelevantWaterType

// @f4 0x140243a70
namespace ns_NiAVObject_GetWorldBoundRadius {
struct Obj {
    char m_pad_0x0[0xbc];
    float m_value;
};

float NiAVObject_GetWorldBoundRadius(Obj* self) { return self->m_value; }
}   // namespace ns_NiAVObject_GetWorldBoundRadius

// @f4 0x140243a80
namespace ns_HK2NI_NiMatrix3 {
extern "C" {
    extern __m128 DirectX_g_XMMask3;
}

struct HK2NI_NiMatrix3_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

extern "C" HK2NI_NiMatrix3_Struct* HK2NI_NiMatrix3(HK2NI_NiMatrix3_Struct* self, const __m128* src) {
    __m128 v0 = *src;
    v0 = _mm_and_ps(v0, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);

    __m128 v1 = *(src + 1);
    v1 = _mm_and_ps(v1, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);

    __m128 v2 = *(src + 2);
    v2 = _mm_and_ps(v2, DirectX_g_XMMask3);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v2);

    return self;
}
}   // namespace ns_HK2NI_NiMatrix3

// @f4 0x140243ab0
namespace ns_HK2NI_NiPoint3 {
// src: the lane masks the game reads (the x, y and z lane of a four-lane vector); they have no symbol-map name
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_Workshop[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_8_Workshop[4];
extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_16_Workshop[4];

struct Vector3
{
    float x;
    float y;
    float z;
};

// src: every lane of the masked value is or'ed into all four lanes
static inline __m128 HorizontalOr(__m128 value)
{
    __m128 shifted = _mm_shuffle_ps(value, value, 0x4e);
    value = _mm_or_ps(shifted, value);
    shifted = _mm_shuffle_ps(value, value, 0xb1);
    return _mm_or_ps(shifted, value);
}

// src: PC_PDB_2019 0x140243ab0 (no symbol-map name: reconstructed from the code)
Vector3* HK2NI_NiPoint3(Vector3* result, const __m128* value)
{
    // src: the float constant the game loads (69.99125f)
    const __m128 scale = _mm_set_ss(69.99125f);

    __m128 x = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_4_Workshop), *value);
    x = HorizontalOr(x);
    x = _mm_mul_ss(x, scale);
    _mm_store_ss(&result->x, x);

    __m128 y = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_8_Workshop), *value);
    y = HorizontalOr(y);
    y = _mm_mul_ss(y, scale);
    _mm_store_ss(&result->y, y);

    __m128 z = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_16_Workshop), *value);
    z = HorizontalOr(z);
    z = _mm_mul_ss(z, scale);
    _mm_store_ss(&result->z, z);

    return result;
}
}   // namespace ns_HK2NI_NiPoint3

// @f4 0x140243b30
namespace ns_HK2NI_NiTransform {
// addr: 0x140243b30
// src: reasoned name

// Keep-XYZ mask (0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0).
extern "C" const __m128i DirectX_g_XMMask3;

// Keep-W mask (0, 0, 0, 0xFFFFFFFF).
extern "C" const __m128i DirectX_g_XMMaskW;

// Translation scale vector (scale, scale, scale, 0.0f).
extern "C" __m128 vHk2BSScaleSC_Workshop;

// Copies three rotation vectors with zeroed W and scales the translation XYZ while preserving destination W.
float* HK2NI_NiTransform(float* dst, const __m128* src)
{
    _mm_store_ps(dst + 0, _mm_and_ps(src[0], _mm_castsi128_ps(DirectX_g_XMMask3)));
    _mm_store_ps(dst + 4, _mm_and_ps(src[1], _mm_castsi128_ps(DirectX_g_XMMask3)));
    _mm_store_ps(dst + 8, _mm_and_ps(src[2], _mm_castsi128_ps(DirectX_g_XMMask3)));

    __m128 keepW = _mm_and_ps(_mm_load_ps(dst + 12), _mm_castsi128_ps(DirectX_g_XMMaskW));
    __m128 scaled = _mm_mul_ps(src[3], vHk2BSScaleSC_Workshop);
    _mm_store_ps(dst + 12, _mm_castsi128_ps(_mm_or_si128(_mm_castps_si128(keepW), _mm_castps_si128(scaled))));
    return dst;
}
}   // namespace ns_HK2NI_NiTransform

// @f4 0x140243b80
namespace ns_HK2NI_float {
extern "C" float fHk2BSScaleSC_Workshop;

float HK2NI(float scalar)
{
    float factor = fHk2BSScaleSC_Workshop;
    return scalar * factor;
}
}   // namespace ns_HK2NI_float

// @f4 0x140243b90
namespace ns_BSTBTreePolicy_HandleUnderflow_TESObjectREFR {
typedef unsigned __int64 TreeKey;

struct KeyTreeNode {
    TreeKey entries[6];
    KeyTreeNode *branches[7];
    unsigned count;

    void copy(unsigned dest, const KeyTreeNode *source, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(TreeKey) * amount;
            memcpy_s(entries + dest, bytes,
                     source->entries + first, bytes);
            bytes = sizeof(KeyTreeNode *) * amount;
            memcpy_s(branches + 1 + dest, bytes,
                     source->branches + 1 + first, bytes);
        }
    }
    void move(unsigned dest, unsigned first, unsigned amount) {
        if (amount) {
            size_t bytes = sizeof(TreeKey) * amount;
            memmove_s(entries + dest, bytes,
                     entries + first, bytes);
            bytes = sizeof(KeyTreeNode *) * amount;
            memmove_s(branches + 1 + dest, bytes,
                     branches + 1 + first, bytes);
        }
    }
};
struct KeyTree {
    void *storage;
    unsigned size;
    KeyTreeNode *root;
    KeyTreeNode *freeNodes;

    // src: REASONED, repairs an underfull child in the six-key search tree.
    void BSTBTreePolicy_HandleUnderflow_TESObjectREFR(KeyTreeNode *parent, KeyTreeNode *node, unsigned &underflow, unsigned index);
};

void KeyTree::BSTBTreePolicy_HandleUnderflow_TESObjectREFR(KeyTreeNode *parent, KeyTreeNode *node,
                                  unsigned &underflow, unsigned index) {
    if (index < parent->count) {
        KeyTreeNode *right = parent->branches[index + 1];
        unsigned transfer = (right->count - 2) / 2;
        node->copy(2, parent, index, 1);
        node->branches[3] = right->branches[0];
        if (transfer) {
            unsigned remain = right->count - transfer;
            if (transfer - 1) {
                memcpy_s(node->entries + 3, (transfer - 1) * sizeof(TreeKey),
                         right->entries, (transfer - 1) * sizeof(TreeKey));
                memcpy_s(node->branches + 4, (transfer - 1) * sizeof(KeyTreeNode *),
                         right->branches + 1, (transfer - 1) * sizeof(KeyTreeNode *));
            }
            parent->copy(index, right, transfer - 1, 1);
            right->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = right;
            if (remain) {
                memmove_s(right->entries, remain * sizeof(TreeKey),
                         right->entries + transfer, remain * sizeof(TreeKey));
                memmove_s(right->branches + 1, remain * sizeof(KeyTreeNode *),
                         right->branches + 1 + transfer, remain * sizeof(KeyTreeNode *));
            }
            right->count = remain;
            node->count = transfer + 2;
            underflow = 0;
        } else {
            unsigned count = parent->count - 1;
            node->copy(3, right, 0, 3);
            right->branches[0] = freeNodes;
            right->count = 0;
            freeNodes = right;
            if (count - index) {
                memmove_s(parent->entries + index, (count - index) * sizeof(TreeKey),
                         parent->entries + index + 1, (count - index) * sizeof(TreeKey));
                memmove_s(parent->branches + 1 + index, (count - index) * sizeof(KeyTreeNode *),
                         parent->branches + 2 + index, (count - index) * sizeof(KeyTreeNode *));
            }
            parent->count = count;
            node->count = 6;
            underflow = count < 3;
        }
    } else {
        --index;
        KeyTreeNode *left = parent->branches[index];
        unsigned count = left->count;
        unsigned transfer = (count - 2) / 2;
        if (transfer) {
            unsigned remain = count - transfer;
            node->move(transfer, 0, 2);
            node->copy(transfer - 1, parent, index, 1);
            node->branches[transfer] = node->branches[0];
            unsigned firstMoved = remain + 1;
            if (transfer - 1) {
                memcpy_s(node->entries, (transfer - 1) * sizeof(TreeKey),
                         left->entries + firstMoved, (transfer - 1) * sizeof(TreeKey));
                memcpy_s(node->branches + 1, (transfer - 1) * sizeof(KeyTreeNode *),
                         left->branches + 1 + firstMoved, (transfer - 1) * sizeof(KeyTreeNode *));
            }
            parent->copy(index, left, remain, 1);
            node->branches[0] = parent->branches[index + 1];
            parent->branches[index + 1] = node;
            node->count = transfer + 2;
            left->count = remain;
            underflow = 0;
        } else {
            parent->branches[index + 1] = node->branches[0];
            left->copy(3, parent, index, 1);
            left->copy(4, node, 0, 2);
            node->branches[0] = freeNodes;
            node->count = 0;
            freeNodes = node;
            left->count = 6;
            unsigned parentCount = parent->count - 1;
            parent->count = parentCount;
            underflow = parentCount < 3;
        }
    }
}
}   // namespace ns_BSTBTreePolicy_HandleUnderflow_TESObjectREFR

// @f4 0x140243fc0
namespace ns_BGSTypedKeywordValueArray_9_HasKeyword {
class TESForm;
TESForm* BGSKeyword_GetTypedKeywordByIndex(uint32_t kind, uint16_t id);

struct IdList {
    uint16_t* ids;
    uint32_t count;
};

// True when one of the ids resolves (as kind 9) to form.
bool BGSTypedKeywordValueArray_9_HasKeyword(IdList* list, TESForm* form) {
    int32_t found = -1;
    for (uint32_t i = 0; i < list->count; ++i) {
        if (BGSKeyword_GetTypedKeywordByIndex(9, list->ids[i]) == form) {
            found = i;
            i = list->count;
        }
    }
    return found != -1;
}
}   // namespace ns_BGSTypedKeywordValueArray_9_HasKeyword

// @f4 0x140244040
namespace ns_BSTScatterTableDefaultHashPolicy_PowerUtils_GridConnection_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_uint64(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_PowerUtils_GridConnection_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_uint64(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_PowerUtils_GridConnection_Hash

// @f4 0x140244580
namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_InitialReserve {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_TESObjectREFR_BSScrapArrayAllocator_InitialReserve(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 8);
}
}   // namespace ns_BSTArray_TESObjectREFR_BSScrapArrayAllocator_InitialReserve

// @f4 0x1402445c0
namespace ns_BSTArray_InitialReserve_TESBoundObject {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_TESBoundObject(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, index, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_TESBoundObject

// @f4 0x140244600
namespace ns_BSTArray_InitialReserve_BSTTuple_TESForm {
struct DispatchView { const void* dispatch; void* receiver; };
extern const char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BSTTuple_TESForm(void* self, uint32_t index)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace ns_BSTArray_InitialReserve_BSTTuple_TESForm

// @f4 0x1402446e0
namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = BSTArrayBase_InsertUninitialized(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace ns_BSTArray_Workshop_WorkshopMenuNode_BSTArrayHeapAllocator_Insert

// @f4 0x140244750
namespace ns_BSTArray_Insert_Workshop {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool BSTArray_Insert_Workshop(BSTArrayInt* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace ns_BSTArray_Insert_Workshop

// @f4 0x1402447c0
namespace ns_BSTArray_InsertUninitialized_Workshop {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_Workshop(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_Workshop(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_Workshop

// @f4 0x140244800
namespace ns_BSTArray_InsertUninitialized_TESObjectREFR {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_TESObjectREFR(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_TESObjectREFR(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace ns_BSTArray_InsertUninitialized_TESObjectREFR

// @f4 0x140244a00
namespace ns_PowerUtils_PowerGrid_IsPowered_TESObjectREFR {
// addr: 0x140244a00
// src: reasoned

struct Item
{
    uint8_t  unk00[0x14];
    uint32_t id;
};

template <class T>
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
    bool empty() const
    {
        return size == 0;
    }

    uint32_t find(T value) const
    {
        uint32_t index = static_cast<uint32_t>(-1);
        for (uint32_t i = 0; i < size && index == static_cast<uint32_t>(-1); ++i)
        {
            if (static_cast<const T*>(data)[i] == value)
            {
                index = i;
            }
        }
        return index;
    }
};

struct Object
{
    bool PowerUtils_PowerGrid_IsPowered(const Item* item) const;

    uint8_t unk00[0x50];
    Array<uint32_t> ids;
};

bool Object::PowerUtils_PowerGrid_IsPowered(const Item* item) const
{
    uint32_t id = item->id;
    bool found = false;
    if (!ids.empty())
    {
        found = ids.find(id) < static_cast<uint32_t>(-1);
    }
    return found;
}
}   // namespace ns_PowerUtils_PowerGrid_IsPowered_TESObjectREFR

// @f4 0x140244a50
namespace ns_PowerUtils_PowerGrid_IsPowered_uint {
// src: PC_PDB_2019 0x140244a50

namespace PowerUtils
{
    // The index value that means "not in the array".
    const unsigned int kInvalidIndex = 0xFFFFFFFF;

    // The engine's dynamic array: block pointer, capacity and element count.
    template <class T>
    class GridArray
    {
    public:
        unsigned int FindIndex(const T& aValue) const
        {
            unsigned int found = kInvalidIndex;
            for (unsigned int i = 0; i < m_uiSize; i++)
            {
                if (found != kInvalidIndex)
                    break;
                if (m_pData[i] == aValue)
                    found = i;
            }
            return found;
        }

        T* m_pData;             // 0x00
        uint32_t m_uiCapacity;  // 0x08
        uint32_t m_uiPad0C;     // 0x0C
        uint32_t m_uiSize;      // 0x10
    };

    struct GridSaveLoadData
    {
        uint32_t m_uiFormID;
        uint32_t m_uiFlags;
    };

    struct GridAdjacencyMap
    {
        uint64_t m_auiHashTable[6];  // 0x00
    };

    class PowerGrid
    {
    public:
        bool IsPowered(unsigned int aFormID);

    private:
        GridAdjacencyMap AdjacencyMap;                    // 0x00
        GridArray<GridSaveLoadData> LoadGameDataA;        // 0x30
        uint32_t LoadElement;                             // 0x48
        GridArray<unsigned int> CurrentlyPoweredA;        // 0x50
        float fCapacity;                                  // 0x68
        float fLoad;                                      // 0x6C
    };

    bool PowerGrid::IsPowered(unsigned int aFormID)
    {
        bool bPowered = false;
        if (CurrentlyPoweredA.m_uiSize != 0)
            bPowered = CurrentlyPoweredA.FindIndex(aFormID) < kInvalidIndex;
        return bPowered;
    }
}
}   // namespace ns_PowerUtils_PowerGrid_IsPowered_uint

// @f4 0x140244ce0
namespace ns_Workshop_FindWorkshopEditItem_IsValid {
// addr: 0x140244ce0
// src: PC_PDB_2019 0x140244ce0 (Workshop::FindWorkshopEditItem::IsValid)
// src: reasoned from the call sequence

struct WorkshopRefCount {
    virtual void Reserved();
    virtual void DeleteThis();
    volatile long value;
};

class LocalTESObjectREFR {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual bool Slot192(bool flag);    // 0x600
};

struct WorkshopReference {
    unsigned char reserved00[0x20];
    WorkshopRefCount count;
};

template <class T>
struct NiPointer {
    T* m_pObject;
};

extern uint32_t Workshop_hCurrentWorkshop;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, WorkshopReference*& out);
// Workshop::IsWorkshopItem
bool Workshop_IsWorkshopItem(const LocalTESObjectREFR& refr);
// Workshop::IsInventoryItem
bool Workshop_IsInventoryItem(const LocalTESObjectREFR& refr);
// Workshop::IsReferenceWithinBuildableArea
bool Workshop_IsReferenceWithinBuildableArea(const WorkshopReference* workshop, const LocalTESObjectREFR& refr);
// Workshop::WorkshopCanScrapRef
bool Workshop_WorkshopCanScrapRef(const LocalTESObjectREFR& refr, bool flag);
// Workshop::WorkshopCanCreateRef
bool Workshop_WorkshopCanCreateRef(const WorkshopReference* workshop, const LocalTESObjectREFR& refr);
// Workshop::CanStoreRef
bool Workshop_CanStoreRef(LocalTESObjectREFR& refr);
// TESObjectREFR::IsWorkshopNPC
bool TESObjectREFR_IsWorkshopNPC(const LocalTESObjectREFR& refr);
// TESObjectREFR::HasUsedMarker
bool TESObjectREFR_HasUsedMarker(const LocalTESObjectREFR& refr);

// Workshop::FindWorkshopEditItem::IsValid
bool Workshop_FindWorkshopEditItem_IsValid(const void* self, LocalTESObjectREFR& arRefr)
{
    WorkshopReference* raw = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, raw);
    bool isItem = Workshop_IsWorkshopItem(arRefr);
    NiPointer<WorkshopReference> spworkshop;
    spworkshop.m_pObject = raw;
    bool result;
    if ((isItem || (TESObjectREFR_IsWorkshopNPC(arRefr) && !arRefr.Slot192(true))
        || ((Workshop_WorkshopCanScrapRef(arRefr, false) || Workshop_WorkshopCanCreateRef(spworkshop.m_pObject, arRefr) || Workshop_CanStoreRef(arRefr) || Workshop_IsInventoryItem(arRefr))
            && Workshop_IsReferenceWithinBuildableArea(spworkshop.m_pObject, arRefr)))
        && !TESObjectREFR_HasUsedMarker(arRefr))
        result = true;
    else
        result = false;
    if (spworkshop.m_pObject) {
        WorkshopRefCount* count = &spworkshop.m_pObject->count;
        if ((_InterlockedDecrement(&count->value) & 0x3ff) == 0)
            count->DeleteThis();
    }
    return result;
}
}   // namespace ns_Workshop_FindWorkshopEditItem_IsValid

// @f4 0x140244dc0
namespace ns_PowerUtils_PowerGrid_LoadGame {
// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 (class name)
class BGSLoadGameBuffer
{
public:
    virtual void Unk00();
    // Returns the version of the save being read.  src: reasoned name
    virtual uint8_t GetVersion();

    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void* dest, uint32_t size, uint32_t elementSize);
    // src: PC_PDB_2019 0x140d06bc0
    bool LoadFormID(uint32_t& formID);
    // src: PC_PDB_2019 0x140d06dc0
    uint32_t LoadVariableSizedValue();
};

// src: PC_PDB_2019 (class name)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

namespace PowerUtils
{
    // The form IDs saved for one grid connection.  src: PC_PDB_2019 (class name)
    struct GridSaveLoadData
    {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
    };

    // src: PC_PDB_2019 (class name)
    class PowerGrid
    {
    public:
        void LoadGame(BGSLoadFormBuffer* buffer);

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        BSTArray<GridSaveLoadData, BSTArrayHeapAllocator> saveData;  // 30
        uint64_t unk48;
        BSTArray<uint32_t, BSTArrayHeapAllocator> formIDs;           // 50
        uint32_t unk68;
        uint32_t unk6C;
    };

    // Reads the grid's connections and counters from a save.
    // src: PC_PDB_2019 0x140244dc0
    void PowerGrid::LoadGame(BGSLoadFormBuffer* buffer)
    {
        uint32_t count = 0;
        buffer->LoadDataEndian(&count, 4, 4);
        saveData.SetSize(count);
        for (uint32_t i = 0; i < count; ++i) {
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk00);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk04);
            buffer->LoadFormID(static_cast<GridSaveLoadData*>(saveData.data)[i].unk08);
        }
        buffer->LoadDataEndian(&unk68, 4, 4);
        buffer->LoadDataEndian(&unk6C, 4, 4);
        if (buffer->GetVersion() >= 0x37) {
            uint32_t formIDCount = buffer->LoadVariableSizedValue();
            formIDs.SetSize(formIDCount);
            for (uint32_t i = 0; i < formIDCount; ++i) {
                buffer->LoadFormID(static_cast<uint32_t*>(formIDs.data)[i]);
            }
        }
    }
}
}   // namespace ns_PowerUtils_PowerGrid_LoadGame

// @f4 0x140244ee0
namespace ns_PowerUtils_PowerGrid_LoadGrid {
// addr: 0x140244ee0
// src: reasoned (power grid load: element count chunk, array reset, resize)

class File {
public:
    bool TESFile_GetChunkData_uint(void* apData, uint32_t auiSize);
};

template <class T, class Allocator>
class Array : public Allocator, public BSTArrayBase {
public:
    bool BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_SetSize(uint32_t auiSize);
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct SaveLoadData;

class Grid {
public:
    void PowerUtils_PowerGrid_LoadGrid(File* apFile);

    uint8_t unk00[0x30];
    Array<SaveLoadData, BSTArrayHeapAllocator> saveLoadData;
    uint32_t loadElement;
};

void Grid::PowerUtils_PowerGrid_LoadGrid(File* apFile)
{
    uint32_t edgeCount = 0;
    apFile->TESFile_GetChunkData_uint(&edgeCount, 4);
    saveLoadData.clear();
    if (edgeCount) {
        saveLoadData.BSTArray_PowerUtils_GridSaveLoadData_BSTArrayHeapAllocator_SetSize(edgeCount);
    }
    loadElement = 0;
}
}   // namespace ns_PowerUtils_PowerGrid_LoadGrid

// @f4 0x140244f50
namespace ns_PowerUtils_PowerGrid_LoadNode {
struct Entry {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct EntryList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Entry* entries;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t count;
};

void TESFile_GetChunkData_uint(void* dest, void* src, uint32_t size);

void PowerUtils_PowerGrid_LoadNode(EntryList* list, void* src)
{
    uint32_t index = list->count;
    Entry* slot = list->entries + index;
    TESFile_GetChunkData_uint(src, slot, 12);
    list->count++;
}
}   // namespace ns_PowerUtils_PowerGrid_LoadNode

// @f4 0x140244f90
namespace ns_PowerUtils_PowerGrid_Merge {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

struct Object3
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct StackObj20
{
    void* m0;
    void* m8;
    uint8_t pad10[0x8];
    Object2* m18;
};

extern void* std_Func_impl_vftable_lambda_f84b8c60[];
void* BSTScatterTableBase_ForEachImpl_BSTSet(void*, void*);
void* BSTScatterTableKernel_NoOpFunctor_BSTSet(void*, void*);

void PowerUtils_PowerGrid_Merge(void* apArg1, Object* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    void* result;
    void* result2;
    Object3* sub;
    Object4* cur;
    int count;

    tmp.m8 = apArg1;
    tmp.m0 = std_Func_impl_vftable_lambda_f84b8c60;
    tmp.m18 = (Object2*)&tmp;
    tmp2 = &tmp;
    result = BSTScatterTableBase_ForEachImpl_BSTSet(&apArg2->m8, &tmp2);

    if (tmp.m18 != 0)
    {
        result2 = tmp.m18->vf4(((void*)tmp.m18 != (void*)&tmp));
    }

    sub = (Object3*)&apArg2->m8;
    cur = (Object4*)sub->m20;

    if (cur != 0)
    {
        count = sub->m4;
        if (count != 0)
        {
            while (count != 0)
            {
                --count;
                if (cur->m10 != 0)
                {
                    void* result3 = BSTScatterTableKernel_NoOpFunctor_BSTSet(cur, (uint8_t*)cur + 8);
                    cur->m10 = 0;
                }
                cur = (Object4*)((uint8_t*)cur + 0x18);
            }
        }
    }
    else
    {
        sub->m4 = 0;
    }

    sub->m8 = sub->m4;
    sub->mc = sub->m4;
}
}   // namespace ns_PowerUtils_PowerGrid_Merge

// @f4 0x140245050
namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_MoveItems {
struct Workshop_DeletedItemInfo;  // Workshop::DeletedItemInfo

// BSTArray<Workshop::DeletedItemInfo*, BSTArrayHeapAllocator>
struct Workshop_DeletedItemInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Workshop_DeletedItemInfoPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(Workshop_DeletedItemInfo*));
}
}   // namespace ns_BSTArray_Workshop_DeletedItemInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x140245080
namespace ns_BSTArray_MoveItems_BuildableAreaEvent {
struct BSTEventSinkWorkshop_BuildableAreaEvent;  // BSTEventSink<Workshop::BuildableAreaEvent>

// BSTArray<BSTEventSink<Workshop::BuildableAreaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_BuildableAreaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_BuildableAreaEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_BuildableAreaEvent*));
}
}   // namespace ns_BSTArray_MoveItems_BuildableAreaEvent

// @f4 0x1402450b0
namespace ns_BSTArray_MoveItems_ItemDestroyedEvent {
struct BSTEventSinkWorkshop_ItemDestroyedEvent;  // BSTEventSink<Workshop::ItemDestroyedEvent>

// BSTArray<BSTEventSink<Workshop::ItemDestroyedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemDestroyedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemDestroyedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemDestroyedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemDestroyedEvent

// @f4 0x1402450e0
namespace ns_BSTArray_MoveItems_ItemGrabbedEvent {
struct BSTEventSinkWorkshop_ItemGrabbedEvent;  // BSTEventSink<Workshop::ItemGrabbedEvent>

// BSTArray<BSTEventSink<Workshop::ItemGrabbedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemGrabbedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemGrabbedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemGrabbedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemGrabbedEvent

// @f4 0x140245110
namespace ns_BSTArray_MoveItems_ItemMovedEvent {
struct BSTEventSinkWorkshop_ItemMovedEvent;  // BSTEventSink<Workshop::ItemMovedEvent>

// BSTArray<BSTEventSink<Workshop::ItemMovedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemMovedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemMovedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemMovedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemMovedEvent

// @f4 0x140245140
namespace ns_BSTArray_MoveItems_ItemPlacedEvent {
struct BSTEventSinkWorkshop_ItemPlacedEvent;  // BSTEventSink<Workshop::ItemPlacedEvent>

// BSTArray<BSTEventSink<Workshop::ItemPlacedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemPlacedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemPlacedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemPlacedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemPlacedEvent

// @f4 0x140245170
namespace ns_BSTArray_MoveItems_ItemRepairedEvent {
struct BSTEventSinkWorkshop_ItemRepairedEvent;  // BSTEventSink<Workshop::ItemRepairedEvent>

// BSTArray<BSTEventSink<Workshop::ItemRepairedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemRepairedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemRepairedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemRepairedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemRepairedEvent

// @f4 0x1402451a0
namespace ns_BSTArray_MoveItems_ItemScrappedEvent {
struct BSTEventSinkWorkshop_ItemScrappedEvent;  // BSTEventSink<Workshop::ItemScrappedEvent>

// BSTArray<BSTEventSink<Workshop::ItemScrappedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWorkshop_ItemScrappedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkWorkshop_ItemScrappedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkWorkshop_ItemScrappedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_ItemScrappedEvent
