// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include <new>

// @f4 0x1416269a0
namespace ns_BShkbAnimationGraph_GetGraphTypeImpl {
extern char BShkbAnimationGraph_GraphTypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbAnimationGraph_GetGraphTypeImpl() const;
};

const void* BGSProcedureRangeExecState::BShkbAnimationGraph_GetGraphTypeImpl() const
{
    return &BShkbAnimationGraph_GraphTypeName;
}
}   // namespace ns_BShkbAnimationGraph_GetGraphTypeImpl

// @f4 0x1416269b0
namespace ns_BShkbAnimationGraph_GetRootTransformImpl {
void HK2NINS_NiTransform_hkQsTransformf(void* target, void* data);

struct Block {
    char unk00[0x14];
    short offset;  // 14
};

struct Holder {
    Block* block;  // 00
};

struct Object {
    char unk000[0x1f8];
    Holder* holder;  // 1f8
};

// src: reasoned; HK2NINS_NiTransform_hkQsTransformf on the target with the block data at its +0x14 offset; returns true. Name unknown.
bool BShkbAnimationGraph_GetRootTransformImpl(const Object* object, void* target)
{
    Block* block = object->holder->block;
    HK2NINS_NiTransform_hkQsTransformf(target, (char*)block + block->offset);
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetRootTransformImpl

// @f4 0x141626a00
namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_bool {
void BShkbAnimationGraph_SetWordVariableImplHelper_bool();

void BShkbAnimationGraph_SetVariableImpl_BSFixedString_bool(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_bool();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_bool

// @f4 0x141626a10
namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_float {
void BShkbAnimationGraph_SetWordVariableImplHelper_float();

void BShkbAnimationGraph_SetVariableImpl_BSFixedString_float(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_float();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_float

// @f4 0x141626a20
namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_int {
void BShkbAnimationGraph_SetWordVariableImplHelper_int();

void BShkbAnimationGraph_SetVariableImpl_BSFixedString_int(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_int();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_int

// @f4 0x141626a30
namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiPoint3 {
struct Vector4
{
    Vector4(const NiPoint3& point) : x(point.x), y(point.y), z(point.z), w(0.0f) {}

    float x;
    float y;
    float z;
    float w;
};

struct VectorTarget;
void BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f(VectorTarget* target, void* key, const Vector4& value);

// Forwards a point as a four-component vector with w = 0.
void BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiPoint3(VectorTarget* target, void* key, const NiPoint3& point)
{
    BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f(target, key, Vector4(point));
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiPoint3

// @f4 0x141626a80
namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiQuaternion {
struct PhysicsPose;
struct BoneName;

struct ScalarFirstQuaternion
{
    float w, x, y, z;
};

struct __declspec(align(16)) PhysicsQuaternion
{
    float x, y, z, w;
};

bool BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(PhysicsPose* pose, const BoneName& bone,
                  const PhysicsQuaternion& rotation);

bool BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiQuaternion(PhysicsPose* pose, const BoneName& bone,
                  const ScalarFirstQuaternion& rotation)
{
    PhysicsQuaternion converted;
    converted.x = rotation.x;
    converted.y = rotation.y;
    converted.z = rotation.z;
    converted.w = rotation.w;
    return BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(pose, bone, converted);
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_BSFixedString_NiQuaternion

// @f4 0x141626af0
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_bool {
void BShkbAnimationGraph_GetWordVariableImplHelper_bool();

void BShkbAnimationGraph_GetVariableImpl_BSFixedString_bool(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_bool();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_bool

// @f4 0x141626b00
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_float {
void BShkbAnimationGraph_GetWordVariableImplHelper_float();

void BShkbAnimationGraph_GetVariableImpl_BSFixedString_float(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_float();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_float

// @f4 0x141626b10
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_int {
void BShkbAnimationGraph_GetWordVariableImplHelper_int();

void BShkbAnimationGraph_GetVariableImpl_BSFixedString_int(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_int();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_int

// @f4 0x141626b20
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiPoint3 {
__declspec(align(16)) struct hkVector4
{
    __m128 quad;
};

// Lane masks selecting x, y and z.
extern const hkVector4 hkVector4fComparison_maskToComparison_4_BShkbAnimationGraph;
extern const hkVector4 hkVector4fComparison_maskToComparison_8_BShkbAnimationGraph;
extern const hkVector4 hkVector4fComparison_maskToComparison_16_BShkbAnimationGraph;

// Picks the lane selected by mask and returns it as a scalar.
inline float SelectLane(const __m128& value, const hkVector4& mask)
{
    __m128 masked = _mm_and_ps(mask.quad, value);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    __m128 lane = _mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair);
    return _mm_cvtss_f32(lane);
}

struct CharacterProxy
{
    bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkVector4f(void* key, hkVector4& position);
    bool BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiPoint3(void* key, NiPoint3& position);
};

bool CharacterProxy::BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiPoint3(void* key, NiPoint3& position)
{
    hkVector4 value;
    bool found = BShkbAnimationGraph_GetQuadVariableImplHelper_hkVector4f(key, value);
    if (found)
    {
        position.x = SelectLane(value.quad, hkVector4fComparison_maskToComparison_4_BShkbAnimationGraph);
        position.y = SelectLane(value.quad, hkVector4fComparison_maskToComparison_8_BShkbAnimationGraph);
        position.z = SelectLane(value.quad, hkVector4fComparison_maskToComparison_16_BShkbAnimationGraph);
    }
    return found;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiPoint3

// @f4 0x141626bb0
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiQuaternion {
extern "C" bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(void* self, void* a2, void* out);

extern "C" void BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiQuaternion(void* self, void* a2, float* out)
{
    float tmp[4];
    if (BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(self, a2, tmp)) {
        out[1] = tmp[0];
        out[2] = tmp[1];
        out[3] = tmp[2];
        out[0] = tmp[3];
    }
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_NiQuaternion

// @f4 0x141626c10
namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_hkQuaternionf {
void BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf();

void BShkbAnimationGraph_GetVariableImpl_BSFixedString_hkQuaternionf(void)
{
    BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_BSFixedString_hkQuaternionf

// @f4 0x141626c20
namespace ns_BShkbAnimationGraph_HasRagdollImpl {
struct Obj {
    char m_pad_0x0[0x210];
    void* m_value;
};

bool BShkbAnimationGraph_HasRagdollImpl(Obj* self) { return self->m_value != 0; }
}   // namespace ns_BShkbAnimationGraph_HasRagdollImpl

// @f4 0x141626c40
namespace ns_BShkbAnimationGraph_GetWroteTransformToCharacterImpl {
struct AnimationGraphFlag {
    uint8_t value;

    AnimationGraphFlag(uint8_t value) : value(value) {}
    bool IsSet() const { return value != 0; }
};

struct AnimationGraphState {
    char unknown[0x1e];
    AnimationGraphFlag flag;
};

struct BShkbAnimationGraph {
    char unknown[0x208];
    const AnimationGraphState* state;

    bool GetWroteTransformToCharacterImpl() const;
};

bool BShkbAnimationGraph::GetWroteTransformToCharacterImpl() const
{
    const AnimationGraphFlag flag = state
        ? state->flag : AnimationGraphFlag(0);
    return flag.IsSet();
}
}   // namespace ns_BShkbAnimationGraph_GetWroteTransformToCharacterImpl

// @f4 0x1416330f0
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbUtils_ClipGeneratorSaveData {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_ctor_BShkbUtils_ClipGeneratorSaveData(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbUtils_ClipGeneratorSaveData

// @f4 0x141633120
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_void {
extern "C" {
    void BSFixedString_ctor_void(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BShkbUtils_ClipGeneratorSaveData_ctor_void(void* self) {
    BSFixedString_ctor_void(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_void

// @f4 0x141633160
namespace ns_BShkNonTransformController_ConstructionInfo_ctor {
// src: reasoned
struct Wrapper
{
    Wrapper(void* target);

    void* target; // 0x00
};

void BShkNonTransformController_ConstructionInfo_ParseName(Wrapper* wrapper); // registers the wrapper

// Constructor.
Wrapper::Wrapper(void* t) : target(t)
{
    BShkNonTransformController_ConstructionInfo_ParseName(this);
}
}   // namespace ns_BShkNonTransformController_ConstructionInfo_ctor

// @f4 0x141633230
namespace ns_BShkbUtils_DataToSave_ctor {
struct ContextSlot;
ContextSlot* BSTObjectArenaScrapAllocBase_ctor(ContextSlot* slot);
struct ContextSlot {
    void* context;
    ContextSlot() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct Bucket {
    ContextSlot slot;
    void* head;
    void** tail;
    uintptr_t first, second, third, fourth;
    uint32_t count;

    Bucket() : head(0), tail(&head), first(0), second(0), third(0), fourth(0), count(0) {}
};

struct BucketSet {
    Bucket bucket0;
    Bucket bucket1;
    Bucket bucket2;
    Bucket bucket3;
    Bucket bucket4;
    Bucket bucket5;
    Bucket bucket6;
    Bucket bucket7;
    Bucket bucket8;
    Bucket bucket9;
    Bucket bucket10;
    Bucket bucket11;
    Bucket bucket12;
    Bucket bucket13;
    Bucket bucket14;
    Bucket bucket15;
    Bucket bucket16;
    Bucket bucket17;
    BucketSet();
};

// src: initializes eighteen 64-byte buckets with a context, an empty list and zero counters.
BucketSet::BucketSet() {}
}   // namespace ns_BShkbUtils_DataToSave_ctor

// @f4 0x1416335b0
namespace ns_GraphPhysicsStepListener_ctor {
extern "C" const void* GraphPhysicsStepListener_vftable[];
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

struct GraphArray { BSTArrayHeapAllocator allocator; BSTArrayBase elements; };
union GraphLock {
    BSSpinLock lock;
    struct { unsigned owningThread; volatile unsigned lockCount; };
    volatile unsigned __int64 pair;
};
struct GraphPhysicsStepListener {
    const void* vftable;
    void* pDeferredReleaseColObjs;
    unsigned uiCurrIndex;
    void* graphsToUpdate[30];
    GraphArray graphOverflow;
    GraphLock addGraphLock;
    GraphArray deferredMoves;
};

// GraphPhysicsStepListener constructor.  src: PDB 1.10.155
GraphPhysicsStepListener* GraphPhysicsStepListener_ctor(GraphPhysicsStepListener* self)
{
    self->vftable = GraphPhysicsStepListener_vftable;
    self->pDeferredReleaseColObjs = nullptr;
    self->uiCurrIndex = 0;

    for (unsigned i = 0; i < 30; ++i) {
        self->graphsToUpdate[i] = nullptr;
    }

    GraphArray* overflow = &self->graphOverflow;
    BSTArrayHeapAllocator_ctor(overflow);
    BSTArrayBase_ctor(&overflow->elements);
    self->addGraphLock.lock.owningThread = 0;
    self->addGraphLock.lockCount = 0;
    (void)self->addGraphLock.pair;
    BSTArrayHeapAllocator_ctor(&self->deferredMoves);
    BSTArrayBase_ctor(&self->deferredMoves.elements);
    return self;
}
}   // namespace ns_GraphPhysicsStepListener_ctor

// @f4 0x141633980
namespace ns_hkaSkeleton_LocalFrameOnBone_ctor {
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

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141633980 {
    // Takes a reference.
    hkRefPtr_141633980(const hkRefPtr_141633980& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue {
    hkRefPtrWithValue(const hkRefPtrWithValue& other);

    hkRefPtr_141633980 object;
    uint16_t value;
};

// src: reasoned (copy constructor: takes a reference, copies the value)
hkRefPtrWithValue::hkRefPtrWithValue(const hkRefPtrWithValue& other) : object(other.object), value(other.value)
{
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_ctor

// @f4 0x1416339d0
namespace ns_NonTransControllerSyncFunctor_ctor {
void* NonTransControllerSyncFunctor_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace ns_NonTransControllerSyncFunctor_ctor

// @f4 0x1416339e0
namespace ns_NonTransControllerTargetFinder_ctor {
class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };
    char pad0c[0x60 - 0xc];
    uint32_t id;                // 0x60
};

static inline void AddRef(Shared* p)
{
    if (p && p->extra)
    {
        long old, desired;
        do
        {
            old = p->state;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->state, desired, old) != old);
    }
}
static inline void Release(Shared* q)
{
    if (q && q->extra)
    {
        long old, desired;
        do
        {
            old = q->state;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&q->state, desired, old) != old);
        if ((desired & 0xffff) == 0)
            q->Destroy();
    }
}
struct Ref
{
    Shared* ptr;
};
struct Ptr
{
    Shared* ptr;
    Ptr& operator=(const Ref& src) { AddRef(src.ptr); ptr = src.ptr; return *this; }
};
struct Handle
{
    Ptr object;       // 0x00
    void* extra;                // 0x08
    uint32_t id;                // 0x10

    Handle* NonTransControllerTargetFinder_ctor(Ref* source, void* extra);
};

Handle* Handle::NonTransControllerTargetFinder_ctor(Ref* source, void* extraArg)
{
    object = *source;
    extra = extraArg;
    id = object.ptr ? object.ptr->id : 0;
    Release(source->ptr);
    source->ptr = 0;
    return this;
}
}   // namespace ns_NonTransControllerTargetFinder_ctor

// @f4 0x141633af0
namespace ns_hkaSkeleton_Partition_ctor_hkaSkeleton_Partition {
extern "C" void hkStringPtr_ctor_hkStringPtr(void* self, void* other);

struct hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct {
    uint64_t unk00;
    uint16_t unk08;
    uint16_t unk0a;
};

extern "C" hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* hkaSkeleton_Partition_ctor_hkaSkeleton_Partition(hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* self, hkaSkeleton_Partition_ctor_hkaSkeleton_Partition_Struct* other)
{
    hkStringPtr_ctor_hkStringPtr(self, other);
    self->unk08 = other->unk08;
    self->unk0a = other->unk0a;
    return self;
}
}   // namespace ns_hkaSkeleton_Partition_ctor_hkaSkeleton_Partition

// @f4 0x141633b40
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_BShkbAnimationGraph_PushedSpeedContourInfo {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* src);

struct Cls {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" Cls* BShkbAnimationGraph_PushedSpeedContourInfo_ctor_BShkbAnimationGraph_PushedSpeedContourInfo(Cls* self, Cls* src)
{
    self->unk00 = src->unk00;
    BSFixedString_ctor_BSFixedString(&self->unk08, &src->unk08);
    self->unk10 = src->unk10;
    return self;
}
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_BShkbAnimationGraph_PushedSpeedContourInfo

// @f4 0x141633b80
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_void {
struct Member8
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8 k8;
	unsigned char u10;
};
void SubgraphIdentifier_ctor_void(Object* apThis);
void BSFixedString_ctor_void(void* apThis);

Object* BShkbAnimationGraph_PushedSpeedContourInfo_ctor_void(Object* apThis)
{
	SubgraphIdentifier_ctor_void(apThis);
	BSFixedString_ctor_void(&apThis->k8);
	apThis->u10 = 1;
	return apThis;
}
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_void

// @f4 0x141633bd0
namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_void {
struct StateMachineTransitionHeldIdentifier {
    uint64_t value;
};

extern "C" void SubgraphIdentifier_ctor_void(void* id);
extern "C" void BSFixedString_ctor_void(void* str);

namespace BShkbUtils
{

struct SavedActiveTransitionInfo {
    SavedActiveTransitionInfo();

    StateMachineTransitionHeldIdentifier SubgraphIdentifier;
    BSFixedString FromStateName;
    StateMachineTransitionHeldIdentifier FromStateIdentifier;
    BSFixedString ToStateName;
    StateMachineTransitionHeldIdentifier ToStateIdentifier;
    BSFixedString StateMachineTransitionHeldName;
    BSFixedString EventName;
    int iToStateID;
    float TimeInTransition;
    short sStateMachineTransitionHeldID;
    unsigned short usTransitionIndex;
    short sFromStateIndex;
    bool bGlobalTransition;
    bool bApplySelfTransition;
};

}

// src: PC_PDB_2019 0x141633bd0
BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo()
{
    SubgraphIdentifier_ctor_void(&SubgraphIdentifier);
    BSFixedString_ctor_void(&FromStateName);
    SubgraphIdentifier_ctor_void(&FromStateIdentifier);
    BSFixedString_ctor_void(&ToStateName);
    SubgraphIdentifier_ctor_void(&ToStateIdentifier);
    BSFixedString_ctor_void(&StateMachineTransitionHeldName);
    BSFixedString_ctor_void(&EventName);

    iToStateID = -1;
    TimeInTransition = 0.0f;
    sStateMachineTransitionHeldID = -1;
    usTransitionIndex = 0xffff;
    sFromStateIndex = -1;
    bGlobalTransition = false;
    bApplySelfTransition = false;
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_void

// @f4 0x141633ca0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_void {
// BShkbUtils_SavedIntervalTransitionInfo_ctor_void: runs BSFixedString_ctor_void on itself and BSFixedString_ctor_void on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct Part {
    uint64_t unk00;  // 00

    void BSFixedString_ctor_void();
};

struct Object {
    uint64_t unk00;  // 00
    Part part;  // 08

    void BSFixedString_ctor_void();
    Object* BShkbUtils_SavedIntervalTransitionInfo_ctor_void();
};

Object* Object::BShkbUtils_SavedIntervalTransitionInfo_ctor_void()
{
    BSFixedString_ctor_void();
    part.BSFixedString_ctor_void();
    return this;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_void

// @f4 0x141633cc0
namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbUtils_SavedLayerData {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BShkbUtils_SavedLayerData_ctor_BShkbUtils_SavedLayerData(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbUtils_SavedLayerData

// @f4 0x141633cf0
namespace ns_BShkbUtils_SavedLayerData_ctor_void {
extern "C" {
    void BSFixedString_ctor_void(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* BShkbUtils_SavedLayerData_ctor_void(TargetObject* self) {
    BSFixedString_ctor_void(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_void

// @f4 0x141633d30
namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_void {
// src: PC_PDB_2019 0x141633d30
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()

extern __m128 g_vectorfConstants_32_m128_f32_0;   // Havok quad constant (0,0,0,1): identity quaternion
extern __m128 g_vectorfConstants_3_m128_f32_0;   // Havok quad constant (1,1,1,1)

struct hkVector4
{
	__m128 m_quad;

	void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
	void setZero() { m_quad = _mm_setzero_ps(); }
};

struct hkQuaternion
{
	hkVector4 m_vec;

	void setIdentity() { m_vec.m_quad = g_vectorfConstants_32_m128_f32_0; }
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;

	void setIdentity()
	{
		m_translation.setZero();
		m_rotation.setIdentity();
		m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
	}
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float data[4];

		void Set(const hkVector4& v) { memcpy_s(data, sizeof(data), &v, sizeof(v)); }
	};

	struct SavedHavokQuaternionData
	{
		float data[4];

		void Set(const hkQuaternion& q) { memcpy_s(data, sizeof(data), &q, sizeof(q)); }
	};

	struct SavedHavokQsTransformData
	{
		float data[12];

		void Set(const hkQsTransform& t) { memcpy_s(data, sizeof(data), &t, sizeof(t)); }
	};

	struct SavedLookAtModifierBoneData
	{
		SavedLookAtModifierBoneData();

		SavedHavokVectorData CurrentFwdAxisLS;          // 00
		SavedHavokQuaternionData CurrentRotMS;          // 10
		float fCurrentGain;                             // 20
		float fDefaultOffsetFwd;                        // 24
		float fDefaultOffsetVert;                       // 28
		SavedHavokQsTransformData CustomRefTransformMS; // 2C
		SavedHavokQsTransformData CustomRefTransformLS; // 5C
		float fCustomOffsetFwd;                         // 8C
		float fCustomOffsetVert;                        // 90
		SavedHavokQsTransformData CurrentRefTransformMS; // 94
		SavedHavokQsTransformData CurrentRefTransformLS; // C4
		float fCurrentOffsetFwd;                        // F4
		float fCurrentOffsetVert;                       // F8
	};
}

BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()
	: fCurrentGain(0.0f)
	, fDefaultOffsetFwd(0.0f)
	, fDefaultOffsetVert(0.0f)
	, fCustomOffsetFwd(0.0f)
	, fCustomOffsetVert(0.0f)
	, fCurrentOffsetFwd(0.0f)
	, fCurrentOffsetVert(0.0f)
{
	hkVector4 fwd;
	fwd.set(0.0f, 1.0f, 0.0f, 0.0f);
	CurrentFwdAxisLS.Set(fwd);

	hkQuaternion quat;
	quat.setIdentity();
	CurrentRotMS.Set(quat);

	hkQsTransform identity;
	identity.setIdentity();
	CustomRefTransformMS.Set(identity);
	identity.setIdentity();
	CustomRefTransformLS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformMS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformLS.Set(identity);
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_void

// @f4 0x141633e90
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbUtils_SavedLookAtModifierData {
struct Arg1;
struct Object;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void BSTArray_ctor_BShkbAnimationGraph_6(void*, void*);

Object* BShkbUtils_SavedLookAtModifierData_ctor_BShkbUtils_SavedLookAtModifierData(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSTArray_ctor_BShkbAnimationGraph_6(&apThis->k10, &apArg1->k10);
	BSTArray_ctor_BShkbAnimationGraph_6(&apThis->k30, &apArg1->k30);
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbUtils_SavedLookAtModifierData

// @f4 0x141633ef0
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_void {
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

class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// An array whose block comes from a scrap heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSScrapArray {
    BSScrapArray() { BSTArrayBase_ctor(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace BShkbUtils {
// The look-at settings saved from a behavior graph.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SavedLookAtModifierData {
public:
    SavedLookAtModifierData();

    bool enabled;
    bool lookUp;
    bool lookDown;
    uint32_t bone;
    bool saved;
    BSScrapArray targets;
    BSScrapArray weights;
};

// src: modding community (Buffout 4 PDB)
SavedLookAtModifierData::SavedLookAtModifierData() : enabled(false), lookUp(false), lookDown(false), bone(0), saved(false)
{
}
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_void

// @f4 0x141633f50
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbUtils_SavedManualSelectorGeneratorData {
struct Record
{
    char pad00[8];
    uint16_t a;                 // 0x08
    uint16_t b;                 // 0x0A
    uint16_t c;                 // 0x0C
};

void* BSFixedString_ctor_BSFixedString(void* self, const void* src);

Record* BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbUtils_SavedManualSelectorGeneratorData(Record* self, const Record* src)
{
    BSFixedString_ctor_BSFixedString(self, src);
    self->a = src->a;
    self->b = src->b;
    self->c = src->c;
    return self;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbUtils_SavedManualSelectorGeneratorData

// @f4 0x141633f90
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_void {
struct Object
{
    uint8_t unknown000[8];
    int16_t unknown008;
    int16_t unknown00a;
    int16_t unknown00c;
};

void BSFixedString_ctor_void();

Object* BShkbUtils_SavedManualSelectorGeneratorData_ctor_void(Object* object)
{
    BSFixedString_ctor_void();
    object->unknown008 = -1;
    object->unknown00a = 0;
    object->unknown00c = 0;
    return object;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_void

// @f4 0x141633fe0
namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbUtils_SavedStateMachineData {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* other);

struct Cls {
    uint8_t unk00[8];
    uint64_t field08;
    uint32_t field10;
    uint16_t field14;
    uint16_t field16;
    uint16_t field18;
    uint16_t field1a;
};

extern "C" Cls* BShkbUtils_SavedStateMachineData_ctor_BShkbUtils_SavedStateMachineData(Cls* self, Cls* other)
{
    BSFixedString_ctor_BSFixedString(self, other);
    self->field08 = other->field08;
    self->field10 = other->field10;
    self->field14 = other->field14;
    self->field16 = other->field16;
    self->field18 = other->field18;
    self->field1a = other->field1a;
    return self;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbUtils_SavedStateMachineData

// @f4 0x1416490a0
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// A 48-byte array element; its fields are not used here.
struct hkArrayElement {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc; // container heap allocator

template <typename T>
struct hkArray {
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: reasoned name (hkArray::clearAndDeallocate with the container heap, 48-byte element)
void hkArray_ClearAndDeallocate(hkArray<hkArrayElement>* array)
{
    array->_clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141649100
namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate {
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown08();
	virtual void Unknown10();
	virtual void Unknown18();
	virtual void Free(void* p, uint32_t numBytes);     // 0x20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Element
{
	void* value;
};

void hkStringPtr_dtor(Element* element) throw();

struct hkArray
{
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

	Element* m_data;      // 0x00
	int m_size;                     // 0x08
	int m_capacityAndFlags;         // 0x0c

	void hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate();
};

void hkArray::hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate()
{
	Element* data = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		hkStringPtr_dtor(&data[i]);
	int flags = m_capacityAndFlags;
	m_size = 0;
	if (flags >= 0)
	{
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.Free(m_data, (flags & CAPACITY_MASK) * sizeof(Element));
	}
	m_data = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkStringPtr_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141649290
namespace ns_hkArrayBase_float_copy {
// Copies count floats from source to destination.
void hkArrayBase_float_copy(float* destination, const float* source, int count)
{
    for (int i = 0; i < count; ++i)
        destination[i] = source[i];
}
}   // namespace ns_hkArrayBase_float_copy

// @f4 0x141649330
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy {
class Shared
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void AddRef() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old + 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
        }
    }

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

struct Entry
{
    Shared* ptr;
    uint16_t value;

    Entry& operator=(const Entry& other) throw()
    {
        Shared* p = other.ptr;
        if (p)
            p->AddRef();
        Shared* old = ptr;
        if (old)
            old->Release();
        ptr = other.ptr;
        value = other.value;
        return *this;
    }
};

void hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy(Entry* dst, Entry* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copy

// @f4 0x141649400
namespace ns_hkArrayBase_hkaSkeleton_Partition_copy {
// Copy the reference member.
void hkStringPtr_operator_assign_hkStringPtr(void** destination, void* const* source);

// A 16-byte element: a reference member, then two 16-bit values.
struct Element {
    Element& operator=(const Element& other)
    {
        hkStringPtr_operator_assign_hkStringPtr(&reference, &other.reference);
        first = other.first;
        second = other.second;
        return *this;
    }

    void* reference;  // 00
    uint16_t first;   // 08
    uint16_t second;  // 0A
    char pad0c[4];
};

// Copy `count` elements from `source` to `destination` (hkArrayUtil-style element copy).
void hkArrayBase_hkaSkeleton_Partition_copy(Element* destination, const Element* source, int32_t count)
{
    for (int32_t i = 0; i < count; ++i)
    {
        destination[i] = source[i];
    }
}
}   // namespace ns_hkArrayBase_hkaSkeleton_Partition_copy

// @f4 0x1416494b0
namespace ns_hkArrayBase_hkStringPtr_copy {
struct Element
{
    char data[8];
};

void hkStringPtr_operator_assign_hkStringPtr(Element* dst, const Element* src);

void hkArrayBase_hkStringPtr_copy(Element* dst, const Element* src, int count)
{
    for (int i = 0; i < count; ++i)
        hkStringPtr_operator_assign_hkStringPtr(&dst[i], &src[i]);
}
}   // namespace ns_hkArrayBase_hkStringPtr_copy

// @f4 0x141649500
namespace ns_hkArrayBase_hkaBone_copy {
struct Payload
{
    char data[8];
};

void hkStringPtr_operator_assign_hkStringPtr(Payload* dst, const Payload* src);

struct Element
{
    Payload payload;      // 0x00
    uint8_t flag;                   // 0x08
    char pad09[7];

    Element& operator=(const Element& other)
    {
        if (this != &other)
        {
            hkStringPtr_operator_assign_hkStringPtr(&payload, &other.payload);
            flag = other.flag;
        }
        return *this;
    }
};

void hkArrayBase_hkaBone_copy(Element* dst, const Element* src, int count)
{
    for (int i = 0; i < count; ++i)
        dst[i] = src[i];
}
}   // namespace ns_hkArrayBase_hkaBone_copy

// @f4 0x141649570
namespace ns_hkArrayBase_short_copyFromArray {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x141649570
template <>
hkArrayBase<short>& hkArrayBase<short>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>)
{
    if (getCapacity() < a.m_size)
    {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc._bufFree<short>(m_data, getCapacity());
        int n = a.m_size;
        m_data = alloc._bufAlloc<short>(n);
        m_capacityAndFlags = n;
    }
    m_size = a.m_size;
    hkArrayUtil::copy<short>(m_data, a.m_data, m_size);
    return *this;
}
}   // namespace ns_hkArrayBase_short_copyFromArray

// @f4 0x141649620
namespace ns_hkArrayBase_float_copyFromArray {
class Allocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void* Allocate(int32_t* size);
    virtual void Free(void* data, uint32_t size);
};

struct IntArray {
    float* data;
    int32_t size;
    int32_t capacity;
};

IntArray* hkArrayBase_float_copyFromArray(IntArray* self, Allocator* allocator, const IntArray* source)
{
    int32_t capacity = self->capacity;
    if ((capacity & 0x3fffffff) < source->size) {
        if (capacity >= 0)
            allocator->Free(self->data, (capacity & 0x3fffffff) * 4);
        int32_t bytes = source->size * 4;
        self->data = (float*)allocator->Allocate(&bytes);
        self->capacity = bytes / 4;
    }
    int32_t n = source->size;
    self->size = n;
    float* from = source->data;
    float* dest = self->data;
    for (int32_t i = 0; i < n; ++i)
        dest[i] = from[i];
    return self;
}
}   // namespace ns_hkArrayBase_float_copyFromArray

// @f4 0x141649720
namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copyFromArray {
class hkMemoryAllocator {};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject() {}
    virtual void calcContentStatistics(void*, void*) const {}
    virtual void pad2() {}
    virtual void deleteThis() const = 0;

    union RefCountWord {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        volatile long m_word;
    };
    mutable RefCountWord m_refCount;

    __forceinline void addReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur + 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
        }
    }

    __forceinline void removeReference() const
    {
        if (m_refCount.m_memSizeAndFlags != 0) {
            long cur, next;
            do {
                cur = m_refCount.m_word;
                next = (((cur - 1) ^ cur) & 0xffff) ^ cur;
            } while (_InterlockedCompareExchange(&m_refCount.m_word, next, cur) != cur);
            if (static_cast<uint16_t>(next) == 0) {
                deleteThis();
            }
        }
    }
};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;

    __forceinline hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        m_pntr = rp.m_pntr;
    }

    __forceinline ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
};

class hkaSkeleton {
public:
    struct LocalFrameOnBone {
        hkRefPtr<hkReferencedObject> m_localFrame;
        int16_t m_boneIndex;
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other);
    };
};

// src: PC_PDB_2019 0x141649720
template <>
hkArrayBase<hkaSkeleton::LocalFrameOnBone>&
hkArrayBase<hkaSkeleton::LocalFrameOnBone>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkaSkeleton::LocalFrameOnBone>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkaSkeleton::LocalFrameOnBone));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkaSkeleton_LocalFrameOnBone_copyFromArray

// @f4 0x141649a10
namespace ns_hkArrayBase_hkQsTransformf_copyFromArray {
// src: PDB 1.10.155

struct hkTrait {
    template <bool B> struct TraitBool {};
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkVector4f {
    __m128 m_quad;
    __forceinline hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class __declspec(align(16)) hkQsTransformf {
public:
    hkVector4f m_translation;
    hkVector4f m_rotation;
    hkVector4f m_scale;
    __forceinline hkQsTransformf& operator=(const hkQsTransformf& o) {
        m_translation = o.m_translation;
        m_rotation = o.m_rotation;
        m_scale = o.m_scale;
        return *this;
    }
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkArrayBase<T>& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<T>& a, hkTrait::TraitBool<true>);
};

template <>
hkArrayBase<hkQsTransformf>& hkArrayBase<hkQsTransformf>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkQsTransformf>& a, hkTrait::TraitBool<true>) {
    int oldCap = getCapacity();
    if (oldCap < a.m_size) {
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, oldCap * static_cast<int>(sizeof(hkQsTransformf)));
        }
        int numBytes = a.m_size * static_cast<int>(sizeof(hkQsTransformf));
        m_data = static_cast<hkQsTransformf*>(alloc.bufAlloc(numBytes));
        m_capacityAndFlags = numBytes / static_cast<int>(sizeof(hkQsTransformf));
    }
    int n = a.m_size;
    m_size = n;
    hkQsTransformf* dst = m_data;
    const hkQsTransformf* src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace ns_hkArrayBase_hkQsTransformf_copyFromArray
