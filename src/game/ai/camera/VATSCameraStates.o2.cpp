// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "Actor.h"
#include <string.h>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x14083e400
namespace ns_lambda_3917b636_operator_call_VATSCameraStates {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_VATSCameraStates(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_VATSCameraStates

// @f4 0x14083e450
namespace ns_lambda_4b841932_operator_call_VATSCameraStates {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_VATSCameraStates(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_VATSCameraStates

// @f4 0x14083e830
namespace ns_VATSCamera_ModFuncLookAtObject_Execute {
// src: PC_PDB_2019 0x14083e830
// VATSCamera::ModFuncLookAtObject::Execute:
// aim the camera rotation and field of view at the tracked object, then apply
// the first-person offset when the player is riding a moving object.

class NiMatrix3
{
public:
    float m_afData[12];
};

class NiAVObject
{
public:
    char acPad[0xa0];
    NiPoint3 kWorldTranslation;
};

class NiPointerNiAVObject
{
public:
    NiAVObject* m_pObject;
};

class PlayerCamera
{
public:
    char acPad[8];
};

class StateOutput
{
public:
    NiMatrix3 kRotation;
    NiPoint3 kTranslation;
    float fFOV;
};

extern "C" const float fDefaultFOV_uValue_str;
extern "C" Actor* pPlayer_2;
extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_6;

extern "C" float MovementUtils_ComputePitchFromVector(const NiPoint3& rkVector);
extern "C" float MovementUtils_ComputeHeadingFromVector(const NiPoint3& rkVector);
extern "C" void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* pkMatrix, float f0, float f1, float f2);
extern "C" bool Actor_IsOnMovingObject(Actor* pkActor, bool bCheck);
extern "C" void PlayerCamera_Get1stPersonCameraPosition(PlayerCamera* pkCamera, NiPoint3& rkPosition);


inline void ApplyMovingOffset(bool bMoving, NiPoint3& rkPosition)
{
    if (!bMoving)
        return;
    PlayerCamera_Get1stPersonCameraPosition(BSTSingletonSDMBase_pinstanceS_6, rkPosition);
    Actor* pkActor = pPlayer_2;
    rkPosition.x += pkActor->data.Location.x;
    rkPosition.y += pkActor->data.Location.y;
    rkPosition.z += pkActor->data.Location.z;
}

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(StateOutput& arOutput, const NiPointerNiAVObject& arspInput)
{
    NiAVObject* pkObject = arspInput.m_pObject;
    if (pkObject == 0)
        return;

    float fDx = pkObject->kWorldTranslation.x - arOutput.kTranslation.x;
    float fDz = pkObject->kWorldTranslation.z - arOutput.kTranslation.z;
    float fDy = pkObject->kWorldTranslation.y - arOutput.kTranslation.y;
    NiPoint3 kPartDir;
    kPartDir.x = fDx;
    kPartDir.y = fDy;
    kPartDir.z = fDz;

    float fPitch = MovementUtils_ComputePitchFromVector(kPartDir);
    float fNegPitch = -fPitch;
    float fHeading = MovementUtils_ComputeHeadingFromVector(kPartDir);
    NiMatrix3_FromEulerAnglesZXY(&arOutput.kRotation, fHeading, fNegPitch, 0.0f);
    arOutput.fFOV = fDefaultFOV_uValue_str;

    ApplyMovingOffset(Actor_IsOnMovingObject(pPlayer_2, false), arOutput.kTranslation);
}
}   // namespace ns_VATSCamera_ModFuncLookAtObject_Execute

// @f4 0x14083e940
namespace ns_VATSCamera_ModFuncLookAtEuler_Execute {
struct NiMatrix3 {
    char pad00[0x30];
};

namespace VATSCamera {
    struct StateOutput {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct ModFuncLookAtEuler {
        static void Execute(StateOutput& arOutput, const NiPoint3& arInput);
    };
}

struct MovingActor {
    char pad00[0xd0];
    float x;
    float y;
    float z;
};

void NiMatrix3_FromEulerAnglesZXY(NiMatrix3* matrix, float x, float y, float z);
bool Actor_IsOnMovingObject(MovingActor* actor, bool check);
void PlayerCamera_Get1stPersonCameraPosition(void* camera, NiPoint3* out);

extern MovingActor* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_6;

// src: PC_PDB_2019 0x14083e940
void VATSCamera::ModFuncLookAtEuler::Execute(StateOutput& arOutput, const NiPoint3& arInput)
{
    NiMatrix3* output = &arOutput.Rotation;
    NiMatrix3_FromEulerAnglesZXY(output, arInput.z, arInput.x, arInput.y);
    if (Actor_IsOnMovingObject(pPlayer_2, false)) {
        PlayerCamera_Get1stPersonCameraPosition(BSTSingletonSDMBase_pinstanceS_6, (NiPoint3*)((uint8_t*)output + 0x30));
        MovingActor* actor = pPlayer_2;
        NiPoint3* translation = (NiPoint3*)((uint8_t*)output + 0x30);
        translation->x = translation->x + actor->x;
        translation->y = translation->y + actor->y;
        translation->z = translation->z + actor->z;
    }
}
}   // namespace ns_VATSCamera_ModFuncLookAtEuler_Execute

// @f4 0x14083e9d0
namespace ns_VATSCamera_ModFuncInputLookAt_Execute {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class NiPoint2
{
public:
    float unknown000;
    float unknown004;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZYX(float&, float&, float&) const;
    void FromEulerAnglesZXY(float, float, float);
};

struct VATSCamera_StateOutput
{
    NiMatrix3 matrix;
};

void VATSCamera_ModFuncInputLookAt_Execute(VATSCamera_StateOutput& arOutput, const NiPoint2& arInput)
{
    NiPoint3 currentEuler;
    arOutput.matrix.ToEulerAnglesZYX(currentEuler.z, currentEuler.y, currentEuler.x);
    currentEuler.x -= arInput.unknown004;
    currentEuler.z += arInput.unknown000;
    arOutput.matrix.FromEulerAnglesZXY(currentEuler.z, currentEuler.x, currentEuler.y);
}
}   // namespace ns_VATSCamera_ModFuncInputLookAt_Execute

// @f4 0x14083ea70
namespace ns_VATSCamera_ModFuncFOVSpring_Execute {
struct DampedPosition
{
    float position;
    float velocity;
    float stiffness;
    float timeStep;
};

struct PositionController
{
    uint8_t controllerState[0x3c];
    float position;
};

void BSSpring_SpringState_float_Simulate(DampedPosition* spring, float timeStep, const float* target);

void VATSCamera_ModFuncFOVSpring_Execute(PositionController* controller, DampedPosition* spring)
{
    float& position = controller->position;
    BSSpring_SpringState_float_Simulate(spring, spring->timeStep, &position);
    memcpy(&position, &spring->position, sizeof(position));
}
}   // namespace ns_VATSCamera_ModFuncFOVSpring_Execute

// @f4 0x14083eab0
namespace ns_VATSCamera_ModFuncEulerAngleSpring_Execute {
class NiPoint3 {
public:
    float components[3];
};

class NiMatrix3 {
public:
    bool ToEulerAnglesZYX(float& z, float& y, float& x) const;
    void FromEulerAnglesZXY(float z, float x, float y);

private:
    float entry[3][3];
};

namespace BSSpring {
template <class T> class SpringState {
public:
    void Simulate(float seconds, const T& target);

    T position;
    T velocity;
    float stiffness;
};
}

extern const NiPoint3 NiPoint3_ZERO_2;

class VATSCamera {
public:
    struct StateOutput {
        NiMatrix3 rotation;
    };

    template <class T> class ModFuncSpringData : public BSSpring::SpringState<T> {
    public:
        float deltaTime;
    };

    struct ModFuncEulerAngleSpring {
        static void Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring);
    };
};

// src: PC_PDB_2019 0x14083eab0
void VATSCamera::ModFuncEulerAngleSpring::Execute(StateOutput& output, ModFuncSpringData<NiPoint3>& spring) {
    NiPoint3 angles;
    output.rotation.ToEulerAnglesZYX(angles.components[2], angles.components[1], angles.components[0]);
    const float pi = 3.14159265358979323846f;
    const float negativePi = -pi;
    const float fullTurn = 2.0f * pi;
    for (unsigned int axis = 0; axis < 3; ++axis) {
        float difference = spring.position.components[axis] - angles.components[axis];
        if (difference > pi) {
            difference = fmodf(difference - negativePi, fullTurn) - pi;
        } else if (!(difference >= negativePi)) {
            difference = fmodf(difference - negativePi, fullTurn) + pi;
        }
        spring.position.components[axis] = difference;
    }
    spring.Simulate(spring.deltaTime, NiPoint3_ZERO_2);
    for (unsigned int axis = 0; axis < 3; ++axis) {
        angles.components[axis] += spring.position.components[axis];
    }
    output.rotation.FromEulerAnglesZXY(angles.components[2], angles.components[0], angles.components[1]);
}
}   // namespace ns_VATSCamera_ModFuncEulerAngleSpring_Execute

// @f4 0x14083ebf0
namespace ns_VATSCamera_BaseState_dtor {
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray: the heap block, then the count.  src: modding community (BSTArray layout)
struct HeapArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    // Frees the block and tears both halves down.
    void Destroy()
    {
        if (heap.data) {
            heap.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&heap);
    }
};

// src: RTTI VATSCamera::BaseState
extern void* VATSCamera_BaseState_vftable[];

// src: RTTI VATSCamera::BaseState
struct VATSCameraBaseState {
    void** vtable;
    HeapArray array;

    void VATSCamera_BaseState_dtor();
};

// The visitor's destructor body: back to its own vtable, then the array is torn down.
void VATSCameraBaseState::VATSCamera_BaseState_dtor()
{
    vtable = VATSCamera_BaseState_vftable;
    array.Destroy();
}
}   // namespace ns_VATSCamera_BaseState_dtor

// @f4 0x14083ec40
namespace ns_VATSCamera_BaseState_PreUpdate {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PreUpdate()
{
}
}   // namespace ns_VATSCamera_BaseState_PreUpdate

// @f4 0x14083ec50
namespace ns_VATSCamera_BaseState_Update {
class Element
{
public:
    virtual void unknown000(void* object);
};

class Collection
{
public:
    void VATSCamera_BaseState_Update(void* object);

    uint8_t unknown000[0x8];
    Element** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void Collection::VATSCamera_BaseState_Update(void* object)
{
    Element** begin = count == 0 ? 0 : items;
    Element** end = count == 0 ? 0 : items + count;
    for (Element** element = begin; element != end; ++element)
    {
        Element* item = *element;
        item->unknown000(object);
    }
}
}   // namespace ns_VATSCamera_BaseState_Update

// @f4 0x14083ecb0
namespace ns_VATSCamera_BaseState_PostUpdate {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_PostUpdate()
{
}
}   // namespace ns_VATSCamera_BaseState_PostUpdate

// @f4 0x14083ecc0
namespace ns_VATSCamera_BaseState_Deactivate {
// Does nothing (an empty override or callback).
void VATSCamera_BaseState_Deactivate()
{
}
}   // namespace ns_VATSCamera_BaseState_Deactivate

// @f4 0x14083ecd0
namespace ns_VATSCamera_StationaryCameraState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& arAllocator,
                   uint32_t auiCapacity, uint32_t auiNewCapacity, uint32_t auiItemSize);

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; }
    float x, y, z;
};

class __declspec(align(16)) NiPoint4 {
public:
    float x, y, z, w;
};

class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& arMat)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&arMat.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&arMat.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&arMat.m_pEntry[2].x));
    }
    NiPoint4 m_pEntry[3];
};

extern const NiMatrix3 NiMatrix3_IDENTITY;   // identity matrix
extern const NiPoint3 NiPoint3_ZERO_2;    // zero point

template <class T>
class BSTArray {
public:
    BSTArray() { BSTArrayHeapAllocator_ctor(&kAllocator); BSTArrayBase_ctor(&kBase); }
    // Makes room for at least auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        return BSTArrayBase_SetAllocSize(&kBase, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, auiCount, sizeof(T));
    }
    void Push(const T& arItem)
    {
        uint32_t uiIndex = kBase.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&kAllocator), kAllocator.capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFFu)
            new (static_cast<T*>(kAllocator.data) + uiIndex) T(arItem);
    }

    BSTArrayHeapAllocator kAllocator;
    BSTArrayBase kBase;
};

namespace VATSCamera {

struct ModFuncStateCopy;

struct StateOutput {
    StateOutput() : kRotate(NiMatrix3_IDENTITY), kTranslate(NiPoint3_ZERO_2), fFOV(0.0f) {}
    NiMatrix3 kRotate;    // field names are guesses
    NiPoint3 kTranslate;
    float fFOV;
};

struct ModifierBase {
    virtual void UnknownVirtual0();
};

template <class Func, class Output>
struct Modifier : ModifierBase {
    Modifier(Output& arOutput) : pOutput(&arOutput) {}
    Output* pOutput;
};

class BaseState {
public:
    BaseState() {}
    virtual void UnknownVirtual0();

    BSTArray<ModifierBase*> kModifiers;  // name is a guess
};

class StationaryCameraState : public BaseState {
public:
    StationaryCameraState();

    StateOutput StateData;
    Modifier<ModFuncStateCopy, StateOutput> CopyStateMod;
};

// src: PC_PDB_2019 0x14083ecd0
StationaryCameraState::StationaryCameraState()
    : CopyStateMod(StateData)
{
    kModifiers.Reserve(1);
    kModifiers.Push(&CopyStateMod);
}

}
}   // namespace ns_VATSCamera_StationaryCameraState_ctor

// @f4 0x14083eea0
namespace ns_VATSCamera_LookAtCameraState_Data_ctor_NiPointer_TESObjectREFR_VATSCamera_StateOutput {
// src: modding community (TESObjectREFR: its BSHandleRefObject reference count at +0x28)
struct CountedReference28 {
    char unk00[0x28];
    volatile long refCount;  // 28
};

// src: reasoned name. A held reference, an empty word and an extra value.
struct HeldReferenceEntry {
    CountedReference28* reference;  // 00
    void* unk08;                    // 08
    void* extra;                    // 10
};

// src: reasoned name. Fills the entry: takes a reference to the source's object, clears the middle word and stores
// the extra value.
HeldReferenceEntry* VATSCamera_LookAtCameraState_Data_ctor_NiPointer_TESObjectREFR_VATSCamera_StateOutput(HeldReferenceEntry* entry, CountedReference28* const* source, void* extra)
{
    entry->reference = *source;
    CountedReference28* reference = *source;
    if (reference) {
        _InterlockedIncrement(&reference->refCount);
    }
    entry->reference = reference;
    entry->unk08 = 0;
    entry->extra = extra;
    return entry;
}
}   // namespace ns_VATSCamera_LookAtCameraState_Data_ctor_NiPointer_TESObjectREFR_VATSCamera_StateOutput

// @f4 0x14083eed0
namespace ns_VATSCamera_LookAtCameraState_Data_ctor_NiPointer_NiAVObject_VATSCamera_StateOutput {
// src: reasoned name. An object with its reference count at +8.
struct CountedObject8 {
    void* unk00;
    volatile long refCount;  // 08
};

// src: reasoned name. An empty word, a held object and an extra value.
struct HeldObjectEntry {
    void* unk00;              // 00
    CountedObject8* object;   // 08
    void* extra;              // 10
};

// src: reasoned name. Fills the entry: clears the first word, takes a reference to the source's object and stores
// the extra value.
HeldObjectEntry* VATSCamera_LookAtCameraState_Data_ctor_NiPointer_NiAVObject_VATSCamera_StateOutput(HeldObjectEntry* entry, CountedObject8* const* source, void* extra)
{
    entry->unk00 = 0;
    entry->object = *source;
    CountedObject8* object = *source;
    if (object) {
        _InterlockedIncrement(&object->refCount);
    }
    entry->object = object;
    entry->extra = extra;
    return entry;
}
}   // namespace ns_VATSCamera_LookAtCameraState_Data_ctor_NiPointer_NiAVObject_VATSCamera_StateOutput

// @f4 0x14083ef00
namespace ns_VATSCamera_LookAtCameraState_Data_dtor {
// The handle-refcount base of a reference.  src: reasoned name
class BSHandleRefObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A scene-graph object, released through its own refcount.  src: reasoned name
class NiAVObject {
public:
    virtual void v0();
    virtual void DeleteThis();      // slot 1
    volatile long m_uiRefCount;     // +0x08
};

// A placed reference; its handle-refcount base sits at +0x20.  src: reasoned name
class TESObjectREFR {
public:
    uint8_t m_pad000[0x20];
    BSHandleRefObject m_handleRef;  // +0x20
};

class VATSCamera {
public:
    class LookAtCameraState {
    public:
        // The look-at state's targets.  src: PC_PDB_2019 0x14083ef00
        struct Data {
            TESObjectREFR* m_pRefr;    // +0x00
            NiAVObject* m_pObj;        // +0x08
            const void* m_state;       // +0x10
            ~Data();
        };
    };
};

// Releases both targets.
VATSCamera::LookAtCameraState::Data::~Data()
{
    NiAVObject* pObj = m_pObj;
    if (pObj)
    {
        long refs = _InterlockedDecrement(&pObj->m_uiRefCount);
        if (refs == 0)
            pObj->DeleteThis();
    }

    TESObjectREFR* pRefr = m_pRefr;
    if (pRefr)
    {
        BSHandleRefObject* pRef = &pRefr->m_handleRef;
        long refs = _InterlockedDecrement(&pRef->m_uiRefCount);
        if ((refs & 0x3ff) == 0)
            pRef->DeleteThis();
    }
}
}   // namespace ns_VATSCamera_LookAtCameraState_Data_dtor
