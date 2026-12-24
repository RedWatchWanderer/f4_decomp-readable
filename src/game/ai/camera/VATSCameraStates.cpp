// Functions of game/ai/camera/VATSCameraStates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>
#include "MemoryManager.h"

// @f4 0x14083f2f0
namespace ns_VATSCamera_LookAtCameraState_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
    uint8_t pad1c[0x4];
    Object3* m20; // +0x20
    Object2* __restrict m28; // +0x28
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    uint32_t m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern unsigned char VATSCamera_BaseState_vftable[];
extern unsigned char VATSCamera_LookAtCameraState_vftable[];
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);

void VATSCamera_LookAtCameraState_dtor(Object* apArg1)
{
    apArg1->m0 = VATSCamera_LookAtCameraState_vftable;
    if (apArg1->m28 != 0)
    {
        Object2* value;
        value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    int value6 = -1;
    if (apArg1->m20 != 0)
    {
        Object4* __restrict sub = (Object4*)&apArg1->m20->m20;
        long result2 = _InterlockedDecrement((long*)&sub->m8);
        if (0 == ((result2) & 0x3ff))
        {
            sub->vf1();
        }
        value6 = result2;
    }
    (&apArg1->m0)[0] = VATSCamera_BaseState_vftable;
    if (apArg1->m8 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
}
}   // namespace ns_VATSCamera_LookAtCameraState_dtor

// @f4 0x14083f390
namespace ns_VATSCamera_LookAtCameraState_Activate {
struct NiPoint3 {
    float x, y, z;
    NiPoint3 &operator=(const NiPoint3 &other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
struct NiPoint4 {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW) {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
    NiPoint4 &operator=(const NiPoint4 &other) {
        Set(other.x, other.y, other.z, other.w);
        return *this;
    }
};
struct __declspec(align(16)) NiMatrix3 {
    NiPoint4 row[3];
    NiMatrix3 &operator=(const NiMatrix3 &other) {
        for (int i = 0; i < 3; ++i) {
            const NiPoint4 &source = other.row[i];
            row[i] = source;
        }
        return *this;
    }
};
struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};
extern const NiPoint3 NiPoint3_ZERO_2;

struct CameraRef {
    virtual ~CameraRef();
    virtual void deleteThis();
    long refs;
    void retain() { _InterlockedIncrement(&refs); }
    long release() {
        const long remaining = _InterlockedDecrement(&refs);
        if (!remaining)
            deleteThis();
        return remaining;
    }
};
struct HandleRef : CameraRef {
    void release() {
        if ((_InterlockedDecrement(&refs) & 0x3ff) == 0)
            deleteThis();
    }
};
struct CameraTarget {
    unsigned char form[32];
    HandleRef handle;
    void retain() { handle.retain(); }
    void release() { handle.release(); }
};
template <class T> struct CameraPointer {
    T *ptr;
    void set(T *value) {
        T *previous = ptr;
        if (previous != value) {
            if (value)
                value->retain();
            ptr = value;
            if (previous)
                previous->release();
        }
    }
};
bool VATSCamera_GetBoundValues(CameraTarget *, NiPoint3 &, float &);
struct LookAtInput {
    CameraTarget *target;
    CameraRef *node;
    const NiTransform *transform;
};
template <class T> struct CameraSpring {
    T position, velocity;
    float stiffness, elapsed;
};
class VATSCamera {
  public:
    struct LookAtCameraState;
};

// src: RTTI LookAtCameraState and its camera modifier types
struct VATSCamera::LookAtCameraState {
    void Activate(const LookAtInput &input);
    unsigned char baseState[32];
    CameraPointer<CameraTarget> target;
    CameraPointer<CameraRef> node;
    CameraSpring<NiPoint3> angles;
    CameraSpring<float> fov;
    unsigned char modifierData[32];
    NiTransform transform;
    NiPoint3 center, direction;
    float targetScale, radius, speed, targetWeight;
};

void VATSCamera::LookAtCameraState::Activate(const LookAtInput &input) {
    angles.position = NiPoint3_ZERO_2;
    angles.velocity = NiPoint3_ZERO_2;
    angles.stiffness = 1;
    fov.position = 0;
    fov.velocity = 0;
    fov.stiffness = 1;
    center = NiPoint3_ZERO_2;
    direction = NiPoint3_ZERO_2;
    targetScale = 1;
    radius = 0;
    speed = 0;
    targetWeight = 1;
    node.set(0);
    target.set(0);
    transform = *input.transform;
    if (input.target) {
        target.set(input.target);
        NiPoint3 targetCenter;
        float targetRadius;
        if (VATSCamera_GetBoundValues(target.ptr, targetCenter, targetRadius)) {
            center = targetCenter;
            radius = targetRadius;
        }
    } else if (input.node) {
        node.set(input.node);
    }
}
}   // namespace ns_VATSCamera_LookAtCameraState_Activate

// @f4 0x14083f650
namespace ns_VATSCamera_LookAtCameraState_PreUpdate {
struct CameraAngles {
    float first;
    float second;
    float third;
};

struct CameraTransform {
    float rotation[3][4];
    float translation[3];
    float scale;
    void GetAngles(CameraAngles& output) const;
};

void NiMatrix3_ToEulerAnglesZYX(const CameraTransform* transform, float& third, float& second, float& first);
inline void CameraTransform::GetAngles(CameraAngles& output) const
{
    NiMatrix3_ToEulerAnglesZYX(this, output.third, output.second, output.first);
}

extern float fVATSLookAtPositionSpring_uValue_str;
extern float fVATSLookAtExtentSpring_uValue_str;
extern float fVATSRotationSpring_uValue_str;
extern float fVATSFOVSpring_uValue_str;

namespace VATSCamera {

struct LookAtCameraState {
    char unknown0[0x30];
    CameraAngles angles;
    char unknown1[0xc];
    float angleResponse;
    float angleTime;
    float scale;
    char unknown2[4];
    float positionResponse;
    float positionTime;
    char unknown3[0x18];
    float transitionTime;
    char unknown4[0x5c];
    float firstSetting;
    char unknown5[8];
    float secondSetting;

    void PreUpdate(const CameraTransform* transform, float duration);
};

void LookAtCameraState::PreUpdate(const CameraTransform* transform, float duration)
{
    firstSetting = fVATSLookAtPositionSpring_uValue_str;
    secondSetting = fVATSLookAtExtentSpring_uValue_str;
    transitionTime = duration;
    angleResponse = fVATSRotationSpring_uValue_str;
    transform->GetAngles(angles);
    angleTime = duration;
    positionResponse = fVATSFOVSpring_uValue_str;
    scale = transform->scale;
    positionTime = duration;
}

}
}   // namespace ns_VATSCamera_LookAtCameraState_PreUpdate

// @f4 0x14083f8b0
namespace ns_VATSCamera_ActorLookCameraState_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class StateArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~StateArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct HandleRefObject
{
    virtual void Unknown00();
    virtual void DeleteThis();          // 0x08
    volatile long refCount;
};

class TargetObject
{
public:
    virtual void Unknown00();
    char pad008[0x18];
    HandleRefObject handleRef;     // 0x20
};

namespace VATSCamera
{

// src: RTTI (class names)
class BaseState
{
public:
    virtual ~BaseState() throw() {}

    StateArray array;     // 0x08
};

class ActorLookCameraState : public BaseState
{
public:
    virtual ~ActorLookCameraState() throw();

    char pad20[0x70 - 0x20];
    TargetObject* target; // 0x70
};

// Destructor: releases the target reference, then runs the base destructor.
ActorLookCameraState::~ActorLookCameraState() throw()
{
    TargetObject* t = target;
    if (t)
    {
        HandleRefObject* h = &t->handleRef;
        if ((_InterlockedDecrement(&h->refCount) & 0x3ff) == 0)
            h->DeleteThis();
    }
}

}
}   // namespace ns_VATSCamera_ActorLookCameraState_dtor

// @f4 0x14083f930
namespace ns_VATSCamera_ActorLookCameraState_Activate {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if (uiNewRefCount == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& ptr)
    {
        return operator=(ptr.m_pObject);
    }

    NiPointer& operator=(T* pObject)
    {
        if (m_pObject != pObject)
        {
            T* pOld = m_pObject;
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};
// A matrix row. Assignment goes through the by-value setter: the game copies the first component through a general
// register and the other three through SSE registers, which is how this forwarding compiles.
class __declspec(align(16)) NiPoint4
{
public:
    NiPoint4& operator=(const NiPoint4& src)
    {
        Set(src.x, src.y, src.z, src.w);
        return *this;
    }

    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// The handle-managed part of a reference: the low 10 bits of its count are the references.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        unsigned int uiNewRefCount = _InterlockedDecrement((long*)&m_uiRefCount);
        if ((uiNewRefCount & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor : public TESForm, public BSHandleRefObject
{
};

class VATSCamera
{
public:
    struct StateOutput
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    class BaseState
    {
    public:
        virtual ~BaseState();

        void* pCamera;
        unsigned int eStateID;
    };

    class ActorLookCameraState : public BaseState
    {
    public:
        struct Data
        {
            const NiPointer<Actor>& spActor;
            const StateOutput& State;
        };

        void Activate(const Data& arData);

        StateOutput SavedOutput;
        NiPoint3 ActorEuler;
        NiPointer<Actor> spActor;
    };
};

// src: PC_PDB_2019 0x14083f930
void VATSCamera::ActorLookCameraState::Activate(const Data& arData)
{
    spActor = arData.spActor;
    SavedOutput = arData.State;
}
}   // namespace ns_VATSCamera_ActorLookCameraState_Activate

// @f4 0x14083fa20
namespace ns_VATSCamera_ActorLookCameraState_PreUpdate {
class CameraActor {
public:
    virtual void Slot0();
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
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Slot188();
    virtual void Slot189();
    virtual void Slot190();
    virtual void Slot191();
    virtual void Slot192();
    virtual void Slot193();
    virtual void Slot194();
    virtual void Slot195();
    virtual void Slot196();
    virtual void Slot197();
    virtual void Slot198();
    virtual float LookPitch();
};

struct ActorLookCameraState {
    char base[0x60];
    float heading;
    char reserved[4];
    float pitch;
    CameraActor* actor;
};

extern float Actor_GetLooking(CameraActor*);

void VATSCamera_ActorLookCameraState_PreUpdate(ActorLookCameraState* state)
{
    state->pitch = state->actor->LookPitch();
    state->heading = Actor_GetLooking(state->actor);
}
}   // namespace ns_VATSCamera_ActorLookCameraState_PreUpdate

// @f4 0x14083fa70
namespace ns_lambda_d690fc33_operator_call {
class VisitedItem;

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_d690fc33_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_d690fc33_operator_call

// @f4 0x14083faa0
namespace ns_lambda_a233cf68_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_a233cf68_operator_call(VisitedItem* const& item)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(item);
    return 1;
}
}   // namespace ns_lambda_a233cf68_operator_call

// @f4 0x14083fd10
namespace ns_lambda_0a09fba7_operator_call {
// Object whose first member is the value handed to the callback.
struct CallbackSource {
    void* value;
};

// Interface invoked through the vtable's first slot.
struct Invokable {
    virtual void invoke(void* value) = 0;
};

int lambda_0a09fba7_operator_call(CallbackSource* source, Invokable* target)
{
    target->invoke(source->value);
    return true;
}
}   // namespace ns_lambda_0a09fba7_operator_call

// @f4 0x14083fd50
namespace ns_lambda_d4a0b0e0_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_d4a0b0e0_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_d4a0b0e0_operator_call

// @f4 0x14083fdd0
namespace ns_lambda_6dbd5aa8_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_6dbd5aa8_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_6dbd5aa8_operator_call

// @f4 0x14083fe60
namespace ns_lambda_c83b6890_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_c83b6890_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c83b6890_operator_call

// @f4 0x14083fe80
namespace ns_lambda_c83b6890_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_c83b6890_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_c83b6890_helper_func_cdecl

// @f4 0x14083fed0
namespace ns_lambda_537940fc_operator_call {
struct ResourceQueue;
struct ResourceManager;

struct ResourceEntry
{
    void* resource;
    uint32_t referenceCount;
    volatile uint32_t flags;
};

extern ResourceManager* BSTSingletonSDMBase_pinstanceS;
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(ResourceQueue* queue, ResourceEntry* entry);

bool lambda_537940fc_operator_call(void*, ResourceEntry* const* handle)
{
    ResourceEntry* entry = *handle;
    ResourceManager* manager = BSTSingletonSDMBase_pinstanceS;
    const uint32_t state = entry->flags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        ResourceQueue* queue = reinterpret_cast<ResourceQueue*>(
            reinterpret_cast<unsigned char*>(manager) + 0x100);
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(queue, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace ns_lambda_537940fc_operator_call

// @f4 0x14083ff20
namespace ns_lambda_537940fc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_537940fc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_537940fc_helper_func_cdecl

// @f4 0x14083ffc0
namespace ns_lambda_45775258_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_45775258_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_45775258_operator_call

// @f4 0x140840000
namespace ns_lambda_6872bdec_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_6872bdec_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_6872bdec_operator_call

// @f4 0x140840040
namespace ns_lambda_87a5a5aa_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_87a5a5aa_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_87a5a5aa_operator_call

// @f4 0x140840070
namespace ns_BSTArray_Add_VATSCameraStates {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCameraStates(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCameraStates

// @f4 0x1408400d0
namespace ns_BSTArray_Add_VATSCameraStates_2 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCameraStates_2(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCameraStates_2

// @f4 0x140840130
namespace ns_BSTArray_Add_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3

// @f4 0x140840190
namespace ns_BSTArray_Add_VATSCameraStates_3 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCameraStates_3(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCameraStates_3

// @f4 0x1408401f0
namespace ns_BSTArray_Add_VATSCameraStates_4 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCameraStates_4(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCameraStates_4

// @f4 0x140840250
namespace ns_BSTArray_Add_VATSCameraStates_5 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_VATSCameraStates_5(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace ns_BSTArray_Add_VATSCameraStates_5

// @f4 0x1408403d0
namespace ns_BSTArray_ForEach_lambda_0a09fba7 {
class Element;

class Target
{
public:
    virtual void unknown000(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_lambda_0a09fba7(Element** source);

    Target** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_lambda_0a09fba7(Element** source)
{
    Target** current = count == 0 ? 0 : items;
    Target** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Target* item = *current;
        Element* element = *source;
        item->unknown000(element);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_0a09fba7

// @f4 0x140840460
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_ctor

// @f4 0x1408405e0
namespace ns_VATSCamera_BaseState_ctor {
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

namespace VATSCamera {
// The base of the VATS camera states.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BaseState {
public:
    BaseState();
    virtual ~BaseState();

    BSTArray targets;
};

// src: modding community (Buffout 4 PDB)
BaseState::BaseState()
{
}
}
}   // namespace ns_VATSCamera_BaseState_ctor

// @f4 0x140840630
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VATSCamera_ModifierBasePtrArray::BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_dtor

// @f4 0x1408406c0
namespace ns_VATSCamera_ActorLookCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void VATSCamera_ActorLookCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* VATSCamera_ActorLookCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    VATSCamera_ActorLookCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_VATSCamera_ActorLookCameraState_scalar_deleting_dtor

// @f4 0x140840720
namespace ns_VATSCamera_BaseState_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char VATSCamera_BaseState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* VATSCamera_BaseState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = VATSCamera_BaseState_vftable;
    if ((&apArg1->m8)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m8, apArg2);
        apArg1->m18 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m18);
    BSTArrayHeapAllocator_dtor(&apArg1->m8);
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
}   // namespace ns_VATSCamera_BaseState_scalar_deleting_dtor

// @f4 0x1408407b0
namespace ns_VATSCamera_LookAtCameraState_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void VATSCamera_LookAtCameraState_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* VATSCamera_LookAtCameraState_scalar_deleting_dtor(void* object, uint32_t flags)
{
    VATSCamera_LookAtCameraState_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_VATSCamera_LookAtCameraState_scalar_deleting_dtor

// @f4 0x140840810
namespace ns_VATSCamera_StationaryCameraState_scalar_deleting_dtor {
extern "C" {
    void BSTArrayBase_dtor(void* base);
    void BSTArrayHeapAllocator_dtor(void* allocator);
    void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
    extern uint64_t MemoryManager_Instance_cbuffer;
    extern int MemoryManager_Instance_uiinitFence;
    extern void* VATSCamera_BaseState_vftable[];
}

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CameraState {
    void* vtable;
    ItemArray items;
};

CameraState* VATSCamera_StationaryCameraState_scalar_deleting_dtor(CameraState* object, int flags)
{
    object->vtable = VATSCamera_BaseState_vftable;
    object->items.Destroy();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_VATSCamera_StationaryCameraState_scalar_deleting_dtor

// @f4 0x1408408a0
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1408408e0
namespace ns_VATSCamera_Modifier_Call_VATSCameraStates {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncEulerAngleSpring_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_VATSCameraStates(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncEulerAngleSpring_Execute(a, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_VATSCameraStates

// @f4 0x1408408f0
namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_2 {
// Spring state of the FOV modifier: the current value and the target it is driven toward.
struct FOVSpringState {
    float current;
    float unknown4;
    float unknown8;
    float target;
};

// The modifier holds its spring state through a pointer at +8.
struct FOVSpringModifier {
    void* vtable;
    FOVSpringState* spring;
};

// The object whose field receives the spring output.
struct FOVSpringOutput {
    char unknown[0x3c];
    float value;
};

void BSSpring_SpringState_float_Simulate(FOVSpringState* spring, float target, float* out);

// Advances the spring toward its target and copies the current value into the output field.
void VATSCamera_Modifier_Call_VATSCameraStates_2(FOVSpringModifier* self, FOVSpringOutput* output) {
    FOVSpringState* spring = self->spring;
    BSSpring_SpringState_float_Simulate(spring, spring->target, &output->value);
    output->value = spring->current;
}
}   // namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_2

// @f4 0x140840930
namespace ns_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtEuler_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtEuler_Execute(a, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_VATSCamera_ModFuncLookAtEuler_NiPoint3_Call

// @f4 0x140840940
namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_3 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtObject_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_VATSCameraStates_3(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtObject_Execute(a, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_3

// @f4 0x140840950
namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_4 {
struct Obj {
    char m_pad_0[0x8];
    void* m_v;
};

extern "C" void VATSCamera_ModFuncLookAtRefr_Execute(unsigned __int64, void*);
void VATSCamera_Modifier_Call_VATSCameraStates_4(Obj* self, unsigned __int64 a) { VATSCamera_ModFuncLookAtRefr_Execute(a, self->m_v); }
}   // namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_4

// @f4 0x140840960
namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_5 {
// addr: 0x140840960
// src: public symbol VATSCamera Modifier ModFuncStateCopy StateOutput Call, PC_PDB_2019 0x140840960

namespace VATSCamera
{
    struct NiPoint4
    {
        float x;
        float y;
        float z;
        float w;

        NiPoint4& operator=(const NiPoint4& arOther)
        {
            float fX = arOther.x;
            float fW = arOther.w;
            float fZ = arOther.z;
            float fY = arOther.y;
            x = fX;
            y = fY;
            z = fZ;
            w = fW;
            return *this;
        }
    };

    struct NiMatrix3
    {
        NiPoint4 entry[3];
    };

    struct NiPoint3
    {
        float x;
        float y;
        float z;
    };

    struct StateOutput_140840960
    {
        NiMatrix3 Rotation;
        NiPoint3 Translation;
        float fFOV;
    };

    struct ModFuncStateCopy_140840960
    {
    };

    class ModifierBase
    {
    public:
        virtual ~ModifierBase();
    };

    template <typename T, typename U>
    class Modifier_140840960 : public ModifierBase
    {
    public:
        U& rData;

        virtual void VATSCamera_Modifier_Call_VATSCameraStates_5(U& arOutput);
    };

    void Modifier_140840960<ModFuncStateCopy_140840960, StateOutput_140840960>::VATSCamera_Modifier_Call_VATSCameraStates_5(StateOutput_140840960& arOutput)
    {
        arOutput = rData;
    }
}
}   // namespace ns_VATSCamera_Modifier_Call_VATSCameraStates_5

// @f4 0x140840a00
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_Clear {
struct VATSCamera_ModifierBase;  // VATSCamera::ModifierBase

// BSTArray<VATSCamera::ModifierBase*, BSTArrayHeapAllocator>
struct VATSCamera_ModifierBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VATSCamera_ModifierBasePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_Clear

// @f4 0x140840a60
namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_VATSCamera_ModifierBase_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142a6f720
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates

// @f4 0x142a6f750
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSCameraStates {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSCameraStates()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATSCameraStates

// @f4 0x142a6f760
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates {
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates

// @f4 0x142a6f770
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2

// @f4 0x142a6f780
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3

// @f4 0x142a6f790
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4

// @f4 0x142a6f7a0
namespace ns_init_DEG_15_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float DEG_15_VATSCameraStates;

// Derives one global setting from another at startup.
void init_DEG_15_VATSCameraStates()
{
    DEG_15_VATSCameraStates = DEG_1_VATSCameraStates * 15.0f;
}
}   // namespace ns_init_DEG_15_VATSCameraStates

// @f4 0x142a6f7c0
namespace ns_init_DEG_1_VATSCameraStates {
extern float DEG_TO_RAD_VATSCameraStates;
extern float DEG_1_VATSCameraStates;

void init_DEG_1_VATSCameraStates()
{
    DEG_1_VATSCameraStates = DEG_TO_RAD_VATSCameraStates;
}
}   // namespace ns_init_DEG_1_VATSCameraStates

// @f4 0x142a6f7e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraStates {
extern unsigned char EmptyIdentifierSC_VATSCameraStates[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraStates()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_VATSCameraStates, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_VATSCameraStates

// @f4 0x142a6f7f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraStates {
extern float fHk2BSScaleSC_VATSCameraStates;
extern float fBS2HkScaleSC_VATSCameraStates;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VATSCameraStates()
{
    fBS2HkScaleSC_VATSCameraStates = 1.0f / fHk2BSScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATSCameraStates

// @f4 0x142a6f810
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates {
extern float DEG_15_VATSCameraStates;
extern float fMaxAngleToConsiderForwardC_VATSCameraStates;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates()
{
    fMaxAngleToConsiderForwardC_VATSCameraStates = DEG_15_VATSCameraStates;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATSCameraStates

// @f4 0x142a6f830
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates {
extern float DEG_15_VATSCameraStates;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates = DEG_15_VATSCameraStates;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATSCameraStates

// @f4 0x142a6f850
namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float fSmallAngleS_VATSCameraStates;

void init_Movement_Constants_fSmallAngleS_VATSCameraStates()
{
    fSmallAngleS_VATSCameraStates = DEG_1_VATSCameraStates;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_VATSCameraStates

// @f4 0x142a6f870
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates {
extern float DEG_1_VATSCameraStates;
extern float fSmallAngleSpeedS_VATSCameraStates;

void init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates()
{
    const float currentValue = DEG_1_VATSCameraStates;
    fSmallAngleSpeedS_VATSCameraStates = currentValue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATSCameraStates

// @f4 0x142a6fb30
namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraStates {
extern float fBS2HkScaleSC_VATSCameraStates;
extern float vBS2HkScaleSC_VATSCameraStates;
extern float vBS2HkScaleSC_m128_f32_1_VATSCameraStates;
extern float vBS2HkScaleSC_m128_f32_2_VATSCameraStates;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_VATSCameraStates()
{
    vBS2HkScaleSC_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
    vBS2HkScaleSC_m128_f32_1_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
    vBS2HkScaleSC_m128_f32_2_VATSCameraStates = fBS2HkScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_VATSCameraStates

// @f4 0x142a6fb60
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraStates {
extern float fHk2BSScaleSC_VATSCameraStates;
extern float vHk2BSScaleSC_VATSCameraStates;
extern float vHk2BSScaleSC_m128_f32_1_VATSCameraStates;
extern float vHk2BSScaleSC_m128_f32_2_VATSCameraStates;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_VATSCameraStates()
{
    vHk2BSScaleSC_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
    vHk2BSScaleSC_m128_f32_1_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
    vHk2BSScaleSC_m128_f32_2_VATSCameraStates = fHk2BSScaleSC_VATSCameraStates;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATSCameraStates

// @f4 0x142bc4090
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATSCameraStates

// @f4 0x142bc40f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates

// @f4 0x142bc4100
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_2

// @f4 0x142bc4110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_3

// @f4 0x142bc4120
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_VATSCameraStates_4
