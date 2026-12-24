// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include "BSTArray.h"

// @f4 0x140639000
namespace ns_LoadedAreaBound_ClearBound {
struct hknpBodyId
{
    hknpBodyId() throw() {}
    unsigned int m_serialAndIndex;
};

struct hknpEventHandlerInput;
struct hknpEvent;

class hkBool
{
public:
    hkBool() throw() {}
    char m_bool;
};

struct hkSignal
{
    hkBool unsubscribeInternal(void* object, const void* f, int size);

    template <typename F>
    hkBool unsubscribe(void* object, F f)
    {
        return unsubscribeInternal(object, &f, sizeof(f));
    }
};

struct hknpEventSignal : public hkSignal {};

struct hknpEventType
{
    enum Enum { TYPE_0 = 0, TYPE_12 = 12 };
};

class hknpWorld
{
public:
    hknpEventSignal& getEventSignal(hknpEventType::Enum type);
    hknpEventSignal& getEventSignal(hknpEventType::Enum type, hknpBodyId id);
};

class bhkNPCollisionObject
{
public:
    virtual ~bhkNPCollisionObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    hknpBodyId GetBodyId() const;
};

class TESObjectCELL;
class hknpBSWorld : public hknpWorld {};

extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];
void LoadedAreaBound_BroadphaseExit(const hknpEventHandlerInput&, const hknpEvent&);

class LoadedAreaBound : public NiRefObject
{
public:
protected:
    void ClearBound(unsigned int aiIndex);
    static void ContactEvent(const hknpEventHandlerInput&, const hknpEvent&);

public:
    char pad[0x20];
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
};

// src: PC_PDB_2019 0x140639000
void LoadedAreaBound::ClearBound(unsigned int aiIndex)
{
    if (aiIndex >= 6)
        return;
    bhkNPCollisionObject*& slot = LoadedAreaBound_pBoundCollisionsAS[aiIndex];
    if (slot)
    {
        hknpEventSignal& contact = pWorld->getEventSignal(hknpEventType::TYPE_0, slot->GetBodyId());
        contact.unsubscribe(0, &LoadedAreaBound::ContactEvent);
        hknpEventSignal& other = pWorld->getEventSignal(hknpEventType::TYPE_12);
        other.unsubscribe(0, &LoadedAreaBound_BroadphaseExit);
        slot->Slot47();
        delete slot;
        slot = 0;
    }
}
}   // namespace ns_LoadedAreaBound_ClearBound

// @f4 0x140639230
namespace ns_LoadedAreaBound_BroadphaseExit {
struct hknpEventHandlerInput;

struct hknpEvent
{
    uint64_t unk00;
};

struct hknpUnaryBodyEvent : public hknpEvent
{
    hknpBodyId bodyId;   // 0x08
};

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinimumSize> struct BSTScatterTableTraits;
template <class Key, class Value, class KeyValuePolicy> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool SetAtImpl(const hknpBodyId& key, const hknpBodyId& value);
};

class BodyIdSet :
    public BSTScatterTableBase<
        BSTScatterTableTraits<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<hknpBodyId>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<hknpBodyId, hknpBodyId, BSTSetKeyValuePolicy> >, 8> >
{
public:
    bool Insert(const hknpBodyId& bodyId) { return SetAtImpl(bodyId, bodyId); }
};

extern BodyIdSet LoadedAreaBound_BroadphaseExitSet_at_8;   // the bodies that left the loaded area

class LoadedAreaBound
{
protected:
    static void BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event);
};

// src: STRING "LoadedAreaBound::BroadphaseExit" (the name under which LoadedAreaBound::Create subscribes it to the physics event)
// Remembers a body that has left the bounds of the loaded area.
void LoadedAreaBound::BroadphaseExit(const hknpEventHandlerInput& input, const hknpEvent& event)
{
    LoadedAreaBound_BroadphaseExitSet_at_8.Insert(static_cast<const hknpUnaryBodyEvent&>(event).bodyId);
}
}   // namespace ns_LoadedAreaBound_BroadphaseExit

// @f4 0x140639250
namespace ns_LoadedAreaBound_ComputeSpeedReflector {
// src: PC_PDB_2019 0x140639250
// LoadedAreaBound::ComputeSpeedReflector: speed scale to apply to a body hitting one of the bound walls.

struct hknpBodyId
{
	unsigned int m_serialAndIndex;
	bool operator==(const hknpBodyId& arOther) const { return m_serialAndIndex == arOther.m_serialAndIndex; }
};

class hknpBody
{
public:
	char m_transform[0x60];
	hknpBodyId m_id;
};

class bhkNPCollisionObject
{
public:
	hknpBody* AccessBody();
};

class LoadedAreaBound
{
protected:
	hkVector4f ComputeSpeedReflector(const hknpBodyId& arBoundId) const;
};

extern __m128 xmm_3f8000003f8000003f8000003f800000;                       // (1,1,1,1)
extern bhkNPCollisionObject* LoadedAreaBound_pBoundCollisionsAS[6];     // the six bound walls

hkVector4f LoadedAreaBound::ComputeSpeedReflector(const hknpBodyId& arBoundId) const
{
	hkVector4f reflector;
	reflector.m_quad = xmm_3f8000003f8000003f8000003f800000;
	hknpBodyId id = arBoundId;
	bhkNPCollisionObject** ppWall = LoadedAreaBound_pBoundCollisionsAS;
	for (; ppWall != LoadedAreaBound_pBoundCollisionsAS + 6; ++ppWall)
	{
		if (*ppWall && (*ppWall)->AccessBody()->m_id == id)
			break;
	}
	switch (ppWall - LoadedAreaBound_pBoundCollisionsAS)
	{
	case 0:
	case 1:
		reflector.m_quad.m128_f32[2] = -0.3f;
		break;
	case 2:
	case 5:
		reflector.m_quad.m128_f32[1] = -0.3f;
		break;
	case 3:
	case 4:
		reflector.m_quad.m128_f32[0] = -0.3f;
		break;
	}
	return reflector;
}
}   // namespace ns_LoadedAreaBound_ComputeSpeedReflector

// @f4 0x140639350
namespace ns_lambda_74d2640f_operator_call {
struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// The handle of a physics body.
struct hknpBodyId : public hknpBodyIdBase {
};

// A physics body.
class hknpBody {
public:
    enum FlagsEnum {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    };

    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }

    char unk00[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    char unk44[0x4C];
};

class hknpWorld;
class hknpMotionManager;

// Owns the bodies of a physics world.
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

// A physics world.
class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.isValid() && bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity())
            && m_bodyManager.m_bodies[bodyId.value()].isValid();
    }

    hknpBodyManager m_bodyManager;
};

// Guards a world against access from two threads at once.
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// The game's physics world.
class hknpBSWorld : public hknpWorld {
public:
    // Holds read access to a world for the length of a scope.
    struct ReadAccessScope {
        ReadAccessScope(hknpThreadSafetyCheck& arCheck) : rCheck(arCheck) { rCheck.acquireReadAccess(); }
        ~ReadAccessScope() { rCheck.releaseReadAccess(); }
        hknpThreadSafetyCheck& rCheck;
    };

    // True when the id names a body that is in the world; the test is made with read access held.
    __forceinline hkBool32 IsBodyValid(hknpBodyId aBodyId) const
    {
        ReadAccessScope lock(worldLock);
        return isBodyValid(aBodyId);
    }

    char unk30[0x660];
    mutable hknpThreadSafetyCheck worldLock;
};

template <class T>
class hkLocalArray : public hkArray<T> {
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// The invisible walls around the loaded area.
class LoadedAreaBound {
public:
    struct WarpBodyFunctor;

protected:
    bool WarpPhysicsBody(const hknpBSWorld& arWorld, hknpBodyId aBodyId, hkLocalArray<hknpBodyId>& arWarpedBodies);

    char unk00[0x38];
    hknpBSWorld* pWorld;
};

// Warps one body, unless it was warped already or is no longer in the world.
struct LoadedAreaBound::WarpBodyFunctor {
    BSContainer::ForEachResult operator()(hknpBodyId aBodyId) const;

    hkLocalArray<hknpBodyId>& rWarpedBodies;
    LoadedAreaBound* pBound;
};

// src: PC_PDB_2019 0x140639350
BSContainer::ForEachResult LoadedAreaBound::WarpBodyFunctor::operator()(hknpBodyId aBodyId) const
{
    if (rWarpedBodies.indexOf(aBodyId) == -1) {
        if (pBound->pWorld->IsBodyValid(aBodyId)) {
            pBound->WarpPhysicsBody(*pBound->pWorld, aBodyId, rWarpedBodies);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace ns_lambda_74d2640f_operator_call

// @f4 0x140639430
namespace ns_lambda_218a6d93_operator_call {
struct Target;

struct Item;

// The state the visitor fills in: the largest scaled value seen so far is kept at +0x18.
struct VisitState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float maxValue;
};

Target* ExtraDataList_GetCellHfCollision(void* handle);
void CellHfCollision_CalcAabb(Target* target, VisitState* state);
bool TESObjectCELL_GetMaxHeight(Item* item, float* value);

extern float fBS2HkScaleSC_LoadedAreaBound;

struct ItemVisitor {
    VisitState* state;

    int lambda_218a6d93_operator_call(Item* const& entry);
};

// Visits one item: passes its target to the state, then raises the state's maximum to the item's scaled value.
int ItemVisitor::lambda_218a6d93_operator_call(Item* const& entry)
{
    Item* item = entry;
    if (item) {
        void* handle = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(item) + 0x48);
        Target* target = ExtraDataList_GetCellHfCollision(handle);
        if (target)
            CellHfCollision_CalcAabb(target, state);
        float value = 0.0f;
        if (TESObjectCELL_GetMaxHeight(item, &value)) {
            float scaled = fBS2HkScaleSC_LoadedAreaBound * value;
            state->maxValue = (scaled > state->maxValue) ? scaled : state->maxValue;
        }
    }
    return 1;
}
}   // namespace ns_lambda_218a6d93_operator_call

// @f4 0x1406394d0
namespace ns_lambda_87f288ee_operator_call {
struct Object;
struct Result0;

struct Object
{
	unsigned int u0;
};

struct Result0
{
	char pad00[0x60];
	unsigned int u60;
};

Result0* bhkNPCollisionObject_AccessBody(unsigned __int64);

unsigned char lambda_87f288ee_operator_call(Object* apThis, unsigned __int64 auiArg1)
{
	if (auiArg1)
	{
	unsigned int v0 = apThis->u0;
	Result0* r0 = bhkNPCollisionObject_AccessBody(auiArg1);
	Result0* v1 = r0;
	if (r0->u60 == v0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_lambda_87f288ee_operator_call

// @f4 0x140639520
namespace ns_lambda_84b57a48_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_84b57a48_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_84b57a48_operator_call

// @f4 0x1406395a0
namespace ns_lambda_726b8d50_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_726b8d50_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_726b8d50_operator_call

// @f4 0x140639670
namespace ns_lambda_bd01d0ca_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_bd01d0ca_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_bd01d0ca_operator_call

// @f4 0x1406396c0
namespace ns_lambda_bd01d0ca_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_bd01d0ca_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_bd01d0ca_helper_func_cdecl

// @f4 0x140639740
namespace ns_lambda_130d5f11_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_130d5f11_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_130d5f11_operator_call

// @f4 0x140639760
namespace ns_lambda_130d5f11_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_130d5f11_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_130d5f11_helper_func_cdecl

// @f4 0x140639790
namespace ns_BSTArray_ForEach_lambda_218a6d93 {
extern "C" void* ExtraDataList_GetCellHfCollision(void* value);
extern "C" void CellHfCollision_CalcAabb(void* component, void* state);
extern "C" bool TESObjectCELL_GetMaxHeight(void* object, float* value);

extern "C" float fBS2HkScaleSC_LoadedAreaBound;

// A reference-counted object in the array.  src: reasoned name
struct ElementObject
{
    uint8_t m_auGap00[0x48];
    void* m_pField48;  // 0x48
};

// One 16-byte array element.  src: reasoned name
#pragma pack(push, 1)
union Element
{
    struct Fields
    {
        ElementObject* m_pObject;  // 0x00
        uint64_t m_uField08;       // 0x08
    } m_kFields;
    __m128 m_v;
};
#pragma pack(pop)

// The shared state the values are written to.  src: reasoned name
struct SharedState
{
    uint8_t m_auGap00[0x18];
    float m_fField18;  // 0x18
};

// The holder of the shared state.  src: reasoned name
struct StateHolder
{
    SharedState* m_pState;  // 0x00
};

// The array of elements.  src: reasoned name
struct ElementArray
{
    Element* m_pData;     // 0x00
    uint32_t m_uCapacity; // 0x08
    uint32_t m_uPad0c;    // 0x0c
    uint32_t m_uCount;    // 0x10
};

// src: reasoned name — updates the shared state from the array elements.
int32_t BSTArray_ForEach_lambda_218a6d93(ElementArray* self, StateHolder* holder)
{
    Element* end = NULL;
    Element* begin = end;
    if (self->m_uCount)
        begin = self->m_pData;
    if (self->m_uCount)
        end = self->m_pData + self->m_uCount;

    if (begin == end)
        return 1;

    for (Element* position = begin; position != end; ++position)
    {
        __m128 raw = _mm_loadu_ps((const float*)position);
        ElementObject* object = (ElementObject*)(uintptr_t)_mm_cvtsi128_si64(_mm_castps_si128(raw));
        if (object)
        {
            void* component = ExtraDataList_GetCellHfCollision(object->m_pField48);
            if (component)
                CellHfCollision_CalcAabb(component, holder->m_pState);

            float value = 0.0f;
            if (TESObjectCELL_GetMaxHeight(object, &value))
            {
                SharedState* state = holder->m_pState;
                float scaled = value * fBS2HkScaleSC_LoadedAreaBound;
                float current = state->m_fField18;
                state->m_fField18 = (scaled > current) ? scaled : current;
            }
        }
    }

    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_218a6d93

// @f4 0x140639860
namespace ns_BSTSetBase_ForEach_lambda_74d2640f {
extern "C" uint32_t lambda_74d2640f_operator_call(void* visitor, uint32_t key);

struct _140639860_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639860_Entry* next;
};

struct _140639860_Iter {
    _140639860_Entry* cur;
    _140639860_Entry* end;

    _140639860_Iter(_140639860_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639860_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639860_Entry* entries;

    _140639860_Iter Begin() const {
        return _140639860_Iter(entries, cap);
    }

    _140639860_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _140639860_TraverseEntries(_140639860_Table* table, void* visitor) {
    _140639860_Iter it = table->Begin();
    _140639860_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_74d2640f_operator_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_74d2640f

// @f4 0x140639900
namespace ns_BSTScatterTableBase_ForEachImpl_LoadedAreaBound {
extern "C" uint32_t lambda_74d2640f_operator_call(void* visitor, uint32_t key);

struct _140639900_Entry {
    uint32_t key;
    uint32_t padKey;
    _140639900_Entry* next;
};

struct _140639900_Iter {
    _140639900_Entry* cur;
    _140639900_Entry* end;

    _140639900_Iter(_140639900_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140639900_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _140639900_Entry* entries;

    _140639900_Iter Begin() const {
        return _140639900_Iter(entries, cap);
    }

    _140639900_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _140639900_TraverseEntries(_140639900_Table* table, void** visitorPtr) {
    _140639900_Iter it = table->Begin();
    _140639900_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_74d2640f_operator_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_LoadedAreaBound

// @f4 0x1406399b0
namespace ns_BSTScatterTableBase_KillTable_void_hknpBodyId_hknpBodyId_bool {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_void_hknpBodyId_hknpBodyId_bool(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_hknpBodyId_hknpBodyId_bool

// @f4 0x140639a70
namespace ns_BSTScatterTableKernel_SetAt_LoadedAreaBound {
struct ScatterEntry {
    uint32_t key;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_LoadedAreaBound(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal);
};

// src: PC_PDB_2019 0x140639a70
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_LoadedAreaBound(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_LoadedAreaBound

// @f4 0x140639ba0
namespace ns_BSTScatterTableBase_SetAtImpl_LoadedAreaBound {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_LoadedAreaBound(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_LoadedAreaBound(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_LoadedAreaBound(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_LoadedAreaBound(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_LoadedAreaBound(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_LoadedAreaBound

// @f4 0x140639c30
namespace ns_std_Find_if_bhkNPCollisionObject_lambda_87f288ee_bhkNPCollisionObject_bhkNPCollisionObject_lambda_87f288ee {
struct Info {
    char pad[0x60];
    uint32_t id;
};

struct Elem;
Info* bhkNPCollisionObject_AccessBody(Elem* e);

struct Pred {
    uint32_t key;
    bool operator()(Elem* e) const
    {
        return e && bhkNPCollisionObject_AccessBody(e)->id == key;
    }
};

static inline bool Test(Pred p, Elem* e) { return p(e); }
Elem** std_Find_if_bhkNPCollisionObject_lambda_87f288ee_bhkNPCollisionObject_bhkNPCollisionObject_lambda_87f288ee(Elem** first, Elem** last, Pred pred)
{
    for (; first != last; ++first) {
        if (Test(pred, *first))
            break;
    }
    return first;
}
}   // namespace ns_std_Find_if_bhkNPCollisionObject_lambda_87f288ee_bhkNPCollisionObject_bhkNPCollisionObject_lambda_87f288ee

// @f4 0x140639d00
namespace ns_std_find_if_bhkNPCollisionObject_lambda_87f288ee_LoadedAreaBound {
struct Object
{
    char pad00[0x60];
    uint32_t id;    // 0x60
};

Object* bhkNPCollisionObject_AccessBody(void* item);

struct MatchId
{
    uint32_t id;
    bool operator()(void* item) const { return item && bhkNPCollisionObject_AccessBody(item)->id == id; }
};

// std::find_if-style search.
template <class It, class Pred>
It FindIf(It first, It last, Pred pred)
{
    for (; first != last; ++first)
        if (pred(*first))
            break;
    return first;
}

void** std_find_if_bhkNPCollisionObject_lambda_87f288ee_LoadedAreaBound(void** first, void** last, MatchId pred)
{
    return FindIf(first, last, pred);
}
}   // namespace ns_std_find_if_bhkNPCollisionObject_lambda_87f288ee_LoadedAreaBound

// @f4 0x140639d60
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_ctor

// @f4 0x140639f00
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleHknpBodyIdHknpBodyIdArray::BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_dtor

// @f4 0x140639f50
namespace ns_BSTScatterTableBase_dtor_LoadedAreaBound {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_LoadedAreaBound(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_LoadedAreaBound
